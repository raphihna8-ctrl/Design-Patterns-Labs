#include <string>
#include <vector>

using namespace std;

// Попереднє оголошення класів сутностей для інтерфейсу Відвідувача
class Company;
class Department;
class Employee;

// 1. Загальний інтерфейс Відвідувача (Visitor)
class IVisitor {
public:
    virtual ~IVisitor() = default;
    virtual string visitCompany(const Company* company) = 0;
    virtual string visitDepartment(const Department* department) = 0;
    virtual string visitEmployee(const Employee* employee) = 0;
};

// 2. Загальний інтерфейс Елемента структури (приймає відвідувача)
class IElement {
public:
    virtual ~IElement() = default;
    virtual string accept(IVisitor* visitor) const = 0;
};

// 3. Сутність: Співробітник (Employee)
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

// 4. Сутність: Департамент (Department)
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

// 5. Сутність: Компанія (Company)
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

// 6. Конкретний Відвідувач: Репорт "Зарплатна відомість"
class SalaryReportVisitor : public IVisitor {
public:
    string visitCompany(const Company* company) override;
    string visitDepartment(const Department* department) override;
    string visitEmployee(const Employee* employee) override;
};

// 7. Клієнтський код (отримання репорту для всієї компанії та окремого департаменту)
int main() {
    // Створення співробітників
    Employee* dev1 = new Employee("Senior C++ Developer", 4500.0);
    Employee* dev2 = new Employee("Middle Backend Developer", 2800.0);
    Employee* qa1  = new Employee("QA Automation Engineer", 2500.0);

    // Створення департаментів
    Department* devDepartment = new Department("Відділ розробки", {dev1, dev2});
    Department* qaDepartment  = new Department("Відділ тестування", {qa1});

    // Створення компанії
    Company* techCompany = new Company("TechSolutions UA", {devDepartment, qaDepartment});

    // Створення відвідувача для формування зарплатної відомості
    IVisitor* salaryReport = new SalaryReportVisitor();

    // 1. Отримання репорту "Зарплатна відомість" для всієї компанії
    string companyReport = techCompany->accept(salaryReport);

    // 2. Отримання репорту "Зарплатна відомість" окремо для одного департаменту
    string departmentReport = devDepartment->accept(salaryReport);

    // Очищення пам'яті
    delete salaryReport;
    delete techCompany;
    delete devDepartment;
    delete qaDepartment;
    delete dev1;
    delete dev2;
    delete qa1;

    return 0;
}
