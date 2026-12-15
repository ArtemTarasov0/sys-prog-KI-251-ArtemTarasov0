#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#define LOG_FILE "KI-251_Tarasov.txt"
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
    // Батьківський процес створює файл і записує свій PID та роль
    if (write_process_info("parent", getpid(), "w") != 0) {
        return EXIT_FAILURE;
    }
    pid_t pid = fork();
    if (pid < 0) {
        perror("Помилка виклику fork()");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        // Дочірній процес дописує свій PID та роль у той самий файл
        if (write_process_info("child", getpid(), "a") != 0) {
            _exit(EXIT_FAILURE);
        }
        execlp("df", "df", "-h", NULL);
        // Спрацює лише якщо команду не знайдено або не вдалося запустити
        perror("Помилка виконання команди (execlp)");
        _exit(127);
    } else {
        // Батьківський процес очікує завершення дочірнього
        int status;
        if (wait(&status) == -1) {
            perror("Помилка виклику wait()");
            return EXIT_FAILURE;
        }
        // Перевірка результату виконання команди
        if (WIFEXITED(status)) {
            int exit_code = WEXITSTATUS(status);
            if (exit_code == 0) {
                printf("Дочірній процес (PID: %d) успішно виконав команду.\n", pid);
            } else {
                fprintf(stderr, "Помилка: дочірній процес (PID: %d) завершився з кодом %d.\n", pid, exit_code);
                return EXIT_FAILURE;
            }
        } else if (WIFSIGNALED(status)) {
            fprintf(stderr, "Помилка: дочірній процес (PID: %d) перервано сигналом %d.\n", pid, WTERMSIG(status));
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}