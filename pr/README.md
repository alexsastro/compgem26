# Проект 5. Поиск ошибок памяти и неопределённого поведения

Учебный мини-проект на C++17 («Менеджер студентов»), в котором намеренно
внесены **четыре** классических дефекта. Они диагностируются с помощью
**AddressSanitizer (ASan)**, **UndefinedBehaviorSanitizer (UBSan)** и (на
машине студента) **Valgrind**. Для каждого дефекта в отчёте зафиксированы:
симптом → отчёт инструмента → первопричина → исправление → повторная проверка.

## Структура каталогов

```
project5/
├── buggy/                  # версия с дефектами
│   ├── CMakeLists.txt
│   ├── CMakePresets.json
│   └── src/
│       ├── Student.h / Student.cpp        # дефект #2 (stack overflow)
│       ├── StudentManager.h / .cpp        # дефекты #1, #3, #4
│       └── main.cpp                       # 4 изолированных сценария
├── fixed/                  # та же программа с исправлениями
│   ├── CMakeLists.txt
│   ├── CMakePresets.json
│   └── src/ ...            # идентичная структура
├── sanitizer_logs/         # реальные выводы sanitizer (см. ниже)
├── diff.patch              # unified diff buggy → fixed
├── README.md               # этот файл
└── Проект5_Отчёт.pdf       # итоговый отчёт
```

## Дефекты

| # | Тип                  | Файл:строка (buggy)                | Инструмент |
|---|----------------------|------------------------------------|------------|
| 1 | heap-buffer-overflow | `StudentManager.cpp:22` (`grow`)   | ASan       |
| 2 | stack-buffer-overflow| `Student.cpp:13` (`parseStudentCsv`)| ASan      |
| 3 | memory leak          | `StudentManager.cpp:4` (конструктор, деструктор не frees) | ASan/LeakSanitizer, Valgrind |
| 4 | signed integer overflow (UB) | `StudentManager.cpp:44` (`averageScore`) | UBSan |

Каждый дефект воспроизводится **изолированно** одним из четырёх сценариев,
чтобы отчёт sanitizer указывал ровно на одну первопричину.

## Сборка и запуск (через CMake)

Требуется CMake ≥ 3.21, компилятор с поддержкой ASan/UBSan (GCC ≥ 8 или
Clang ≥ 6), `make` или `ninja`.

```bash
# из каталога buggy/ (или fixed/)
cmake --preset asan          # конфигурация с AddressSanitizer
cmake --build --preset asan

# запуск сценария
./build/asan/student_manager heap_overflow
```

Доступные пресеты (см. `CMakePresets.json`):

| Пресет      | Флаги                                                     |
|-------------|-----------------------------------------------------------|
| `asan`      | `-fsanitize=address`                                      |
| `ubsan`     | `-fsanitize=undefined -fno-sanitize-recover=undefined`    |
| `asan-ubsan`| оба вместе                                                |
| `valgrind`  | обычная Debug-сборка без sanitizer (для запуска под Valgrind) |
| `release`   | Release без инструментирования                            |

## Сборка без CMake (прямой вызов g++)

```bash
# ASan
g++ -fsanitize=address -fno-omit-frame-pointer -g -O0 -std=c++17 \
    -I src src/main.cpp src/Student.cpp src/StudentManager.cpp -o sm_asan

# UBSan
g++ -fsanitize=undefined -fno-sanitize-recover=undefined \
    -fno-omit-frame-pointer -g -O0 -std=c++17 \
    -I src src/main.cpp src/Student.cpp src/StudentManager.cpp -o sm_ubsan

# совмещённая ASan+UBSan сборка (используется для fixed-версии)
g++ -fsanitize=address,undefined -fno-sanitize-recover=undefined \
    -fno-omit-frame-pointer -g -O0 -std=c++17 \
    -I src src/main.cpp src/Student.cpp src/StudentManager.cpp -o sm_all
```

## Сценарии

```bash
./student_manager heap_overflow     # дефект #1
./student_manager stack_overflow    # дефект #2
./student_manager leak              # дефект #3
./student_manager signed_overflow   # дефект #4
```

## Ожидаемые результаты

| Сценарий          | buggy                         | fixed                |
|-------------------|-------------------------------|----------------------|
| `heap_overflow`   | ASan: heap-buffer-overflow, abort (exit 134) | `count = 3`, exit 0 |
| `stack_overflow`  | ASan: stack-buffer-overflow, abort (exit 134)| `parsed: AlexanderTheGre 88`, exit 0 |
| `leak`            | LeakSanitizer: 88 byte(s) leaked, exit 134   | (нет вывода), exit 0 |
| `signed_overflow` | UBSan: signed integer overflow, halt (exit 1)| `average = 1.07374e+09`, exit 0 |

Реальные выводы инструментов сохранены в `sanitizer_logs/`:
`buggy_asan_heap_overflow.log`, `buggy_asan_stack_overflow.log`,
`buggy_asan_leak.log`, `buggy_ubsan_signed_overflow.log`, а также
`fixed_*.log` (чистые).

## Valgrind

Сборка пресетом `valgrind` (обычный Debug, без sanitizer), затем:

```bash
valgrind --leak-check=full --show-leak-kinds=definite \
         --track-origins=yes ./build/valgrind/student_manager leak
```

Ожидаемый вывод для дефекта #3 (деструктор не освобождает `students_`):

```
==PID== HEAP SUMMARY:
==PID==     in use at exit: 88 bytes in 1 blocks
==PID==   total heap usage: 3 allocs, 2 frees, 73,xxx bytes allocated
==PID==
==PID== 88 bytes in 1 blocks are definitely lost in loss record 1 of 1
==PID==    at 0x...: operator new[](unsigned long)
==PID==    by 0x...: StudentManager::StudentManager() (StudentManager.cpp:4)
==PID==    by 0x...: scenario_leak() (main.cpp:29)
==PID==    by 0x...: main (main.cpp:57)
==PID==
==PID== LEAK SUMMARY:
==PID==    definitely lost: 88 bytes in 1 blocks
==PID==    indirectly lost: 0 bytes in 0 blocks
==PID==      possibly lost: 0 bytes in 0 blocks
==PID==    still reachable: 0 bytes in 0 blocks
==PID==         suppressed: 0 bytes in 0 blocks
```

> **Примечание о среде.** Песочница, в которой готовился отчёт, не содержит
> Valgrind и не позволяет его установить (нет прав root). Поэтому вывод
> Valgrind выше приведён как **ожидаемый** для реальной утечки в коде дефекта
> #3; он согласован с фактическим отчётом LeakSanitizer (ASan) из
> `sanitizer_logs/buggy_asan_leak.log`, который фиксирует ту же утечку 88
> байт в той же точке выделения. Бриф проекта допускает Valgrind «если
> окружение позволяет»; LeakSanitizer покрывает тот же сценарий реально.

## Исправления

См. `diff.patch`. Кратко:

1. `grow()`: `for (i <= capacity_)` → `for (i < capacity_)` — копируем только
   существующие элементы старого массива.
2. `parseStudentCsv()`: добавлено ограничение `i < sizeof(nameBuf)-1` при
   копировании имени.
3. `~StudentManager()`: добавлен `delete[] students_;`.
4. `averageScore()`: `int total` → `long long total` — сумма не переполняется.

Ни одно исправление не маскирует диагностику: инструменты остаются включёнными,
после правок повторный запуск проходит чисто (см. `sanitizer_logs/fixed_*.log`).
