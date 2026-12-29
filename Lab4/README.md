# Лабораторна робота № 4
**Тема:** Патерн проектування Адаптер (Adapter).  
**Мета:** Здобути навички з реалізації патерна проектування Адаптер.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему розсилки сповіщень мовою **C++** із використанням структурного патерна проектування **Адаптер (Adapter)**.

### Опис архітектури класів:
1. **Інтерфейс `Notification` (Клієнтський інтерфейс):** визначає базовий метод `send(title, message)`, із яким працює вся існуюча система. За умовою завдання цей інтерфейс залишено без змін.
2. **Клас `EmailNotification`:** існуюча реалізація для відправки електронних листів адміністратору (`adminEmail`).
3. **Сервіс `SlackApi` та адаптер `SlackNotificationAdapter`:**
   * `SlackApi` вимагає авторизації за допомогою `login` і `apiKey` та приймає `chatId` для відправки повідомлення.
   * `SlackNotificationAdapter` реалізує інтерфейс `Notification`, обгортає об'єкт `SlackApi` і перетворює стандартний виклик `send(title, message)` у формат, зрозумілий для Slack API.
4. **Сервіс `SmsService` та адаптер `SmsNotificationAdapter`:**
   * `SmsService` відправляє повідомлення, приймаючи номер телефону отримувача (`phone`) та ім'я відправника (`sender`).
   * `SmsNotificationAdapter` реалізує інтерфейс `Notification`, зберігає `phone` і `sender` та делегує відправку сервісу `SmsService`.
5. **Клієнтський код (`clientCode` та `main`):** демонструє відправку Email, повідомлення у Slack та SMS через єдиний інтерфейс `Notification`.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду).*

```cpp
#include <string>

using namespace std;

// Базовий інтерфейс сповіщень (без змін)
class Notification {
public:
    virtual ~Notification() = default;
    virtual void send(const string& title, const string& message) = 0;
};

// Існуючий клас відправки Email
class EmailNotification : public Notification {
private:
    string adminEmail;

public:
    EmailNotification(const string& adminEmail);
    void send(const string& title, const string& message) override;
};

// Сторонній сервіс Slack
class SlackApi {
private:
    string login;
    string apiKey;

public:
    SlackApi(const string& login, const string& apiKey);
    void logIn();
    void sendMessage(const string& chatId, const string& message);
};

// Адаптер для Slack
class SlackNotificationAdapter : public Notification {
private:
    SlackApi* slack;
    string chatId;

public:
    SlackNotificationAdapter(SlackApi* slack, const string& chatId);
    void send(const string& title, const string& message) override;
};

// Сторонній сервіс SMS
class SmsService {
public:
    void sendSms(const string& phone, const string& sender, const string& text);
};

// Адаптер для SMS
class SmsNotificationAdapter : public Notification {
private:
    SmsService* smsService;
    string phone;
    string sender;

public:
    SmsNotificationAdapter(SmsService* smsService, const string& phone, const string& sender);
    void send(const string& title, const string& message) override;
};

// Клієнтський код
void clientCode(Notification* notification, const string& title, const string& message) {
    notification->send(title, message);
}

int main() {
    // Відправка Email
    Notification* emailNotifier = new EmailNotification("admin@example.com");
    clientCode(emailNotifier, "Звіт системи", "Резервне копіювання успішно завершено.");
    delete emailNotifier;

    // Відправка у Slack через адаптер
    SlackApi* slackApi = new SlackApi("bot_login", "xoxb-secret-api-key");
    Notification* slackNotifier = new SlackNotificationAdapter(slackApi, "chat_alerts_01");
    clientCode(slackNotifier, "Тривога сервера", "Високе навантаження на CPU!");
    delete slackNotifier;
    delete slackApi;

    // Відправка SMS через адаптер
    SmsService* smsService = new SmsService();
    Notification* smsNotifier = new SmsNotificationAdapter(smsService, "+380991234567", "InfoSystem");
    clientCode(smsNotifier, "Код підтвердження", "Ваш код доступу: 4829");
    delete smsNotifier;
    delete smsService;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився зі структурним патерном проектування «Адаптер» (Adapter). Було розроблено класи-обгортки для сервісів Slack та SMS мовою C++, що дозволило інтегрувати їх в існуючу систему сповіщень без зміни базового інтерфейсу `Notification` та клієнтського коду.
