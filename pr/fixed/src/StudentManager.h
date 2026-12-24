#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "Student.h"

                                                           
class StudentManager {
public:
    StudentManager();
    ~StudentManager();

    void addStudent(const std::string& name, int score);
    double averageScore() const;                                               
    void loadFromCsvLine(const char* line);

    int count() const { return count_; }

private:
    void grow();                                                                  
    Student* students_;
    int      count_;
    int      capacity_;
};

#endif                     
