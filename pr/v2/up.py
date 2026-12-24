import os

PROJECT_DIR = "sanitizers_lab_extended"

CPP_FILES = {
    "1_asan_heap.cpp": """#include <iostream>
#include <vector>

// ASan #1: Выход за границы буфера в куче (heap-buffer-overflow)
int getElementBug() {
    std::vector<int> vec = {10, 20}; // Валидные индексы: 0 и 1
    int* ptr = vec.data();
    return *(ptr + 2);               // ОШИБКА: чтение за пределами массива
}

int getElementFixed() {
    std::vector<int> vec = {10, 20};
    int* ptr = vec.data();
    return *(ptr + 1);               // ИСПРАВЛЕНО: корректный индекс 1
}

int main() {
#ifdef FIXED
    std::cout << "Результат (FIXED): " << getElementFixed() << "\\n";
#else
    std::cout << "Результат (BUG): " << getElementBug() << "\\n";
#endif
    return 0;
}
""",

    "2_asan_uaf.cpp": """#include <iostream>

// ASan #2: Использование памяти после освобождения (heap-use-after-free)
int readAfterFreeBug() {
    int* ptr = new int(42);
    delete ptr;         // Освободили память
    return *ptr;        // ОШИБКА: обращение к освобождённому указателю
}

int readAfterFreeFixed() {
    int* ptr = new int(42);
    int value = *ptr;   // ИСПРАВЛЕНО: прочитали значение до освобождения
    delete ptr;
    ptr = nullptr;
    return value;
}

int main() {
#ifdef FIXED
    std::cout << "Значение (FIXED): " << readAfterFreeFixed() << "\\n";
#else
    std::cout << "Значение (BUG): " << readAfterFreeBug() << "\\n";
#endif
    return 0;
}
""",

    "3_ubsan_overflow.cpp": """#include <climits>
#include <iostream>

// UBSan #1: Переполнение знакового целого (signed integer overflow)
int addScoreBug(int current, int bonus) {
    return current + bonus; // ОШИБКА: INT_MAX + 100 вызывает UB
}

long long addScoreFixed(int current, int bonus) {
    return static_cast<long long>(current) + bonus; // ИСПРАВЛЕНО: 64-битный тип
}

int main() {
#ifdef FIXED
    std::cout << "Сумма (FIXED): " << addScoreFixed(INT_MAX, 100) << "\\n";
#else
    std::cout << "Сумма (BUG): " << addScoreBug(INT_MAX, 100) << "\\n";
#endif
    return 0;
}
""",

    "4_ubsan_shift.cpp": """#include <iostream>

// UBSan #2: Некорректный побитовый сдвиг (shift exponent UB)
int shiftLeftBug(int value, int shift) {
    return value << shift; // ОШИБКА: сдвиг 32-битного int на 35 бит
}

int shiftLeftFixed(int value, int shift) {
    if (shift < 0 || shift >= 31) return 0; // ИСПРАВЛЕНО: проверка границ сдвига
    return value << shift;
}

int main() {
#ifdef FIXED
    std::cout << "Сдвиг (FIXED): " << shiftLeftFixed(1, 35) << "\\n";
#else
    std::cout << "Сдвиг (BUG): " << shiftLeftBug(1, 35) << "\\n";
#endif
    return 0;
}
""",

    "5_valgrind_leak.cpp": """#include <iostream>

// Valgrind #1: Утечка динамической памяти (memory leak)
void processDataBug() {
    int* data = new int(100);
    std::cout << "Значение (BUG): " << *data << "\\n";
    // ОШИБКА: забыли вызвать delete data; -> утечка 4 байт
}

void processDataFixed() {
    int* data = new int(100);
    std::cout << "Значение (FIXED): " << *data << "\\n";
    delete data; // ИСПРАВЛЕНО: память освобождена
}

int main() {
#ifdef FIXED
    processDataFixed();
#else
    processDataBug();
#endif
    return 0;
}
""",

    "6_valgrind_uninit.cpp": """#include <iostream>

// Valgrind #2: Ветвление на основе неинициализированной переменной
void checkFlagBug() {
    bool is_admin; // ОШИБКА: переменная не инициализирована
    if (is_admin) {
        std::cout << "Доступ разрешён (BUG)\\n";
    } else {
        std::cout << "Доступ запрещён (BUG)\\n";
    }
}

void checkFlagFixed() {
    bool is_admin = false; // ИСПРАВЛЕНО: явная инициализация
    if (is_admin) {
        std::cout << "Доступ разрешён (FIXED)\\n";
    } else {
        std::cout << "Доступ запрещён (FIXED)\\n";
    }
}

int main() {
#ifdef FIXED
    checkFlagFixed();
#else
    checkFlagBug();
#endif
    return 0;
}
"""
}

def main():
    os.makedirs(PROJECT_DIR, exist_ok=True)
    for filename, content in CPP_FILES.items():
        path = os.path.join(PROJECT_DIR, filename)
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        print(f"Создан файл: {path}")

if __name__ == "__main__":
    main()


import os

PROJECT_DIR = "sanitizers_lab_extended"

DOC_FILES = {
    "Makefile": """CXX = g++
FLAGS = -std=c++17 -g -O0 -fno-omit-frame-pointer

# 1. ASan: heap-buffer-overflow
asan1-bug:
\t$(CXX) $(FLAGS) -fsanitize=address 1_asan_heap.cpp -o app_asan1_bug && ./app_asan1_bug
asan1-fix:
\t$(CXX) $(FLAGS) -fsanitize=address -DFIXED 1_asan_heap.cpp -o app_asan1_fix && ./app_asan1_fix

# 2. ASan: heap-use-after-free
asan2-bug:
\t$(CXX) $(FLAGS) -fsanitize=address 2_asan_uaf.cpp -o app_asan2_bug && ./app_asan2_bug
asan2-fix:
\t$(CXX) $(FLAGS) -fsanitize=address -DFIXED 2_asan_uaf.cpp -o app_asan2_fix && ./app_asan2_fix

# 3. UBSan: signed integer overflow
ubsan1-bug:
\t$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined 3_ubsan_overflow.cpp -o app_ubsan1_bug && ./app_ubsan1_bug
ubsan1-fix:
\t$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined -DFIXED 3_ubsan_overflow.cpp -o app_ubsan1_fix && ./app_ubsan1_fix

# 4. UBSan: invalid bit shift
ubsan2-bug:
\t$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined 4_ubsan_shift.cpp -o app_ubsan2_bug && ./app_ubsan2_bug
ubsan2-fix:
\t$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined -DFIXED 4_ubsan_shift.cpp -o app_ubsan2_fix && ./app_ubsan2_fix

# 5. Valgrind: memory leak
valgrind1-bug:
\t$(CXX) $(FLAGS) 5_valgrind_leak.cpp -o app_valgrind1_bug && valgrind --leak-check=full ./app_valgrind1_bug
valgrind1-fix:
\t$(CXX) $(FLAGS) -DFIXED 5_valgrind_leak.cpp -o app_valgrind1_fix && valgrind --leak-check=full ./app_valgrind1_fix

# 6. Valgrind: uninitialised value
valgrind2-bug:
\t$(CXX) $(FLAGS) 6_valgrind_uninit.cpp -o app_valgrind2_bug && valgrind ./app_valgrind2_bug
valgrind2-fix:
\t$(CXX) $(FLAGS) -DFIXED 6_valgrind_uninit.cpp -o app_valgrind2_fix && valgrind ./app_valgrind2_fix

clean:
\trm -f app_*
""",

    "README.md": """# Лабораторная работа: ASan, UBSan и Valgrind (6 сценариев)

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
"""
}

def main():
    os.makedirs(PROJECT_DIR, exist_ok=True)
    for filename, content in DOC_FILES.items():
        path = os.path.join(PROJECT_DIR, filename)
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        print(f"Создан файл: {path}")
    print(f"\nГотово! Перейдите в '{PROJECT_DIR}' и используйте команды из README.md.")

if __name__ == "__main__":
    main()

