#include <iostream>

                                                             
int shiftLeftBug(int value, int shift) {
    return value << shift;                                          
}

int shiftLeftFixed(int value, int shift) {
    if (shift < 0 || shift >= 31) return 0;                                      
    return value << shift;
}

int main() {
#ifdef FIXED
    std::cout << "Сдвиг (FIXED): " << shiftLeftFixed(1, 35) << "\n";
#else
    std::cout << "Сдвиг (BUG): " << shiftLeftBug(1, 35) << "\n";
#endif
    return 0;
}
