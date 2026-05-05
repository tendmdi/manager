#include <iostream>
#include <vector>
#include <string>
using namespace std;
/// @brief абстрактный класс сотрудник
class Employee { 
protected:
    string name;//имя сотрудника
    static int count;


    Employee(string n) : name(n) {
    count++;
}
};

int Employee::count = 0;