#include <iostream>

                                                                         
int readAfterFreeBug() {
    int* ptr = new int(42);
    delete ptr;                             
    return *ptr;                                                       
}

int readAfterFreeFixed() {
    int* ptr = new int(42);
    int value = *ptr;                                                    
    delete ptr;
    ptr = nullptr;
    return value;
}

int main() {
#ifdef FIXED
    std::cout << "Значение (FIXED): " << readAfterFreeFixed() << "\n";
#else
    std::cout << "Значение (BUG): " << readAfterFreeBug() << "\n";
#endif
    return 0;
}
