# Лабораторна робота № 10
**Тема:** Патерн проектування Посередник (Mediator).  
**Мета:** Здобути навички з реалізації патерна проектування Посередник.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему взаємодії елементів сторінки оформлення замовлення у службі доставки квітів мовою **C++** із використанням поведінкового патерна проектування **Посередник (Mediator)**.

### Опис архітектури класів:
1. **Інтерфейс `IMediator` (Посередник):** визначає метод `notify(sender, event)`, через який елементи форми повідомляють про зміни свого стану без прямих посилань один на одного.
2. **Базовий клас `Component` та конкретні елементи (`DatePicker`, `TimeSlotDropdown`, `Checkbox`, `TextField`):** описують елементи інтерфейсу замовлення. Кожен компонент знає лише про посередника та вміє змінювати свою активність (`setEnabled`) або видимість (`setVisible`) за його командою.
3. **Клас `FlowerOrderDialog` (Конкретний посередник):** об'єднує всі елементи сторінки замовлення квітів та керує їхньою логікою в методі `notify()`:
   * при виборі дати (`deliveryDate`) оновлює список доступних проміжків часу (`deliveryTimeSlot`);
   * при активації чекбокса «Отримувач інша особа» (`otherRecipientCheckbox == true`) відображає поля `recipientName` і `recipientPhone` та робить їх обов'язковими (`setRequired(true)`);
   * при виборі самовивозу з магазину (`selfPickupCheckbox == true`) переводить усі поля, пов'язані з доставкою (дату, час, адресу та блок іншого отримувача), у неактивний стан (`setEnabled(false)`).

---

## Структура класів (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри та типи повернення).*

```cpp
#include <string>
#include <vector>

using namespace std;

class Component;

// Загальний інтерфейс Посередника
class IMediator {
public:
    virtual ~IMediator() = default;
    virtual void notify(Component* sender, const string& event) = 0;
};

// Базовий клас елемента форми
class Component {
protected:
    IMediator* mediator;
    bool enabled;
    bool visible;

public:
    Component(IMediator* mediator = nullptr);
    virtual ~Component() = default;

    void setMediator(IMediator* mediator);
    void setEnabled(bool isEnabled);
    void setVisible(bool isVisible);
};

// Поле вибору дати доставки
class DatePicker : public Component {
private:
    string selectedDate;

public:
    DatePicker(IMediator* mediator = nullptr);
    void selectDate(const string& date);
    string getSelectedDate() const;
};

// Список доступних проміжків часу
class TimeSlotDropdown : public Component {
private:
    vector<string> availableSlots;
    string selectedSlot;

public:
    TimeSlotDropdown(IMediator* mediator = nullptr);
    void updateAvailableSlots(const vector<string>& slots);
    void selectSlot(const string& slot);
};

// Чекбокс
class Checkbox : public Component {
private:
    bool checked;

public:
    Checkbox(IMediator* mediator = nullptr);
    void setChecked(bool isChecked);
    bool isChecked() const;
};

// Текстове поле
class TextField : public Component {
private:
    string value;
    bool required;

public:
    TextField(IMediator* mediator = nullptr);
    void setValue(const string& text);
    void setRequired(bool isRequired);
};

// Конкретний Посередник: Сторінка оформлення замовлення квітів
class FlowerOrderDialog : public IMediator {
private:
    DatePicker* deliveryDate;
    TimeSlotDropdown* deliveryTimeSlot;
    TextField* deliveryAddress;

    Checkbox* otherRecipientCheckbox;
    TextField* recipientName;
    TextField* recipientPhone;

    Checkbox* selfPickupCheckbox;

public:
    FlowerOrderDialog();
    void notify(Component* sender, const string& event) override;
};

int main() {
    FlowerOrderDialog* orderPage = new FlowerOrderDialog();
    delete orderPage;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з поведінковим патерном проектування «Посередник» (Mediator). Було спроектовано архітектуру сторінки оформлення замовлення доставки квітів мовою C++, де вся логіка залежностей між датою, часом, даними іншого отримувача та опцією самовивозу зосереджена в класі-посереднику `FlowerOrderDialog`, що зменшує зв'язаність компонентів форми.
