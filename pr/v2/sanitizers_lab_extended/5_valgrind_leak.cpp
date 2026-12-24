#include <iostream>

                                                        
void processDataBug() {
    int* data = new int(100);
    std::cout << "Значение (BUG): " << *data << "\n";
                                                           
}

void processDataFixed() {
    int* data = new int(100);
    std::cout << "Значение (FIXED): " << *data << "\n";
    delete data;                                  
}

int main() {
#ifdef FIXED
    processDataFixed();
#else
    processDataBug();
#endif
    return 0;
}
