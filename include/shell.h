#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>

#define SHELL_MAX_JOBS 64

/* Execute one command in this worker's shell context. */
void run_command(
    const char *command,
    char *output,
    int output_size,
    int *exit_status
);

/* Get the current directory belonging to the calling worker/tab. */
int shell_getcwd(char *buffer, size_t size);

typedef void (*ShellOutputCallback)(
    const char *output,
    void *context
);

void shell_set_output_callback(
    ShellOutputCallback callback,
    void *context
);

/* Foreground process information. */
int shell_foreground_running(void);

/* Background job management. */
int shell_poll_jobs(char *output, int output_size);
void shell_jobs(char *output, int output_size);
int shell_fg(int job_id, char *output, int output_size);
int shell_bg(int job_id, char *output, int output_size);

/* Signal notification. */
void shell_handle_signal(int signal_number);
void shell_process_pending_signal(void);

/* Exit state. */
int shell_exit_requested(void);

/* MultiWatch management. */
int shell_multiwatch_start(const char *command, char *output, int output_size);
int shell_multiwatch_active(void);
int shell_multiwatch_poll(char *output, int output_size);
void shell_multiwatch_stop(void);

#endif