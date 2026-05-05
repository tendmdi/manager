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
/// @brief Копирующий конструктор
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
/// @brief виртуальный деструктор
    virtual ~Employee() {}
/// @brief виртуальная функция делает класс абстрактным
    virtual double calculateSalary() const = 0;
/// @brief Виртуальный метод вывода информации
    virtual void getInfo() const {
        cout << "Name: " << name << endl;
    }
/// @brief статистическая функция получения кол-во сотрудников
    static int getCount() {
        return count;
    }
};

int Employee::count = 0;//инициализируем статистическое поле

/// @brief промежуточный класс с зарплатой и стажем
class SalariedEmployee : public Employee {
protected:
    double baseSalary;//зарплата
    int experience;//стаж

public:
 /// @brief Конструктор
    SalariedEmployee(string n, double b, int e)
        : Employee(n), baseSalary(b), experience(e) {}

    /// @brief Копирующий конструктор
    SalariedEmployee(const SalariedEmployee& other)
        : Employee(other) {
        baseSalary = other.baseSalary;
        experience = other.experience;
    }

    /// @brief оператор присваивания
    SalariedEmployee& operator=(const SalariedEmployee& other) {
        if (this == &other) return *this;

        Employee::operator=(other);
        baseSalary = other.baseSalary;
        experience = other.experience;
        return *this;
    }
/// @brief вывод информации
    void getInfo() const override {
        Employee::getInfo();
        cout << "Base: " << baseSalary 
             << " Exp: " << experience << endl;
    }

public:
    double getBaseSalary() const { return baseSalary; }
    int getExperience() const { return experience; }
};


/// @brief Менеджер (добавляет размер команды)
class Manager : virtual public SalariedEmployee {
protected:
    int teamSize;//кол-во подчиненных

public:
    Manager(string n, double b, int e, int t)
        : SalariedEmployee(n,b,e), teamSize(t) {}

    double calculateSalary() const override {
        return baseSalary + experience*100 + teamSize*200;//зарплата+стаж+бонус за команду
    }
};

/// @brief Разработчик (добавляет проекты)
class Developer : virtual public SalariedEmployee {
protected:
    int projects; //кол-во проектов

public:
    Developer(string n, double b, int e, int p)
        : SalariedEmployee(n,b,e), projects(p) {}

    double calculateSalary() const override {
        return baseSalary + experience*100 + projects*300;
    }
};

/// @brief Тимлид (и менеджер, и разработчик)
class TeamLead : public Manager, public Developer {
public:
    TeamLead(string n, double b, int e, int t, int p)
        : SalariedEmployee(n,b,e),
          Manager(n,b,e,t),
          Developer(n,b,e,p) {}

    double calculateSalary() const override {
        return getBaseSalary()+ getExperience()*100+ teamSize*200+ projects*300;
    }
};

int main() {
    vector<Employee*> staff;//массив сотрудников(полиморфизм)

    staff.push_back(new Manager("Ivan",1000,5,3));
    staff.push_back(new Developer("Anna",1200,3,4));
    staff.push_back(new TeamLead("Oleg",1500,6,5,2));

    double sum = 0;//сумма зарплат

    for(auto e : staff) { // полиморфный вызов
        e->getInfo();// виртуальная функция
        double s = e->calculateSalary();// полиморфизм
        cout << "Salary: " << s << endl;
        sum += s;
    }
// вывод статистики
    cout << "Employees: " << Employee::getCount() << endl;
    cout << "Average: " << sum / staff.size() << endl;
// освобождаем память
    for(auto e : staff)
        delete e;

    return 0;
}
