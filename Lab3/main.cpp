#include <string>
#include <vector>

using namespace std;

// 1. Загальний інтерфейс Будівельника SQL-запитів
class ISQLQueryBuilder {
public:
    virtual ~ISQLQueryBuilder() = default;

    // Кроки побудови запиту (повертають вказівник на інтерфейс для ланцюжкових викликів)
    virtual ISQLQueryBuilder* select(const string& table, const vector<string>& fields) = 0;
    virtual ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") = 0;
    virtual ISQLQueryBuilder* limit(int start, int offset) = 0;

    // Метод отримання готового результату (SQL-рядка)
    virtual string getSQL() const = 0;
};

// 2. Конкретний Будівельник 1: для СУБД MySQL
class MySQLQueryBuilder : public ISQLQueryBuilder {
private:
    string query;

public:
    ISQLQueryBuilder* select(const string& table, const vector<string>& fields) override;
    ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") override;
    ISQLQueryBuilder* limit(int start, int offset) override;
    string getSQL() const override;
};

// 3. Конкретний Будівельник 2: для СУБД PostgreSQL
class PostgreSQLQueryBuilder : public ISQLQueryBuilder {
private:
    string query;

public:
    ISQLQueryBuilder* select(const string& table, const vector<string>& fields) override;
    ISQLQueryBuilder* where(const string& field, const string& value, const string& operatorType = "=") override;
    ISQLQueryBuilder* limit(int start, int offset) override;
    string getSQL() const override;
};

// 4. Клієнтський код (приклад побудови запитів для обох СУБД)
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
