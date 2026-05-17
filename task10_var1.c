#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int global_var = 100;

int main() {
    printf("=== Варіант 1: Глобальна змінна після fork() ===\n\n");
    printf("До fork(): global_var = %d\n\n", global_var);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // Дочірній процес — не змінюємо змінну
        sleep(1); // чекаємо поки батьківський змінить
        printf("Дочірній процес  (PID=%d): global_var = %d\n", getpid(), global_var);
        printf("Дочірній процес: змінна НЕ змінилась — дані не спільні!\n");
        exit(0);
    } else {
        // Батьківський процес — змінюємо змінну
        global_var = 999;
        printf("Батьківський процес (PID=%d): global_var змінено на %d\n",
               getpid(), global_var);

        wait(NULL);

        printf("\nВисновок: після fork() кожен процес має\n");
        printf("власну копію пам'яті (Copy-On-Write).\n");
        printf("Зміна змінної в одному процесі не впливає на інший.\n");
    }

    return 0;
}
