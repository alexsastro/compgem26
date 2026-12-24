cmake_minimum_required(VERSION 3.16)
project(student_manager_buggy CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Санитизаторы как опции конфигурации ---
option(ENABLE_ASAN  "Включить AddressSanitizer (ASan + LeakSanitizer)" OFF)
option(ENABLE_UBSAN "Включить UndefinedBehaviorSanitizer (UBSan)"       OFF)

set(SAN_FLAGS -fno-omit-frame-pointer -g -O0)

if(ENABLE_ASAN)
    list(APPEND SAN_FLAGS -fsanitize=address)
endif()
if(ENABLE_UBSAN)
    list(APPEND SAN_FLAGS -fsanitize=undefined -fno-sanitize-recover=undefined)
endif()

add_executable(student_manager
    src/main.cpp
    src/Student.cpp
    src/StudentManager.cpp
)

target_include_directories(student_manager PRIVATE src)

if(SAN_FLAGS)
    target_compile_options(student_manager PRIVATE ${SAN_FLAGS})
    target_link_options(student_manager PRIVATE ${SAN_FLAGS})
endif()
