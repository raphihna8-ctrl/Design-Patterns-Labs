#include <string>
#include <map>

using namespace std;

// 1. Загальний інтерфейс Сервісу та Замісника
class Downloader {
public:
    virtual ~Downloader() = default;
    virtual string download(const string& url) = 0;
};

// 2. Реальний сервісний клас (завантажує файли напряму з мережі без змін у своєму коді)
class SimpleDownloader : public Downloader {
public:
    string download(const string& url) override;
};

// 3. Клас-Замісник (Proxy): додає кешування завантажених даних поверх SimpleDownloader
class CachingDownloader : public Downloader {
private:
    SimpleDownloader* downloader;
    map<string, string> cache;

public:
    CachingDownloader(SimpleDownloader* downloader);
    string download(const string& url) override;
};

// 4. Клієнтський код (працює з будь-яким об'єктом через інтерфейс Downloader)
void clientCode(Downloader* downloader) {
    // Перше завантаження файлу (відбувається реальний запит)
    string file1 = downloader->download("https://example.com");

    // Повторне завантаження того ж файлу (для Proxy дані беруться з кешу)
    string file2 = downloader->download("https://example.com");
}

int main() {
    // 1. Робота клієнта напряму з реальним завантажувачем
    SimpleDownloader* realDownloader = new SimpleDownloader();
    clientCode(realDownloader);

    // 2. Робота клієнта через Замісник із кешуванням (без зміни SimpleDownloader)
    Downloader* proxyDownloader = new CachingDownloader(realDownloader);
    clientCode(proxyDownloader);

    // Очищення пам'яті
    delete proxyDownloader;
    delete realDownloader;

    return 0;
}
