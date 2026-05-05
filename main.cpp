#include <iostream>
#include <vector>
#include <string>
using namespace std;
/// @brief абстрактный класс сотрудник
class Employee { 
protected:
    string name;//имя сотрудника
    static int count;//общее число сотрудников

public:/// @brief конструктор
    Employee(string n) : name(n) {
        count++; //увеличиваем при создании обьекта
    }

    Employee(const Employee& other) {
        name = other.name;      // копируем имя
        count++;                // считаем новый объект
    }

    /// @brief Оператор присваивания
    Employee& operator=(const Employee& other) {
        if (this == &other) return *this; // защита от самоприсваивания

        name = other.name;      // копируем данные
        return *this;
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

public:
    double getBaseSalary() const { return baseSalary; }
    int getExperience() const { return experience; }
};



class Manager : virtual public SalariedEmployee {
protected:
    int teamSize;

public:
    Manager(string n, double b, int e, int t)
        : SalariedEmployee(n,b,e), teamSize(t) {}

    double calculateSalary() const override {
        return baseSalary + experience*100 + teamSize*200;
    }
};

class Developer : virtual public SalariedEmployee {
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
public:
    TeamLead(string n, double b, int e, int t, int p)
        : SalariedEmployee(n,b,e),
          Manager(n,b,e,t),
          Developer(n,b,e,p) {}

    double calculateSalary() const override {
        return getBaseSalary()
             + getExperience()*100
             + teamSize*200
             + projects*300;
    }
};

int main() {
    vector<Employee*> staff;

    staff.push_back(new Manager("Ivan",1000,5,3));
    staff.push_back(new Developer("Anna",1200,3,4));
    staff.push_back(new TeamLead("Oleg",1500,6,5,2));

    double sum = 0;

    for(auto e : staff) {
        e->getInfo();
        double s = e->calculateSalary();
        cout << "Salary: " << s << endl;
        sum += s;
    }

    cout << "Employees: " << Employee::getCount() << endl;
    cout << "Average: " << sum / staff.size() << endl;

    for(auto e : staff)
        delete e;

    return 0;
}
