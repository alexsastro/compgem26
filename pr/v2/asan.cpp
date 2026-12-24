#include <iostream>
#include <vector>

int main() {
    std::vector<int> vec = {10, 20};                  
    int* ptr = vec.data();

    int val = *(ptr + 2);                                                           
                                                                

    std::cout << "Результат: " << val << "\n";
    return 0;
}
