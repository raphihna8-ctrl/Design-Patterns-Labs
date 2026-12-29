# Лабораторна робота № 9
**Тема:** Патерн проектування Відвідувач (Visitor).  
**Мета:** Здобути навички з реалізації патерна проектування Відвідувач.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему формування звіту «Зарплатна відомість» для організаційної структури компанії мовою **C++** із використанням поведінкового патерна проектування **Відвідувач (Visitor)**.

### Опис архітектури класів:
1. **Інтерфейс `IVisitor` (Відвідувач):** оголошує методи відвідування для кожного типу сутностей (`visitCompany`, `visitDepartment`, `visitEmployee`).
2. **Інтерфейс `IElement` (Елемент структури):** оголошує метод `accept(IVisitor*)`, що реалізує механізм подвійної диспетчеризації (*Double Dispatch*).
3. **Класи сутностей (`Employee`, `Department`, `Company`):**
   * `Employee` зберігає посаду (`position`) та зарплату (`salary`) співробітника.
   * `Department` зберігає масив співробітників (`vector<Employee*>`).
   * `Company` зберігає масив департаментів (`vector<Department*>`).
   Кожен із цих класів реалізує метод `accept()`, делегуючи обробку відповідному методу відвідувача.
4. **Клас `SalaryReportVisitor` (Конкретний відвідувач):** реалізує логіку збору даних та формування репорту «Зарплатна відомість» без зміни коду самих класів сутностей.
5. **Клієнтський код (`main`):** демонструє створення ієрархії компанії та отримання зарплатної відомості як для всієї компанії (`techCompany->accept(salaryReport)`), так і окремо для конкретного департаменту (`devDepartment->accept(salaryReport)`).

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду).*

```cpp
#include <string>
#include <vector>

using namespace std;

class Company;
class Department;
class Employee;

// Загальний інтерфейс Відвідувача
class IVisitor {
public:
    virtual ~IVisitor() = default;
    virtual string visitCompany(const Company* company) = 0;
    virtual string visitDepartment(const Department* department) = 0;
    virtual string visitEmployee(const Employee* employee) = 0;
};

// Інтерфейс елемента організаційної структури
class IElement {
public:
    virtual ~IElement() = default;
    virtual string accept(IVisitor* visitor) const = 0;
};

// Сутність: Співробітник
class Employee : public IElement {
private:
    string position;
    double salary;

public:
    Employee(const string& position, double salary);
    string getPosition() const;
    double getSalary() const;

    string accept(IVisitor* visitor) const override;
};

// Сутність: Департамент
class Department : public IElement {
private:
    string name;
    vector<Employee*> employees;

public:
    Department(const string& name, const vector<Employee*>& employees);
    string getName() const;
    const vector<Employee*>& getEmployees() const;

    string accept(IVisitor* visitor) const override;
};

// Сутність: Компанія
class Company : public IElement {
private:
    string name;
    vector<Department*> departments;

public:
    Company(const string& name, const vector<Department*>& departments);
    string getName() const;
    const vector<Department*>& getDepartments() const;

    string accept(IVisitor* visitor) const override;
};

// Конкретний відвідувач: Зарплатна відомість
class SalaryReportVisitor : public IVisitor {
public:
    string visitCompany(const Company* company) override;
    string visitDepartment(const Department* department) override;
    string visitEmployee(const Employee* employee) override;
};

// Клієнтський код
int main() {
    Employee* dev1 = new Employee("Senior C++ Developer", 4500.0);
    Employee* dev2 = new Employee("Middle Backend Developer", 2800.0);
    Employee* qa1  = new Employee("QA Automation Engineer", 2500.0);

    Department* devDepartment = new Department("Відділ розробки", {dev1, dev2});
    Department* qaDepartment  = new Department("Відділ тестування", {qa1});

    Company* techCompany = new Company("TechSolutions UA", {devDepartment, qaDepartment});

    IVisitor* salaryReport = new SalaryReportVisitor();

    // Отримання репорту для всієї компанії
    string companyReport = techCompany->accept(salaryReport);

    // Отримання репорту окремо для одного департаменту
    string departmentReport = devDepartment->accept(salaryReport);

    delete salaryReport;
    delete techCompany;
    delete devDepartment;
    delete qaDepartment;
    delete dev1;
    delete dev2;
    delete qa1;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з поведінковим патерном проектування «Відвідувач» (Visitor). Було реалізовано структуру класів компанії, департаментів та співробітників мовою C++, що дозволяє формувати репорт «Зарплатна відомість» як для всієї організації, так і для окремих її підрозділів без перевантаження класів предметної області логікою генерації звітів.
