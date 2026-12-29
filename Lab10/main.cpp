#include <string>
#include <vector>

using namespace std;

class Component;

// 1. Загальний інтерфейс Посередника (Mediator)
class IMediator {
public:
    virtual ~IMediator() = default;
    virtual void notify(Component* sender, const string& event) = 0;
};

// 2. Базовий клас UI-компонента форми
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

// 3. Конкретні компоненти форми замовлення квітів

// Поле вибору дати доставки
class DatePicker : public Component {
private:
    string selectedDate;

public:
    DatePicker(IMediator* mediator = nullptr);
    void selectDate(const string& date);
    string getSelectedDate() const;
};

// Випадаючий список доступних проміжків часу
class TimeSlotDropdown : public Component {
private:
    vector<string> availableSlots;
    string selectedSlot;

public:
    TimeSlotDropdown(IMediator* mediator = nullptr);
    void updateAvailableSlots(const vector<string>& slots);
    void selectSlot(const string& slot);
};

// Чекбокс (для опцій "Отримувач інша особа" та "Самовивіз з магазину")
class Checkbox : public Component {
private:
    bool checked;

public:
    Checkbox(IMediator* mediator = nullptr);
    void setChecked(bool isChecked);
    bool isChecked() const;
};

// Текстове поле (Ім'я отримувача, Телефон, Адреса доставки)
class TextField : public Component {
private:
    string value;
    bool required;

public:
    TextField(IMediator* mediator = nullptr);
    void setValue(const string& text);
    void setRequired(bool isRequired);
};

// 4. Конкретний Посередник: Сторінка оформлення замовлення доставки квітів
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

    // Централізована обробка взаємодії між усіма елементами форми
    void notify(Component* sender, const string& event) override;
};

// 5. Клієнтський код (ініціалізація сторінки замовлення)
int main() {
    FlowerOrderDialog* orderPage = new FlowerOrderDialog();
    delete orderPage;

    return 0;
}
