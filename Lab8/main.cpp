#include <string>
#include <map>

using namespace std;

// Допоміжна структура REST API відповіді
struct ApiResponse {
    int statusCode;
    string statusText;
    string jsonBody;
};

// Базова модель сутності
class Entity {
public:
    int id;
    map<string, string> fields;
    virtual ~Entity() = default;
};

// 1. Базовий клас із Шаблонним методом (REST API оновлення сутностей)
class EntityUpdater {
public:
    virtual ~EntityUpdater() = default;

    // ШАБЛОННИЙ МЕТОД (фіксований кістяк алгоритму оновлення)
    ApiResponse update(int entityId, const map<string, string>& newData);

protected:
    // Базові кроки алгоритму
    virtual Entity* getEntity(int entityId) = 0;
    virtual bool validateData(const Entity* entity, const map<string, string>& data);
    virtual void saveRequest(Entity* entity, const map<string, string>& data) = 0;
    virtual ApiResponse buildResponse(int code, const string& status, const Entity* entity);

    // Хуки (перехоплювачі) для точкової зміни процесу в підкласах
    virtual void beforeValidation(map<string, string>& data) {}
    virtual void onValidationFailed(const Entity* entity) {}
    virtual void afterSave(const Entity* entity) {}
    virtual void customizeResponse(ApiResponse& response, const Entity* entity) {}
};

// 2. Конкретний клас для сутності Товар (Product)
class ProductUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;

    // Хук: якщо товар не пройшов валідацію — сповіщаємо адміністратора в месенджер
    void onValidationFailed(const Entity* entity) override;
};

// 3. Конкретний клас для сутності Користувач (User)
class UserUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;

    // Хук: видаляємо поле email перед валідацією та збереженням, щоб заборонити його зміну
    void beforeValidation(map<string, string>& data) override;
};

// 4. Конкретний клас для сутності Замовлення (Order)
class OrderUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;

    // Хук: додаємо JSON-подання сутності Замовлення до стандартної відповіді
    void customizeResponse(ApiResponse& response, const Entity* entity) override;
};

// Клієнтський код (демонстрація виклику шаблонного методу для всіх трьох сутностей)
int main() {
    map<string, string> updateData = {{"name", "Нове значення"}, {"email", "new@example.com"}};

    // 1. Оновлення Товару
    EntityUpdater* productUpdater = new ProductUpdater();
    ApiResponse productResp = productUpdater->update(10, updateData);

    // 2. Оновлення Користувача
    EntityUpdater* userUpdater = new UserUpdater();
    ApiResponse userResp = userUpdater->update(25, updateData);

    // 3. Оновлення Замовлення
    EntityUpdater* orderUpdater = new OrderUpdater();
    ApiResponse orderResp = orderUpdater->update(104, updateData);

    delete productUpdater;
    delete userUpdater;
    delete orderUpdater;

    return 0;
}
