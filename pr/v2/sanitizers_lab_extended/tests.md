| 1 | **ASan** | `heap-buffer-overflow` | `1_asan_heap.cpp` | `make asan1-bug` | `make asan1-fix` |
| 2 | **ASan** | `heap-use-after-free` | `2_asan_uaf.cpp` | `make asan2-bug` | `make asan2-fix` |
| 3 | **UBSan** | `signed integer overflow` | `3_ubsan_overflow.cpp` | `make ubsan1-bug` | `make ubsan1-fix` |
| 4 | **UBSan** | `invalid shift exponent` | `4_ubsan_shift.cpp` | `make ubsan2-bug` | `make ubsan2-fix` |
| 5 | **Valgrind** | `memory leak (definitely lost)` | `5_valgrind_leak.cpp` | `make valgrind1-bug` | `make valgrind1-fix` |
| 6 | **Valgrind** | `uninitialised value` | `6_valgrind_uninit.cpp` | `make valgrind2-bug` | `make valgrind2-fix` |

