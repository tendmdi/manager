#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Employee {
protected:
    string name;
    static int count;
};

int Employee::count = 0;