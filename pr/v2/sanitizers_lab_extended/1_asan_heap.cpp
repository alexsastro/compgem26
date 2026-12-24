#include <iostream>
#include <vector>

                                                                 
int getElementBug() {
    std::vector<int> vec = {10, 20};                           
    int* ptr = vec.data();
    return *(ptr + 2);                                                     
}

int getElementFixed() {
    std::vector<int> vec = {10, 20};
    int* ptr = vec.data();
    return *(ptr + 1);                                                 
}

int main() {
#ifdef FIXED
    std::cout << "Результат (FIXED): " << getElementFixed() << "\n";
#else
    std::cout << "Результат (BUG): " << getElementBug() << "\n";
#endif
    return 0;
}
