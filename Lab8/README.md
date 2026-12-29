# Лабораторна робота № 8
**Тема:** Патерн проектування Шаблонний метод (Template Method).  
**Мета:** Здобути навички з реалізації патерна проектування Шаблонний метод.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему оновлення сутностей через REST API мовою **C++** із використанням поведінкового патерна проектування **Шаблонний метод (Template Method)**.

### Опис архітектури класів:
1. **Клас `EntityUpdater` (Базовий абстрактний клас):** визначає загальний шаблонний метод `update()`, який задає фіксовану послідовність кроків оновлення сутності:
   * отримання об'єкта (`getEntity`);
   * валідація вхідних даних (`validateData`);
   * формування запиту на збереження (`saveRequest`);
   * формування відповіді з кодом і статусом (`buildResponse`).
   Також у класі передбачено методи-хуки (`beforeValidation`, `onValidationFailed`, `afterSave`, `customizeResponse`), які дозволяють точково змінювати поведінку без переписування базового алгоритму.
2. **Клас `ProductUpdater` (Оновлення Товару):** реалізує роботу з товарами та перевизначає хук `onValidationFailed()` для відправки сповіщення адміністратору в месенджер у разі провалу валідації.
3. **Клас `UserUpdater` (Оновлення Користувача):** перевизначає хук `beforeValidation()`, щоб видалити поле `email` із вхідних даних і заборонити його зміну, незважаючи на загальні правила валідації.
4. **Клас `OrderUpdater` (Оновлення Замовлення):** перевизначає хук `customizeResponse()`, додаючи до стандартного коду та статусу відповіді JSON-подання сутності Замовлення.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри та типи повернення).*

```cpp
#include <string>
#include <map>

using namespace std;

// Структура REST API відповіді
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

// Базовий клас із Шаблонним методом
class EntityUpdater {
public:
    virtual ~EntityUpdater() = default;

    // Шаблонний метод
    ApiResponse update(int entityId, const map<string, string>& newData);

protected:
    // Основні кроки
    virtual Entity* getEntity(int entityId) = 0;
    virtual bool validateData(const Entity* entity, const map<string, string>& data);
    virtual void saveRequest(Entity* entity, const map<string, string>& data) = 0;
    virtual ApiResponse buildResponse(int code, const string& status, const Entity* entity);

    // Хуки (перехоплювачі)
    virtual void beforeValidation(map<string, string>& data) {}
    virtual void onValidationFailed(const Entity* entity) {}
    virtual void afterSave(const Entity* entity) {}
    virtual void customizeResponse(ApiResponse& response, const Entity* entity) {}
};

// 1. Товар
class ProductUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;
    void onValidationFailed(const Entity* entity) override;
};

// 2. Користувач
class UserUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;
    void beforeValidation(map<string, string>& data) override;
};

// 3. Замовлення
class OrderUpdater : public EntityUpdater {
protected:
    Entity* getEntity(int entityId) override;
    void saveRequest(Entity* entity, const map<string, string>& data) override;
    void customizeResponse(ApiResponse& response, const Entity* entity) override;
};

// Клієнтський код
int main() {
    map<string, string> updateData = {{"name", "Нове значення"}, {"email", "new@example.com"}};

    EntityUpdater* productUpdater = new ProductUpdater();
    ApiResponse productResp = productUpdater->update(10, updateData);

    EntityUpdater* userUpdater = new UserUpdater();
    ApiResponse userResp = userUpdater->update(25, updateData);

    EntityUpdater* orderUpdater = new OrderUpdater();
    ApiResponse orderResp = orderUpdater->update(104, updateData);

    delete productUpdater;
    delete userUpdater;
    delete orderUpdater;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з поведінковим патерном проектування «Шаблонний метод» (Template Method). Було спроектовано базовий клас `EntityUpdater` мовою C++, який фіксує загальний алгоритм оновлення даних через REST API та надає набір хуків для гнучкої адаптації логіки під специфічні вимоги сутностей Товар, Користувач і Замовлення без дублювання коду.
