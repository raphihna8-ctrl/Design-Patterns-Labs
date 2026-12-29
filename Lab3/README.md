# Лабораторна робота № 3
**Тема:** Патерн проектування Будівельник (Builder).  
**Мета:** Здобути навички з реалізації патерна проектування Будівельник.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему побудови SQL-запитів (`QueryBuilder`) мовою **C++** із використанням породжувального патерна проектування **Будівельник (Builder)**.

### Опис архітектури класів:
1. **Інтерфейс `ISQLQueryBuilder` (Будівельник):** визначає спільний набір кроків для покрокового конструювання SQL-запиту (`select`, `where`, `limit`) та метод отримання готового запиту (`getSQL`). Повернення вказівника `ISQLQueryBuilder*` із методів конфігурації дозволяє використовувати зручний ланцюжковий виклик методів (*Method Chaining*).
2. **Клас `MySQLQueryBuilder` (Конкретний будівельник 1):** реалізує інтерфейс `ISQLQueryBuilder` для формування запитів із урахуванням особливостей синтаксису СУБД **MySQL**.
3. **Клас `PostgreSQLQueryBuilder` (Конкретний будівельник 2):** реалізує інтерфейс `ISQLQueryBuilder` для формування запитів із урахуванням синтаксису СУБД **PostgreSQL** (наприклад, специфіки оператора `LIMIT / OFFSET`).
4. **Клієнтський код (`clientCode` та `main`):** демонструє побудову однакового за змістом запиту для обох СУБД через єдиний інтерфейс без прив'язки бізнес-логіки до конкретної бази даних.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду для обох СУБД).*

```cpp
#include <string>
#include <vector>

using namespace std;

// Загальний інтерфейс будівельника запитів
class ISQLQueryBuilder {
public:
    virtual ~ISQLQueryBuilder() = default;

    virtual ISQLQueryBuilder* select(const string& table, const vector<string>& fields) = 0;
    virtual ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") = 0;
    virtual ISQLQueryBuilder* limit(int start, int offset) = 0;

    virtual string getSQL() const = 0;
};

// Будівельник запитів для MySQL
class MySQLQueryBuilder : public ISQLQueryBuilder {
private:
    string query;

public:
    ISQLQueryBuilder* select(const string& table, const vector<string>& fields) override;
    ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") override;
    ISQLQueryBuilder* limit(int start, int offset) override;
    string getSQL() const override;
};

// Будівельник запитів для PostgreSQL
class PostgreSQLQueryBuilder : public ISQLQueryBuilder {
private:
    string query;

public:
    ISQLQueryBuilder* select(const string& table, const vector<string>& fields) override;
    ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") override;
    ISQLQueryBuilder* limit(int start, int offset) override;
    string getSQL() const override;
};

// Приклад клієнтського коду з використанням обох СУБД
void clientCode(ISQLQueryBuilder* queryBuilder) {
    string sql = queryBuilder
        ->select("users", {"name", "email", "password"})
        ->where("age", "18", ">")
        ->where("status", "active")
        ->limit(10, 20)
        ->getSQL();
}

int main() {
    // Звернення до MySQL
    ISQLQueryBuilder* mysqlBuilder = new MySQLQueryBuilder();
    clientCode(mysqlBuilder);
    delete mysqlBuilder;

    // Звернення до PostgreSQL
    ISQLQueryBuilder* postgresBuilder = new PostgreSQLQueryBuilder();
    clientCode(postgresBuilder);
    delete postgresBuilder;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з породжувальним патерном проектування «Будівельник» (Builder). Було спроектовано структуру класів `QueryBuilder` на мові C++, яка дозволяє покроково формувати складні SQL-запити для різних СУБД (MySQL та PostgreSQL) через спільний інтерфейс, ізолюючи специфіку синтаксису кожної бази даних від клієнтського коду.
