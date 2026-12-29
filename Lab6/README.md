# Лабораторна робота № 6
**Тема:** Патерн проектування Замісник (Proxy).  
**Мета:** Здобути навички з реалізації патерна проектування Замісник.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему завантаження файлів із підтримкою кешування мовою **C++** із використанням структурного патерна проектування **Замісник (Proxy)**.

### Опис архітектури класів:
1. **Інтерфейс `Downloader` (Інтерфейс сервісу):** визначає спільний метод `download(url)` для завантаження даних за посиланням. Завдяки спільному інтерфейсу клієнтський код може однаково працювати як із реальним завантажувачем, так і з його замісником.
2. **Клас `SimpleDownloader` (Реальний сервіс):** реалізує інтерфейс `Downloader` і відповідає за безпосереднє завантаження файлів. За умовою завдання код цього класу залишається незмінним.
3. **Клас `CachingDownloader` (Замісник / Proxy):** реалізує той самий інтерфейс `Downloader`, містить посилання на об'єкт `SimpleDownloader` та словник `cache` для збереження вже завантажених файлів. При повторному запиті за тією самою адресою замісник повертає збережені дані з кешу без повторного звернення до мережі.
4. **Клієнтський код (`clientCode` та `main`):** демонструє роботу системи спочатку з базовим класом `SimpleDownloader`, а потім — через кешуючу обгортку `CachingDownloader`.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду).*

```cpp
#include <string>
#include <map>

using namespace std;

// Загальний інтерфейс завантажувача
class Downloader {
public:
    virtual ~Downloader() = default;
    virtual string download(const string& url) = 0;
};

// Реальний клас завантаження файлів (без змін)
class SimpleDownloader : public Downloader {
public:
    string download(const string& url) override;
};

// Клас-Замісник (Proxy) з механізмом кешування
class CachingDownloader : public Downloader {
private:
    SimpleDownloader* downloader;
    map<string, string> cache;

public:
    CachingDownloader(SimpleDownloader* downloader);
    string download(const string& url) override;
};

// Клієнтський код
void clientCode(Downloader* downloader) {
    // Перше звернення за файлом
    string file1 = downloader->download("https://example.com");

    // Повторне звернення за тим самим файлом (повертається з кешу)
    string file2 = downloader->download("https://example.com");
}

int main() {
    // Використання реального завантажувача
    SimpleDownloader* realDownloader = new SimpleDownloader();
    clientCode(realDownloader);

    // Використання Замісника з кешуванням
    Downloader* proxyDownloader = new CachingDownloader(realDownloader);
    clientCode(proxyDownloader);

    delete proxyDownloader;
    delete realDownloader;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився зі структурним патерном проектування «Замісник» (Proxy). Було реалізовано кешуючий клас-замісник `CachingDownloader` мовою C++, який перехоплює виклики до `SimpleDownloader` та зберігає результати повторних запитів без внесення змін у код існуючого класу завантаження.
