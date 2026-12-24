#include "Student.h"

#include <cstdlib>

                                 
Student parseStudentCsv(const char* line) {
    char nameBuf[16];                                                  
    int  i = 0;

                                                                            
                                                                    
                                                                            
    while (line[i] != ',' && line[i] != '\0' &&
           i < static_cast<int>(sizeof(nameBuf)) - 1) {
        nameBuf[i] = line[i];
        ++i;
    }
    nameBuf[i] = '\0';                                                              

                                                                               
                       
    while (line[i] != ',' && line[i] != '\0') {
        ++i;
    }

    int score = 0;
    if (line[i] == ',') {
        score = std::atoi(line + i + 1);
    }

    return Student{std::string(nameBuf), score};
}
