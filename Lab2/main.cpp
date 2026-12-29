#include <string>

using namespace std;

// 1. Загальний інтерфейс Продукту (Соціальна мережа)
class ISocialNetwork {
public:
    virtual ~ISocialNetwork() = default;
    virtual bool logIn() = 0;
    virtual bool createPost(const string& message) = 0;
    virtual void logOut() = 0;
};

// 2. Конкретний продукт 1: Facebook (поля login та password)
class Facebook : public ISocialNetwork {
private:
    string login;
    string password;

public:
    Facebook(const string& login, const string& password);
    bool logIn() override;
    bool createPost(const string& message) override;
    void logOut() override;
};

// 3. Конкретний продукт 2: LinkedIn (поля email та password)
class LinkedIn : public ISocialNetwork {
private:
    string email;
    string password;

public:
    LinkedIn(const string& email, const string& password);
    bool logIn() override;
    bool createPost(const string& message) override;
    void logOut() override;
};

// 4. Базовий клас Творця (Оголошує фабричний метод)
class SocialNetworkPoster {
public:
    virtual ~SocialNetworkPoster() = default;

    // Фабричний метод, який перевизначатимуть підкласи
    virtual ISocialNetwork* getSocialNetwork() = 0;

    // Загальна бізнес-логіка публікації повідомлення
    void post(const string& message);
};

// 5. Конкретний творець 1: Фабрика для Facebook
class FacebookPoster : public SocialNetworkPoster {
private:
    string login;
    string password;

public:
    FacebookPoster(const string& login, const string& password);
    ISocialNetwork* getSocialNetwork() override;
};

// 6. Конкретний творець 2: Фабрика для LinkedIn
class LinkedInPoster : public SocialNetworkPoster {
private:
    string email;
    string password;

public:
    LinkedInPoster(const string& email, const string& password);
    ISocialNetwork* getSocialNetwork() override;
};

// 7. Клієнтський код (приклад публікації в обох соціальних мережах)
int main() {
    // Публікація повідомлення у Facebook
    SocialNetworkPoster* facebookPoster = new FacebookPoster("ivan_petrenko", "fb_pass_123");
    facebookPoster->post("Привіт, Facebook! Це тестовий допис.");
    delete facebookPoster;

    // Публікація повідомлення у LinkedIn
    SocialNetworkPoster* linkedInPoster = new LinkedInPoster("ivan.petrenko@example.com", "li_pass_456");
    linkedInPoster->post("Вітаю колег у LinkedIn! Опубліковано через Фабричний метод.");
    delete linkedInPoster;

    return 0;
}
