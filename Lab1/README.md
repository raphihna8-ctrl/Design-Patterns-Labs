# Лабораторна робота № 1
**Тема:** Патерн проектування Одинак (Singleton).  
**Мета:** Здобути навички з реалізації патерна проектування Одинак.

---

## Хід роботи

Для вирішення завдання було спроектовано систему управління файлами користувача мовою **C++** із використанням породжувального патерна проектування **Одинак (Singleton)** та принципу відкритості/закритості (**Open/Closed Principle**).

### Опис архітектури класів:
1. **Інтерфейс `IStorage` (Сховище):** абстрактний базовий клас, який визначає єдиний набір методів для роботи з файлами (`uploadFile`, `downloadFile`, `deleteFile`). Це дозволяє легко розширювати список доступних сховищ у майбутньому без зміни існуючого коду.
2. **Класи `LocalDiskStorage` та `AmazonS3Storage`:** конкретні реалізації сховищ, які наслідують інтерфейс `IStorage` (доступні на старті проекту).
3. **Клас `FileManagerSingleton` (Одинак):** головний менеджер управління файлами.
   * Має **приватний конструктор** та видалені конструктори копіювання, що унеможливлює створення дублікатів об'єкта.
   * Надає статичний метод **`getInstance()`**, який слугує глобальною точкою доступу та завжди повертає єдиний екземпляр класу.
   * Використовує структуру `userStorages` та метод **`setUserStorage()`**, щоб для кожного користувача можна було задати власне сховище окремо.

---

## Структура класів та методів (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри та типи повернення).*

```cpp
#include <string>
#include <vector>
#include <map>

using namespace std;

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual bool uploadFile(const string& fileName, const vector<char>& data) = 0;
    virtual vector<char> downloadFile(const string& fileName) = 0;
    virtual bool deleteFile(const string& fileName) = 0;
};

class LocalDiskStorage : public IStorage {
public:
    bool uploadFile(const string& fileName, const vector<char>& data) override;
    vector<char> downloadFile(const string& fileName) override;
    bool deleteFile(const string& fileName) override;
};

class AmazonS3Storage : public IStorage {
public:
    bool uploadFile(const string& fileName, const vector<char>& data) override;
    vector<char> downloadFile(const string& fileName) override;
    bool deleteFile(const string& fileName) override;
};

class FileManagerSingleton {
private:
    static FileManagerSingleton* instance;
    map<string, IStorage*> userStorages;

    FileManagerSingleton() {}

public:
    FileManagerSingleton(const FileManagerSingleton&) = delete;
    void operator=(const FileManagerSingleton&) = delete;

    static FileManagerSingleton* getInstance();
    void setUserStorage(const string& userId, IStorage* storage);
    bool saveUserFile(const string& userId, const string& fileName, const vector<char>& data);
    vector<char> getUserFile(const string& userId, const string& fileName);
};
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з патерном проектування «Одинак» (Singleton). Було створено структуру класів на мові C++, яка гарантує наявність лише одного екземпляра системи управління файлами, забезпечує глобальний доступ до нього та дозволяє індивідуально налаштовувати й розширювати типи сховищ для кожного користувача.
