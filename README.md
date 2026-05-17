# Лабораторна робота 10

Варіант 1

## Структура проєкту

- `crash_diag.c` — загальне завдання: crash handler із SA_SIGINFO і register dump
- `sleep_correct.c` — загальне завдання: коректний sleep з nanosleep та clock_nanosleep
- `rt_pubsub.c` — загальне завдання: publisher-subscriber на real-time signals
- `task10_var1.c` — варіант 1: глобальна змінна після fork()
- `Makefile` — автоматизація компіляції

## Компіляція

```bash
make
```

## Загальне завдання 1 — Crash handler з register dump

Програма встановлює обробник для фатальних сигналів (SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT) через `sigaction()` з прапором `SA_SIGINFO`. При аварії виводить номер сигналу, адресу помилки та значення регістрів процесора (RIP, RSP, RBP тощо). Навмисно викликає SIGSEGV через запис за нульовим вказівником.

```bash
./crash_diag
```

![crash_diag](screenshots/crash_diag.png)

## Загальне завдання 2 — Коректний sleep

Програма демонструє два підходи до sleep: `nanosleep()` з циклом перезапуску при EINTR та `clock_nanosleep()` з абсолютним дедлайном для уникнення drift у періодичних задачах.

```bash
./sleep_correct
```

![sleep_correct](screenshots/sleep_correct.png)

## Загальне завдання 3 — Publisher-Subscriber на real-time signals

Програма реалізує простий IPC-механізм через real-time signals з `sigqueue()` і `sigwaitinfo()`. Subscriber чекає сигналів, publisher надсилає числові значення.

Термінал 1 (subscriber):
```bash
./rt_pubsub sub
```

![rt_pubsub_sub](screenshots/rt_pubsub_sub.png)

Термінал 2 (publisher):
```bash
./rt_pubsub pub <PID> 10 20 30 -1
```

![rt_pubsub_pub](screenshots/rt_pubsub_pub.png)

## Варіант 1 — Глобальна змінна після fork()

Програма демонструє що після `fork()` кожен процес отримує власну копію пам'яті (Copy-On-Write). Батьківський процес змінює глобальну змінну з 100 на 999, але дочірній процес цієї зміни не бачить — у нього залишається значення 100.

```bash
./task10_var1
```

![task10_var1](screenshots/task10_var1.png)
