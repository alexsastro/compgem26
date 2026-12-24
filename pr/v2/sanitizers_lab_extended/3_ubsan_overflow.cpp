#include <climits>
#include <iostream>

                                                                    
int addScoreBug(int current, int bonus) {
    return current + bonus;                                     
}

long long addScoreFixed(int current, int bonus) {
    return static_cast<long long>(current) + bonus;                             
}

int main() {
#ifdef FIXED
    std::cout << "Сумма (FIXED): " << addScoreFixed(INT_MAX, 100) << "\n";
#else
    std::cout << "Сумма (BUG): " << addScoreBug(INT_MAX, 100) << "\n";
#endif
    return 0;
}
