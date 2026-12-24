# Лабораторная работа: ASan, UBSan и Valgrind (6 сценариев)

## Шпаргалка по запуску

| № | Инструмент | Дефект | Файл | Запуск с багом | Запуск после фикса |
|---|---|---|---|---|---|
| 1 | **ASan** | `heap-buffer-overflow` | `1_asan_heap.cpp` | `make asan1-bug` | `make asan1-fix` |
| 2 | **ASan** | `heap-use-after-free` | `2_asan_uaf.cpp` | `make asan2-bug` | `make asan2-fix` |
| 3 | **UBSan** | `signed integer overflow` | `3_ubsan_overflow.cpp` | `make ubsan1-bug` | `make ubsan1-fix` |
| 4 | **UBSan** | `invalid shift exponent` | `4_ubsan_shift.cpp` | `make ubsan2-bug` | `make ubsan2-fix` |
| 5 | **Valgrind** | `memory leak (definitely lost)` | `5_valgrind_leak.cpp` | `make valgrind1-bug` | `make valgrind1-fix` |
| 6 | **Valgrind** | `uninitialised value` | `6_valgrind_uninit.cpp` | `make valgrind2-bug` | `make valgrind2-fix` |

*(Удалить скомпилированные файлы: `make clean`)*

---

## Описание дефектов (Симптом -> Отчёт -> Первопричина -> Исправление)

### 1. ASan: Выход за границы буфера в куче (`1_asan_heap.cpp`)
* **Симптом:** Чтение мусорных данных за границей выделенного массива или падение с `SIGSEGV`.
* **Отчёт инструмента:** `ERROR: AddressSanitizer: heap-buffer-overflow` (`READ of size 4` сразу после 8-байтового региона).
* **Первопричина:** Обращение к элементу `*(ptr + 2)` при размере вектора в 2 элемента (индексы `0` и `1`).
* **Исправление:** Смещение скорректировано на допустимое `*(ptr + 1)`.
* **Проверка:** `make asan1-fix` завершается без ошибок (`Результат (FIXED): 20`).

### 2. ASan: Использование памяти после освобождения (`2_asan_uaf.cpp`)
* **Симптом:** Обращение к указателю после `delete` возвращает повреждённые данные или вызывает сбой.
* **Отчёт инструмента:** `ERROR: AddressSanitizer: heap-use-after-free` (`READ of size 4` по адресу, освобождённому в `readAfterFreeBug`).
* **Первопричина:** Разыменование `*ptr` происходит после вызова `delete ptr`.
* **Исправление:** Значение считывается в локальную переменную до вызова `delete ptr`, а указатель зануляется (`nullptr`).
* **Проверка:** `make asan2-fix` выполняется чисто (`Значение (FIXED): 42`).

### 3. UBSan: Переполнение знакового целого (`3_ubsan_overflow.cpp`)
* **Симптом:** При сложении `INT_MAX + 100` результат молча становится отрицательным (`-2147483549`).
* **Отчёт инструмента:** `runtime error: signed integer overflow: 2147483647 + 100 cannot be represented in type 'int'`.
* **Первопричина:** Сложение выполняется в 32-битном типе `int`, диапазон которого не вмещает сумму.
* **Исправление:** Первый операнд приведён к 64-битному типу `long long`.
* **Проверка:** `make ubsan1-fix` выводит точное значение `2147483747`.

### 4. UBSan: Некорректный побитовый сдвиг (`4_ubsan_shift.cpp`)
* **Симптом:** Сдвиг 32-битного числа на 35 бит даёт непредсказуемый результат в зависимости от архитектуры и оптимизаций.
* **Отчёт инструмента:** `runtime error: shift exponent 35 is too large for 32-bit type 'int'`.
* **Первопричина:** По стандарту C++ сдвиг на отрицательное число или на величину >= разрядности типа (32 бита) является UB.
* **Исправление:** Добавлена проверка диапазона `if (shift < 0 || shift >= 31) return 0;`.
* **Проверка:** `make ubsan2-fix` выполняется без предупреждений UBSan.

### 5. Valgrind: Утечка динамической памяти (`5_valgrind_leak.cpp`)
* **Симптом:** Программа завершается штатно, но не возвращает выделенную в куче память системе.
* **Отчёт инструмента:** `LEAK SUMMARY: definitely lost: 4 bytes in 1 blocks`.
* **Первопричина:** Выделенная через `new int(100)` память не освобождена перед выходом из функции.
* **Исправление:** Добавлен вызов `delete data;`.
* **Проверка:** `make valgrind1-fix` сообщает `All heap blocks were freed -- no leaks are possible`.

### 6. Valgrind: Использование неинициализированной переменной (`6_valgrind_uninit.cpp`)
* **Симптом:** Условие `if (is_admin)` срабатывает непредсказуемо в зависимости от остаточного «мусора» на стеке.
* **Отчёт инструмента:** `Conditional jump or move depends on uninitialised value(s)`.
* **Первопричина:** Локальная переменная `bool is_admin;` объявлена без начального значения.
* **Исправление:** Переменная явно инициализирована значением `false` (`bool is_admin = false;`).
* **Проверка:** `make valgrind2-fix` завершается с `ERROR SUMMARY: 0 errors`.
