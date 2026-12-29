cpp
#include <string>
#include <vector>
#include <map>

using namespace std;

// Допоміжний клас користувача
class User {
public:
    string username;
};

// 1. Загальний інтерфейс сховищ (дозволяє легко додавати нові сховища у майбутньому)
class IStorage {
public:
    virtual ~IStorage() = default;
    virtual bool uploadFile(const string& fileName, const vector<char>& data) = 0;
    virtual vector<char> downloadFile(const string& fileName) = 0;
    virtual bool deleteFile(const string& fileName) = 0;
};

// 2. Конкретна реалізація: Локальний диск системи
class LocalDiskStorage : public IStorage {
public:
    bool uploadFile(const string& fileName, const vector<char>& data) override;
    vector<char> downloadFile(const string& fileName) override;
    bool deleteFile(const string& fileName) override;
};

// 3. Конкретна реалізація: Сховище Amazon S3
class AmazonS3Storage : public IStorage {
public:
    bool uploadFile(const string& fileName, const vector<char>& data) override;
    vector<char> downloadFile(const string& fileName) override;
    bool deleteFile(const string& fileName) override;
};

// 4. Клас-Одинак (Singleton): Система управління файлами користувача
class FileManagerSingleton {
private:
    // Приватне статичне поле для збереження єдиного екземпляра
    static FileManagerSingleton* instance;
    
    // Відповідність: ID користувача -> обране ним сховище
    map<string, IStorage*> userStorages;

    // Приватний конструктор (забороняє створення об'єктів через new ззовні)
    FileManagerSingleton() {}

public:
    // Заборона копіювання об'єкта-одинака
    FileManagerSingleton(const FileManagerSingleton&) = delete;
    void operator=(const FileManagerSingleton&) = delete;

    // Глобальна точка доступу до єдиного екземпляра
    static FileManagerSingleton* getInstance();

    // Призначення індивідуального сховища для конкретного користувача
    void setUserStorage(const string& userId, IStorage* storage);

    // Робота з файлами від імені конкретного користувача
    bool saveUserFile(const string& userId, const string& fileName, const vector<char>& data);
    vector<char> getUserFile(const string& userId, const string& fileName);
};

// Клієнтський код (демонстрація виклику)
int main() {
    return 0;
}
