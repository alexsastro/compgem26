CXX = g++
FLAGS = -std=c++17 -g -O0 -fno-omit-frame-pointer

# ==========================================
# 1. ASan #1: heap-buffer-overflow
# ==========================================
asan1-raw:
	$(CXX) $(FLAGS) 1_asan_heap.cpp -o app_asan1_raw && ./app_asan1_raw
asan1-bug:
	$(CXX) $(FLAGS) -fsanitize=address 1_asan_heap.cpp -o app_asan1_bug && ./app_asan1_bug
asan1-fix:
	$(CXX) $(FLAGS) -fsanitize=address -DFIXED 1_asan_heap.cpp -o app_asan1_fix && ./app_asan1_fix

# ==========================================
# 2. ASan #2: heap-use-after-free
# ==========================================
asan2-raw:
	$(CXX) $(FLAGS) 2_asan_uaf.cpp -o app_asan2_raw && ./app_asan2_raw
asan2-bug:
	$(CXX) $(FLAGS) -fsanitize=address 2_asan_uaf.cpp -o app_asan2_bug && ./app_asan2_bug
asan2-fix:
	$(CXX) $(FLAGS) -fsanitize=address -DFIXED 2_asan_uaf.cpp -o app_asan2_fix && ./app_asan2_fix

# ==========================================
# 3. UBSan #1: signed integer overflow
# ==========================================
ubsan1-raw:
	$(CXX) $(FLAGS) 3_ubsan_overflow.cpp -o app_ubsan1_raw && ./app_ubsan1_raw
ubsan1-bug:
	$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined 3_ubsan_overflow.cpp -o app_ubsan1_bug && ./app_ubsan1_bug
ubsan1-fix:
	$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined -DFIXED 3_ubsan_overflow.cpp -o app_ubsan1_fix && ./app_ubsan1_fix

# ==========================================
# 4. UBSan #2: invalid bit shift
# ==========================================
ubsan2-raw:
	$(CXX) $(FLAGS) 4_ubsan_shift.cpp -o app_ubsan2_raw && ./app_ubsan2_raw
ubsan2-bug:
	$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined 4_ubsan_shift.cpp -o app_ubsan2_bug && ./app_ubsan2_bug
ubsan2-fix:
	$(CXX) $(FLAGS) -fsanitize=undefined -fno-sanitize-recover=undefined -DFIXED 4_ubsan_shift.cpp -o app_ubsan2_fix && ./app_ubsan2_fix

# ==========================================
# 5. Valgrind #1: memory leak
# ==========================================
valgrind1-raw:
	$(CXX) $(FLAGS) 5_valgrind_leak.cpp -o app_valgrind1_raw && ./app_valgrind1_raw
valgrind1-bug:
	$(CXX) $(FLAGS) 5_valgrind_leak.cpp -o app_valgrind1_bug && valgrind --leak-check=full ./app_valgrind1_bug
valgrind1-fix:
	$(CXX) $(FLAGS) -DFIXED 5_valgrind_leak.cpp -o app_valgrind1_fix && valgrind --leak-check=full ./app_valgrind1_fix

# ==========================================
# 6. Valgrind #2: uninitialised value
# ==========================================
valgrind2-raw:
	$(CXX) $(FLAGS) 6_valgrind_uninit.cpp -o app_valgrind2_raw && ./app_valgrind2_raw
valgrind2-bug:
	$(CXX) $(FLAGS) 6_valgrind_uninit.cpp -o app_valgrind2_bug && valgrind ./app_valgrind2_bug
valgrind2-fix:
	$(CXX) $(FLAGS) -DFIXED 6_valgrind_uninit.cpp -o app_valgrind2_fix && valgrind ./app_valgrind2_fix

clean:
	rm -f app_*

