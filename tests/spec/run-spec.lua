#!/usr/bin/env lua5.5
-- POSIX spec runner for the Oils spec/*.test.sh format.
local directory = arg[0]:match("^(.*)/[^/]+$") or "."
package.path = directory .. "/../vendor/?.lua;" .. package.path
local process = require("tam_test.process")

local function trim(s)
    return s:match("^%s*(.-)%s*$")
end

local function parse(path)
    local lines, cases = {}, {}
    local data = process.read(path):gsub("\r\n", "\n"):gsub("\r", "\n")
    local position = 1
    while position <= #data do
        local newline = data:find("\n", position, true) or (#data + 1)
        lines[#lines + 1] = data:sub(position, newline)
        position = newline + 1
    end

    local i = 1
    while i <= #lines do
        local title = lines[i]:match("^#### (.*)")
        if title then
            local default, overrides, code = {}, {}, {}
            local case = { line = i, name = trim(title), default = default, overrides = overrides }
            local in_meta = false
            i = i + 1
            while lines[i] and not lines[i]:match("^#### ") do
                local line = lines[i]
                local meta = line:gsub("\n$", ""):match("^## (.*)")
                if meta then
                    i = i + 1
                    in_meta = true
                    local kind, shell, rest = meta:match("^(%S+)%s+(%S+)%s*(.*)$")
                    local target = default
                    if kind == "BUG" or kind == "OK" or kind == "N-I" then
                        target = overrides[shell] or {
                            status = default.status, stdout = default.stdout,
                            stderr_contains = default.stderr_contains,
                        }
                        target.kind, overrides[shell], meta = kind, target, rest
                    end

                    local field, value = meta:match("^([%w-]+):(.*)$")
                    if field == "status" then
                        target.status = trim(value)
                    elseif field == "stdout" then
                        target.stdout = value:gsub("^ ", "") .. "\n"
                    elseif field == "stdout-json" then
                        local result = process.run({ "jq", "-e", "-j", "strings" }, { stdin = value })
                        assert(result.code == 0, ("%s:%d: invalid stdout JSON: %s"):format(path, i - 1, result.stderr))
                        target.stdout = result.stdout
                    elseif field == "stderr-contains" then
                        target.stderr_contains = trim(value)
                    elseif meta == "STDOUT:" then
                        local buffer = {}
                        while lines[i] and lines[i]:gsub("\n$", "") ~= "## END" do
                            buffer[#buffer + 1] = lines[i]
                            i = i + 1
                        end
                        if lines[i] then i = i + 1 end
                        target.stdout = table.concat(buffer)
                    elseif kind ~= "N-I" or meta ~= "" then
                        error(("%s:%d: unknown directive: %s"):format(path, i - 1, trim(line)), 0)
                    end
                else
                    if not in_meta then
                        code[#code + 1] = line
                    elseif not line:match("^%s*$") and not line:match("^%s*#") then
                        error(("%s:%d: code after metadata: %s"):format(path, i, trim(line)), 0)
                    end
                    i = i + 1
                end
            end
            default.status = default.status or "0"
            case.code = table.concat(code)
            cases[#cases + 1] = case
        else
            i = i + 1
        end
    end
    return cases
end

local function check(expected, result)
    if expected.status == "nonzero" and result.code == 0 then
        return "status 0, want nonzero"
    end
    if expected.status and expected.status ~= "nonzero" then
        local status = assert(tonumber(expected.status), "invalid expected status")
        if status ~= result.code then
            return ("status %d, want %d"):format(result.code, status)
        end
    end
    if expected.stdout ~= nil and expected.stdout ~= result.stdout then
        return ("stdout %q, want %q"):format(result.stdout, expected.stdout)
    end
    if expected.stderr_contains and not result.stderr:find(expected.stderr_contains, 1, true) then
        return ("stderr %q missing %q"):format(result.stderr, expected.stderr_contains)
    end
end

local function run_case(command, code)
    local temporary = process.tmpdir("tc-spec")
    local ok, result = pcall(function()
        local work, script = temporary .. "/work", temporary .. "/_case.sh"
        assert(process.run({ "mkdir", "--", work }).code == 0)
        process.write(script, code)
        local argv = { table.unpack(command) }
        argv[#argv + 1] = script
        return process.run(argv, { cwd = work, env = { LC_ALL = "C" }, timeout = 5 })
    end)
    process.remove_tree(temporary)
    if not ok then error(result, 0) end
    if result.timed_out then
        return { code = -1, stdout = "", stderr = "TIMEOUT after 5s" }
    end
    return result
end

local function default_files()
    local listing = process.run({ "find", directory, "-maxdepth", "1", "-type", "f", "-name", "*.test.sh", "-print0" })
    assert(listing.code == 0, listing.stderr)
    local files = {}
    for path in listing.stdout:gmatch("([^%z]+)%z") do files[#files + 1] = path end
    table.sort(files)
    return files
end

local function shells(binary, wanted)
    local absolute = process.run({ "realpath", "-m", "--", binary })
    assert(absolute.code == 0, absolute.stderr)
    local result = { { name = "tam-clam", command = { absolute.stdout:sub(1, -2) } } }
    local available = { dash = { "dash" }, bash = { "bash", "--posix" },
        mksh = { "mksh" }, ash = { "busybox", "ash" } }
    for name in wanted:gmatch("[^,]+") do
        local trimmed = trim(name)
        local command = available[trimmed]
        if command and process.run({ "sh", "-c", 'command -v "$1"', "_", command[1] }).code == 0 then
            result[#result + 1] = { name = trimmed, command = command }
        end
    end
    return result
end

local function display(label, values)
    io.write(("%-26s"):format(label))
    for _, value in ipairs(values) do io.write(("%14s"):format(value)) end
    io.write("\n")
end

local function counts(label, totals)
    local cells = {}
    for _, total in ipairs(totals) do
        local passed, failed, known = table.unpack(total)
        local cell = ("%d/%d"):format(passed, passed + failed + known)
        if known > 0 then cell = cell .. (" (%dk)"):format(known) end
        if failed > 0 then cell = cell .. (" !%d"):format(failed) end
        cells[#cells + 1] = cell
    end
    display(label, cells)
end

local wanted, operands = os.getenv("TC_SPEC_SHELLS") or "dash,bash,mksh,ash", {}
local usage = "usage: run-spec.lua [--shells LIST] TAM_CLAM [SPEC_FILE ...]\n"
local i = 1
while i <= #arg do
    local item = arg[i]
    if item == "--help" or item == "-h" then
        io.write(usage)
        return
    elseif item == "--shells" then
        i = i + 1
        wanted = assert(arg[i], "--shells expects a comma-separated list or 'none'")
    elseif item:match("^%-%-shells=") then
        wanted = item:sub(10)
    elseif item == "--" then
        for j = i + 1, #arg do operands[#operands + 1] = arg[j] end
        break
    elseif item:sub(1, 1) == "-" then
        io.stderr:write(usage, "unrecognized option ", item, "\n")
        os.exit(2)
    else
        operands[#operands + 1] = item
    end
    i = i + 1
end
if #operands == 0 then
    io.stderr:write(usage)
    os.exit(2)
end
local interpreters = shells(table.remove(operands, 1), wanted)
local files = #operands > 0 and operands or default_files()
if #files == 0 then
    io.stderr:write("run-spec: no spec files found\n")
    os.exit(1)
end

local names, totals, failures = {}, {}, {}
for j, shell in ipairs(interpreters) do names[j], totals[j] = shell.name, { 0, 0, 0 } end
local rule = ("-"):rep(26 + 14 * #names)
display("SPEC FILE", names)
print(rule)

for _, path in ipairs(files) do
    local basename = path:match("[^/]+$")
    local file_totals = {}
    for j = 1, #names do file_totals[j] = { 0, 0, 0 } end
    for _, case in ipairs(parse(path)) do
        for j, shell in ipairs(interpreters) do
            local expected = case.overrides[shell.name] or case.default
            local column = 3
            if expected.kind ~= "N-I" then
                local result = run_case(shell.command, case.code)
                local reason = check(expected, result)
                if reason then
                    column = 2
                    local message = ("FAIL [%s] %s:%d (%s): %s"):format(
                        shell.name, basename, case.line, case.name, reason)
                    if trim(result.stderr) ~= "" then
                        message = message .. "\n    stderr: " .. trim(result.stderr)
                    end
                    failures[#failures + 1] = message
                elseif expected.kind ~= "BUG" then
                    column = 1
                end
            end
            file_totals[j][column] = file_totals[j][column] + 1
            totals[j][column] = totals[j][column] + 1
        end
    end
    counts(basename, file_totals)
end

print(rule)
counts("TOTAL", totals)
if #failures > 0 then
    print("\nFAILURES:")
    for _, failure in ipairs(failures) do print(failure) end
    os.exit(1)
end
