#include "StudentManager.h"

#include <climits>
#include <iostream>
#include <string>

                                                                     
                                       

                                                                          
static void scenario_heap_overflow() {
    StudentManager m;
    m.addStudent("Alice",   90);                                  
    m.addStudent("Bob",     85);
    m.addStudent("Charlie", 77);                                                          
    std::cout << "count = " << m.count() << "\n";
}

                                                                         
static void scenario_stack_overflow() {
    const char* line = "AlexanderTheGreatTheSecond,88";                             
    Student s = parseStudentCsv(line);
    std::cout << "parsed: " << s.name << " " << s.score << "\n";
}

                                                                   
                                                    
static void scenario_leak() {
    StudentManager m;
    m.addStudent("Alice", 90);
    m.addStudent("Bob",   85);
                                                         
}

                                                             
static void scenario_signed_overflow() {
    StudentManager m;
    m.addStudent("a", INT_MAX);                                
    m.addStudent("b", 1000);
    std::cout << "average = " << m.averageScore() << "\n";                            
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <scenario>\n"
                  << "  scenarios:\n"
                  << "    heap_overflow    — heap-buffer-overflow (ASan)\n"
                  << "    stack_overflow   — stack-buffer-overflow (ASan)\n"
                  << "    leak             — memory leak (ASan/LeakSanitizer, Valgrind)\n"
                  << "    signed_overflow  — signed integer overflow (UBSan)\n";
        return 1;
    }

    const std::string s = argv[1];
    if      (s == "heap_overflow")   scenario_heap_overflow();
    else if (s == "stack_overflow")  scenario_stack_overflow();
    else if (s == "leak")            scenario_leak();
    else if (s == "signed_overflow") scenario_signed_overflow();
    else {
        std::cerr << "unknown scenario: " << s << "\n";
        return 1;
    }
    return 0;
}
