#include <iostream>
#include <vector>
#include <string>
using namespace std;
/// @brief абстрактный класс сотрудник
class Employee { 
protected:
    string name;//имя сотрудника
    static int count;

public:
    Employee(string n) : name(n) {
        count++;
    }

    virtual ~Employee() {}

    virtual double calculateSalary() const = 0;

    virtual void getInfo() const {
        cout << "Name: " << name << endl;
    }

    static int getCount() {
        return count;
    }
};

int Employee::count = 0;

class SalariedEmployee : public Employee {
protected:
    double baseSalary;
    int experience;

public:
    SalariedEmployee(string n, double b, int e)
        : Employee(n), baseSalary(b), experience(e) {}

    void getInfo() const override {
        Employee::getInfo();
        cout << "Base: " << baseSalary 
             << " Exp: " << experience << endl;
    }
};



class Manager : public SalariedEmployee {
protected:
    int teamSize;

public:
    Manager(string n, double b, int e, int t)
        : SalariedEmployee(n,b,e), teamSize(t) {}

    double calculateSalary() const override {
        return baseSalary + experience*100 + teamSize*200;
    }
};

class Developer : public SalariedEmployee {
protected:
    int projects;

public:
    Developer(string n, double b, int e, int p)
        : SalariedEmployee(n,b,e), projects(p) {}

    double calculateSalary() const override {
        return baseSalary + experience*100 + projects*300;
    }
};

class TeamLead : public Manager, public Developer {
};

int main() {
    vector<Employee*> staff;
    return 0;
}