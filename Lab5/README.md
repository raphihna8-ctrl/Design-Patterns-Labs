# Лабораторна робота № 5
**Тема:** Патерн проектування Міст (Bridge).  
**Мета:** Здобути навички з реалізації патерна проектування Міст.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему відображення веб-сторінок у різних форматах мовою **C++** із використанням структурного патерна проектування **Міст (Bridge)**.

### Опис архітектури класів:
1. **Інтерфейс `Renderer` (Реалізація):** визначає загальні методи для формування окремих елементів сторінки (`renderTitle`, `renderTextBlock`, `renderImage`, `renderLink`, `renderHeader`, `renderFooter`).
2. **Класи `HTMLRenderer`, `JsonRenderer` та `XmlRenderer` (Конкретні реалізації):** відповідають за генерацію розмітки у форматах HTML, JSON та XML відповідно.
3. **Клас `Page` (Базова Абстракція):** зберігає вказівник на об'єкт `Renderer` (це і є «міст» між ієрархіями) та оголошує метод `view()` для відображення сторінки. Метод `changeRenderer()` дозволяє змінювати формат подання під час виконання програми.
4. **Класи `SimplePage` та `ProductPage` (Розширені абстракції):**
   * `SimplePage` містить заголовок (`title`) та текст (`content`) сторінки.
   * `ProductPage` працює з об'єктом класу `Product` (який зберігає `id`, `title`, `description` та `image` товару).
5. **Клієнтський код (`clientCode` та `main`):** демонструє рендеринг простої сторінки та сторінки товару у кількох форматах (HTML, JSON, XML).

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду).*

```cpp
#include <string>

using namespace std;

// Інтерфейс Реалізації (Подання)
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

// Конкретні подання: HTML, JSON, XML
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

// Клас Товару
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

// Базовий клас Абстракції (Сторінка)
class Page {
protected:
    Renderer* renderer;

public:
    Page(Renderer* renderer);
    virtual ~Page() = default;

    void changeRenderer(Renderer* newRenderer);
    virtual string view() const = 0;
};

// Проста сторінка
class SimplePage : public Page {
private:
    string title;
    string content;

public:
    SimplePage(Renderer* renderer, const string& title, const string& content);
    string view() const override;
};

// Сторінка товару
class ProductPage : public Page {
private:
    Product* product;

public:
    ProductPage(Renderer* renderer, Product* product);
    string view() const override;
};

// Клієнтський код
void clientCode(const Page* page) {
    string renderedOutput = page->view();
}

int main() {
    Renderer* htmlRenderer = new HTMLRenderer();
    Renderer* jsonRenderer = new JsonRenderer();
    Renderer* xmlRenderer = new XmlRenderer();

    // Рендеринг простої сторінки у HTML та JSON
    Page* simplePage = new SimplePage(htmlRenderer, "Головна", "Ласкаво просимо на наш сайт!");
    clientCode(simplePage);

    simplePage->changeRenderer(jsonRenderer);
    clientCode(simplePage);

    // Рендеринг сторінки товару у HTML та XML
    Product* laptop = new Product(101, "Ноутбук Pro", "Потужний ноутбук для роботи", "/images/laptop.png");
    Page* productPage = new ProductPage(htmlRenderer, laptop);
    clientCode(productPage);

    productPage->changeRenderer(xmlRenderer);
    clientCode(productPage);

    delete simplePage;
    delete productPage;
    delete laptop;
    delete htmlRenderer;
    delete jsonRenderer;
    delete xmlRenderer;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився зі структурним патерном проектування «Міст» (Bridge). Було розділено ієрархії типів сторінок (`Page`) та способів їх подання (`Renderer`) мовою C++, що дозволило незалежно розширювати обидві гілки класів та динамічно змінювати формат відображення сторінок без дублювання коду.
