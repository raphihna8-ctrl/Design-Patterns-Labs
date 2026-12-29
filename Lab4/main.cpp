#include <string>

using namespace std;

// 1. Існуючий клієнтський інтерфейс (за умовою змінювати його не можна)
class Notification {
public:
    virtual ~Notification() = default;
    virtual void send(const string& title, const string& message) = 0;
};

// 2. Існуючий клас для відправки Email
class EmailNotification : public Notification {
private:
    string adminEmail;

public:
    EmailNotification(const string& adminEmail);
    void send(const string& title, const string& message) override;
};

// 3. Сторонній сервіс 1: API месенджера Slack (має несумісний інтерфейс)
class SlackApi {
private:
    string login;
    string apiKey;

public:
    SlackApi(const string& login, const string& apiKey);
    void logIn();
    void sendMessage(const string& chatId, const string& message);
};

// 4. Адаптер для Slack (робить SlackApi сумісним з інтерфейсом Notification)
class SlackNotificationAdapter : public Notification {
private:
    SlackApi* slack;
    string chatId;

public:
    SlackNotificationAdapter(SlackApi* slack, const string& chatId);
    void send(const string& title, const string& message) override;
};

// 5. Сторонній сервіс 2: Сервіс відправки SMS (має несумісний інтерфейс)
class SmsService {
public:
    void sendSms(const string& phone, const string& sender, const string& text);
};

// 6. Адаптер для SMS (робить SmsService сумісним з інтерфейсом Notification)
class SmsNotificationAdapter : public Notification {
private:
    SmsService* smsService;
    string phone;
    string sender;

public:
    SmsNotificationAdapter(SmsService* smsService, const string& phone, const string& sender);
    void send(const string& title, const string& message) override;
};

// 7. Клієнтський код (працює з усіма сповіщеннями через єдиний інтерфейс)
void clientCode(Notification* notification, const string& title, const string& message) {
    notification->send(title, message);
}

int main() {
    // 1. Відправка звичайного Email-сповіщення
    Notification* emailNotifier = new EmailNotification("admin@example.com");
    clientCode(emailNotifier, "Звіт системи", "Резервне копіювання успішно завершено.");
    delete emailNotifier;

    // 2. Відправка сповіщення у Slack через адаптер
    SlackApi* slackApi = new SlackApi("bot_login", "xoxb-secret-api-key");
    Notification* slackNotifier = new SlackNotificationAdapter(slackApi, "chat_alerts_01");
    clientCode(slackNotifier, "Тривога сервера", "Високе навантаження на CPU!");
    delete slackNotifier;
    delete slackApi;

    // 3. Відправка SMS-сповіщення через адаптер
    SmsService* smsService = new SmsService();
    Notification* smsNotifier = new SmsNotificationAdapter(smsService, "+380991234567", "InfoSystem");
    clientCode(smsNotifier, "Код підтвердження", "Ваш код доступу: 4829");
    delete smsNotifier;
    delete smsService;

    return 0;
}
