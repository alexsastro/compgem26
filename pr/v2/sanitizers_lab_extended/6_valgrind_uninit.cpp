#include <iostream>

                                                                   
void checkFlagBug() {
    bool is_admin;                                          
    if (is_admin) {
        std::cout << "Доступ разрешён (BUG)\n";
    } else {
        std::cout << "Доступ запрещён (BUG)\n";
    }
}

void checkFlagFixed() {
    bool is_admin = false;                                   
    if (is_admin) {
        std::cout << "Доступ разрешён (FIXED)\n";
    } else {
        std::cout << "Доступ запрещён (FIXED)\n";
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
