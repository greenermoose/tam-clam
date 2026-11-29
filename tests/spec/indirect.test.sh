## Indirect and prefix parameter expansion (0.4.2, bash syntax)

#### Indirect expansion through a variable's value
REF=X
X=hello
printf '%s\n' "${!REF}"
## N-I dash
## N-I ash
## N-I mksh
## stdout: hello

#### Prefix name listing with * and @
p_a=1
p_b=2
printf '[%s]\n' "${!p*}"
printf '<%s>\n' "${!p@}"
## N-I dash
## N-I ash
## N-I mksh
## STDOUT:
[p_a p_b]
<p_a>
<p_b>
## END

#### No variables with the prefix
printf '[%s]\n' "${!q_none*}"
## N-I dash
## N-I ash
## N-I mksh
## stdout: []

#### Unsupported ! forms are refused
printf '%s\n' "${!}"
## N-I dash
## N-I ash
## N-I mksh
## N-I bash
## status: nonzero
## stderr-contains: bad substitution

#### Invalid indirect target is refused
BAD='not a name'
printf '%s\n' "${!BAD}"
## N-I dash
## N-I ash
## N-I mksh
## status: nonzero
## stderr-contains: invalid indirect expansion
## OK bash status: nonzero
## OK bash stderr-contains: invalid variable name
