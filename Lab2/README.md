# Лабораторна робота № 2
**Тема:** Патерн проектування Фабричний метод (Factory Method).  
**Мета:** Здобути навички з реалізації патерна проектування Фабричний метод.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему публікації повідомлень у соціальних мережах мовою **C++** із використанням породжувального патерна проектування **Фабричний метод (Factory Method)**.

### Опис архітектури класів:
1. **Інтерфейс `ISocialNetwork` (Продукт):** визначає спільний інтерфейс для всіх соціальних мереж (`logIn`, `createPost`, `logOut`). Це дозволяє легко додавати нові мережі в майбутньому без зміни основного коду публікації.
2. **Класи `Facebook` та `LinkedIn` (Конкретні продукти):** реалізують інтерфейс `ISocialNetwork` та зберігають необхідні облікові дані (`login` і `password` для Facebook; `email` і `password` для LinkedIn).
3. **Клас `SocialNetworkPoster` (Базовий Творець):** оголошує абстрактний фабричний метод `getSocialNetwork()` та містить метод `post()`, який працює з будь-якою соціальною мережею через її спільний інтерфейс.
4. **Класи `FacebookPoster` та `LinkedInPoster` (Конкретні Творці):** перевизначають фабричний метод `getSocialNetwork()`, повертаючи об'єкт відповідної соціальної мережі з переданими даними авторизації.
5. **Клієнтський код (`main`):** демонструє створення об'єктів-публікаторів та виклик методу публікації повідомлень для Facebook і LinkedIn.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад виклику у функції `main`).*

```cpp
#include <string>

using namespace std;

// Загальний інтерфейс соціальної мережі
class ISocialNetwork {
public:
    virtual ~ISocialNetwork() = default;
    virtual bool logIn() = 0;
    virtual bool createPost(const string& message) = 0;
    virtual void logOut() = 0;
};

// Конкретна мережа: Facebook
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

// Конкретна мережа: LinkedIn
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

// Базовий клас Творця
class SocialNetworkPoster {
public:
    virtual ~SocialNetworkPoster() = default;
    virtual ISocialNetwork* getSocialNetwork() = 0;
    void post(const string& message);
};

// Конкретний Творець для Facebook
class FacebookPoster : public SocialNetworkPoster {
private:
    string login;
    string password;

public:
    FacebookPoster(const string& login, const string& password);
    ISocialNetwork* getSocialNetwork() override;
};

// Конкретний Творець для LinkedIn
class LinkedInPoster : public SocialNetworkPoster {
private:
    string email;
    string password;

public:
    LinkedInPoster(const string& email, const string& password);
    ISocialNetwork* getSocialNetwork() override;
};

// Приклад публікації повідомлень в обох соціальних мережах
int main() {
    SocialNetworkPoster* facebookPoster = new FacebookPoster("ivan_petrenko", "fb_pass_123");
    facebookPoster->post("Привіт, Facebook! Це тестовий допис.");
    delete facebookPoster;

    SocialNetworkPoster* linkedInPoster = new LinkedInPoster("ivan.petrenko@example.com", "li_pass_456");
    linkedInPoster->post("Вітаю колег у LinkedIn! Опубліковано через Фабричний метод.");
    delete linkedInPoster;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з породжувальним патерном проектування «Фабричний метод» (Factory Method). Було спроектовано систему публікації дописів на мові C++, яка відокремлює логіку створення підключень до різних соціальних мереж від бізнес-логіки відправлення повідомлень, що забезпечує легке масштабування системи в майбутньому.
