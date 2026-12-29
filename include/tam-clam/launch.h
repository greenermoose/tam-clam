/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Tell tam-pane that a typed program is starting, so that the frame of its
 * window opens before the program has loaded (tam-pane's arch/launch.md). */
#ifndef TAM_CLAM_LAUNCH_H
#define TAM_CLAM_LAUNCH_H

/* Called in the process that is about to become argv[0]. When that is a
 * program known to open windows, sends the notice, without waiting for an
 * answer, and returns an environment with the launch's ID added. Otherwise,
 * and when anything is missing, returns envp itself. */
char **tc_launch_notice(char *const argv[], char **envp);

#endif
