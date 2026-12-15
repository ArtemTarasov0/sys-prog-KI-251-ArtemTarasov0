#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <spawn.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#define LOG_FILE "KI-251_Tarasov_spawn.txt"
extern char **environ;
int write_process_info(const char *role, pid_t pid, const char *mode) {
    FILE *file = fopen(LOG_FILE, mode);
    if (file == NULL) {
        perror("Помилка відкриття файлу");
        return -1;
    }
    fprintf(file, "Role: %s, PID: %d\n", role, pid);
    fclose(file);
    return 0;
}
int main(void) {
    if (write_process_info("parent", getpid(), "w") != 0) {
        return EXIT_FAILURE;
    }
    pid_t child_pid;
    char *argv[] = {"df", "-h", NULL};
    int spawn_status = posix_spawnp(&child_pid, "df", NULL, NULL, argv, environ);
    if (spawn_status != 0) {
        fprintf(stderr, "Помилка виклику posix_spawnp(): %s\n", strerror(spawn_status));
        return EXIT_FAILURE;
    }
    if (write_process_info("child", child_pid, "a") != 0) {
        return EXIT_FAILURE;
    }
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
        perror("Помилка виклику waitpid()");
        return EXIT_FAILURE;
    }
    if (WIFEXITED(status)) {
        int exit_code = WEXITSTATUS(status);
        if (exit_code == 0) {
            printf("Дочірній процес (PID: %d) успішно завершив роботу.\n", child_pid);
        } else {
            fprintf(stderr, "Помилка: дочірній процес (PID: %d) завершився з кодом %d.\n", child_pid, exit_code);
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}