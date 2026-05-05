#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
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

    static double getAverageSalary(const vector<Employee*>& staff)
    {
        double sum = 0; // сумма зарплат

        for (auto e : staff) { // проходим по всем сотрудникам
            sum += e->calculateSalary(); // полиморфный вызов
        }

        return (staff.empty()) ? 0 : sum / staff.size(); // защита от деления на 0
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

    double getBaseSalary() const { return baseSalary; }
    int getExperience() const { return experience; }

};


/// @brief Менеджер (добавляет размер команды)
class Manager : virtual public SalariedEmployee {
protected:
    int teamSize;

public:
    Manager(string n, double b, int e, int t)
        : SalariedEmployee(n,b,e), teamSize(t) {}

    double calculateSalary() const override {
        if (teamSize < 0) // исключение
            throw invalid_argument("teamSize < 0");

        return baseSalary + experience*100 + teamSize*200;
    }

    int getTeamSize() const { return teamSize; }
};

/// @brief Разработчик (добавляет проекты)
class Developer : virtual public SalariedEmployee {
protected:
    int* projects; // было int - стало указатель

public:
    Developer(string n, double b, int e, int p)
        : SalariedEmployee(n,b,e)
    {
        projects = new int(p); // динамика
    }

    // deep copy
    Developer(const Developer& other)
        : SalariedEmployee(other)
    {
        projects = new int(*other.projects);
    }

    // operator=
    Developer& operator=(const Developer& other)
    {
        if (this == &other) return *this;

        SalariedEmployee::operator=(other);

        delete projects;
        projects = new int(*other.projects);

        return *this;
    }

    //деструктор
    ~Developer()
    {
        delete projects;
    }

    double calculateSalary() const override {
        if (*projects < 0) // исключение
            throw invalid_argument("projects < 0");

        return baseSalary + experience*100 + (*projects)*300;
    }

    int getProjects() const { return *projects; }
};

/// @brief Тимлид (и менеджер, и разработчик)
class TeamLead : public Manager, public Developer {
public:
    TeamLead(string n, double b, int e, int t, int p)
        : SalariedEmployee(n, b, e),
          Manager(n, b, e, t),
          Developer(n, b, e, p) {}

    // copy constructor
    TeamLead(const TeamLead& other)
        : SalariedEmployee(other),
          Manager(other),
          Developer(other) {}

    // operator=
    TeamLead& operator=(const TeamLead& other) {
        if (this == &other) return *this;

        SalariedEmployee::operator=(other);
        Developer::operator=(other);

        return *this;
    }

    double calculateSalary() const override {
        return getBaseSalary()
             + getExperience() * 100
             + getTeamSize() * 200
             + getProjects() * 300;
    }
};

int main() {
    vector<Employee*> staff;

    staff.push_back(new Manager("Ivan",1000,5,3));
    staff.push_back(new Developer("Anna",1200,3,4));
    staff.push_back(new TeamLead("Oleg",1500,6,5,2));

    cout << "=== INFO ===\n";

    try { // обработка исключений
        for(auto e : staff) {
            e->getInfo();
            cout << "Salary: " << e->calculateSalary() << endl;
            cout << "----------------\n";
        }
    }
    catch (const exception& ex) {
        cout << "Error: " << ex.what() << endl;
    }

    cout << "Employees: " << Employee::getCount() << endl;
    cout << "Average salary: "
         << Employee::getAverageSalary(staff)
         << endl;

    // тест копирования
    cout << "\n=== COPY TEST ===\n";
    Developer d1("Test", 1000, 5, 3);
    Developer d2 = d1; // copy

    for (auto e : staff)
        delete e;

    return 0;
}
