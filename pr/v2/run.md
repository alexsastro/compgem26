

## 1. Команды сборки и запуска

### AddressSanitizer (ASan) — `asan.cpp`
* **Без инструмента:** `g++ -g asan.cpp -o app && ./app`
* **С инструментом:** `g++ -g -fsanitize=address asan.cpp -o app && ./app`

### UndefinedBehaviorSanitizer (UBSan) — `ubsan.cpp`
* **Без инструмента:** `g++ -g ubsan.cpp -o app && ./app`
* **С инструментом:** `g++ -g -fsanitize=undefined -fno-sanitize-recover=undefined ubsan.cpp -o app && ./app`

### Valgrind (Memcheck) — `valgrind.cpp`
* **Без инструмента:** `g++ -g valgrind.cpp -o app && ./app`
* **С инструментом:** `g++ -g valgrind.cpp -o app && valgrind --leak-check=full ./app`

---

## 2. Разбор дефектов

### Дефект №1: Выход за границы буфера в куче (`asan.cpp`)
* **Инструмент:** AddressSanitizer (ASan)
* **Симптом:** При обычном запуске программа не сообщает об ошибке и выводит случайное «мусорное» число из соседней памяти.
* **Отчёт инструмента:**
  ```text
  ERROR: AddressSanitizer: heap-buffer-overflow
  READ of size 4 at ... in main asan.cpp:8
  0x... is located 0 bytes to the right of 8-byte region
  ```
* **Первопричина:** Вектор `vec` содержит 2 элемента (индексы `0` и `1`), но происходит чтение третьего элемента через `*(ptr + 2)`.
* **Исправление:** Смещение изменено на допустимое `*(ptr + 1)`.
* **Повторная проверка:** После раскомментирования исправленной строки повторный запуск с `-fsanitize=address` выполняется без ошибок (`Результат: 20`).

---

### Дефект №2: Переполнение знакового целого (`ubsan.cpp`)
* **Инструмент:** UndefinedBehaviorSanitizer (UBSan)
* **Симптом:** При обычном запуске сложение `INT_MAX + 100` молча переполняется и выдаёт отрицательное число (`-2147483549`).
* **Отчёт инструмента:**
  ```text
  ubsan.cpp:8:23: runtime error: signed integer overflow: 2147483647 + 100 cannot be represented in type 'int'
  SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior ubsan.cpp:8:23
  ```
* **Первопричина:** Сумма `INT_MAX + 100` выходит за пределы 32-битного типа `int`, вызывая неопределённое поведение (UB).
* **Исправление:** Переменная `sum` переведена в 64-битный тип `long long` (`static_cast<long long>(max_val) + bonus`).
* **Повторная проверка:** Повторный запуск с `-fsanitize=undefined` выводит корректное значение `2147483747`, предупреждений UBSan нет.

---

### Дефект №3: Утечка динамической памяти (`valgrind.cpp`)
* **Инструмент:** Valgrind (`Memcheck`)
* **Симптом:** Программа завершается с кодом `0`, но выделенная в куче память не возвращается операционной системе.
* **Отчёт инструмента:**
  ```text
  LEAK SUMMARY:
     definitely lost: 4 bytes in 1 blocks
  ERROR SUMMARY: 1 errors from 1 contexts
  ```
* **Первопричина:** Память выделена через `new int(100)`, но перед завершением `main()` отсутствует вызов `delete data;`.
* **Исправление:** Добавлен оператор освобождения памяти `delete data;`.
* **Повторная проверка:** Повторный запуск под Valgrind выводит `All heap blocks were freed -- no leaks are possible` и `ERROR SUMMARY: 0 errors`.

