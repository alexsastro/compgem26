#include "StudentManager.h"

StudentManager::StudentManager()
    : students_(new Student[2]), count_(0), capacity_(2) {}

                                                                        
                                                                       
                                                       
StudentManager::~StudentManager() {
    delete[] students_;
}

                              
void StudentManager::grow() {
    int newCap = capacity_ + 1;
    Student* fresh = new Student[newCap];

                                                                      
                                                                         
                                                                          
                                                              
    for (int i = 0; i < capacity_; ++i) {
        fresh[i] = students_[i];
    }

    delete[] students_;
    students_  = fresh;
    capacity_  = newCap;
}

void StudentManager::addStudent(const std::string& name, int score) {
    if (count_ == capacity_) grow();                                      
    students_[count_] = Student{name, score};
    ++count_;
}

                
double StudentManager::averageScore() const {
    if (count_ == 0) return 0.0;

                                                                         
                                                                   
                                                                         
                                        
    long long total = 0;
    for (int i = 0; i < count_; ++i) {
        total += students_[i].score;
    }

    return static_cast<double>(total) / count_;
}

void StudentManager::loadFromCsvLine(const char* line) {
    Student s = parseStudentCsv(line);
    addStudent(s.name, s.score);
}
