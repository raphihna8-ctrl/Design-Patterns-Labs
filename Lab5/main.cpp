#include <string>

using namespace std;

// 1. Інтерфейс Реалізації (Подання сторінки)
class Renderer {
public:
    virtual ~Renderer() = default;
    virtual string renderTitle(const string& title) const = 0;
    virtual string renderTextBlock(const string& text) const = 0;
    virtual string renderImage(const string& url) const = 0;
    virtual string renderLink(const string& url, const string& title) const = 0;
    virtual string renderHeader() const = 0;
    virtual string renderFooter() const = 0;
};

// 2. Конкретні реалізації подань (HTML, JSON, XML)
class HTMLRenderer : public Renderer {
public:
    string renderTitle(const string& title) const override;
    string renderTextBlock(const string& text) const override;
    string renderImage(const string& url) const override;
    string renderLink(const string& url, const string& title) const override;
    string renderHeader() const override;
    string renderFooter() const override;
};

class JsonRenderer : public Renderer {
public:
    string renderTitle(const string& title) const override;
    string renderTextBlock(const string& text) const override;
    string renderImage(const string& url) const override;
    string renderLink(const string& url, const string& title) const override;
    string renderHeader() const override;
    string renderFooter() const override;
};

class XmlRenderer : public Renderer {
public:
    string renderTitle(const string& title) const override;
    string renderTextBlock(const string& text) const override;
    string renderImage(const string& url) const override;
    string renderLink(const string& url, const string& title) const override;
    string renderHeader() const override;
    string renderFooter() const override;
};

// 3. Допоміжний клас Товару (Product)
class Product {
private:
    int id;
    string title;
    string description;
    string image;

public:
    Product(int id, const string& title, const string& description, const string& image);
    int getId() const;
    string getTitle() const;
    string getDescription() const;
    string getImage() const;
};

// 4. Базовий клас Абстракції (Сторінка — містить посилання на Renderer, що і є "Мостом")
class Page {
protected:
    Renderer* renderer;

public:
    Page(Renderer* renderer);
    virtual ~Page() = default;

    // Метод для зміни подання "на льоту"
    void changeRenderer(Renderer* newRenderer);

    // Метод рендерингу сторінки
    virtual string view() const = 0;
};

// 5. Розширена абстракція 1: Проста сторінка (SimplePage)
class SimplePage : public Page {
private:
    string title;
    string content;

public:
    SimplePage(Renderer* renderer, const string& title, const string& content);
    string view() const override;
};

// 6. Розширена абстракція 2: Сторінка товару (ProductPage)
class ProductPage : public Page {
private:
    Product* product;

public:
    ProductPage(Renderer* renderer, Product* product);
    string view() const override;
};

// 7. Клієнтський код (умовний рендеринг обох типів сторінок у кількох форматах)
void clientCode(const Page* page) {
    string renderedOutput = page->view();
}

int main() {
    // Створюємо різні типи подання (Renderer)
    Renderer* htmlRenderer = new HTMLRenderer();
    Renderer* jsonRenderer = new JsonRenderer();
    Renderer* xmlRenderer = new XmlRenderer();

    // 1. Рендеринг простої сторінки (SimplePage) у HTML та JSON
    Page* simplePage = new SimplePage(htmlRenderer, "Головна", "Ласкаво просимо на наш сайт!");
    clientCode(simplePage);

    simplePage->changeRenderer(jsonRenderer);
    clientCode(simplePage);

    // 2. Рендеринг сторінки товару (ProductPage) у HTML та XML
    Product* laptop = new Product(101, "Ноутбук Pro", "Потужний ноутбук для роботи", "/images/laptop.png");
    Page* productPage = new ProductPage(htmlRenderer, laptop);
    clientCode(productPage);

    productPage->changeRenderer(xmlRenderer);
    clientCode(productPage);

    // Очищення пам'яті
    delete simplePage;
    delete productPage;
    delete laptop;
    delete htmlRenderer;
    delete jsonRenderer;
    delete xmlRenderer;

    return 0;
}
