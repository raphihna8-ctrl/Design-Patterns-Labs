# Лабораторна робота № 7
**Тема:** Патерн проектування Стратегія (Strategy).  
**Мета:** Здобути навички з реалізації патерна проектування Стратегія.

---

## Хід роботи

Для вирішення поставленого завдання було спроектовано систему розрахунку вартості доставки для додатку замовлення їжі мовою **C++** із використанням поведінкового патерна проектування **Стратегія (Strategy)**.

### Опис архітектури класів:
1. **Інтерфейс `IDeliveryStrategy` (Стратегія):** визначає загальний метод `calculateCost(orderAmount, distance)`, який приймає суму замовлення та відстань доставки, а повертає розраховану вартість.
2. **Конкретні стратегії доставки:**
   * `PickupStrategy` — реалізує розрахунок для самовивозу.
   * `ExternalDeliveryStrategy` — реалізує розрахунок вартості при залученні зовнішньої кур'єрської служби.
   * `OwnDeliveryStrategy` — реалізує розрахунок вартості для власної служби доставки закладу.
3. **Клас `FoodDeliveryApp` (Контекст):** представляє додаток доставки їжі. Він зберігає посилання на поточну обрану стратегію (`strategy`), дозволяє змінювати спосіб доставки під час оформлення замовлення через метод `setDeliveryStrategy()` та делегує розрахунок вартості методу `getDeliveryCost()`.
4. **Клієнтський код (`main`):** демонструє створення додатку та послідовний вибір усіх трьох способів доставки з розрахунком вартості для кожного з них.

---

## Структура класів та приклад використання (C++)

*(Згідно з умовою завдання, деталі реалізації всередині методів не описуються — вказано лише сигнатури методів, параметри, типи повернення та приклад клієнтського коду).*

```cpp
using namespace std;

// Загальний інтерфейс Стратегії
class IDeliveryStrategy {
public:
    virtual ~IDeliveryStrategy() = default;
    virtual double calculateCost(double orderAmount, double distance) const = 0;
};

// Стратегія 1: Самовивіз
class PickupStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// Стратегія 2: Доставка зовнішньою службою доставки
class ExternalDeliveryStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// Стратегія 3: Доставка власною службою доставки
class OwnDeliveryStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// Контекст (Додаток доставки їжі)
class FoodDeliveryApp {
private:
    IDeliveryStrategy* strategy;

public:
    FoodDeliveryApp(IDeliveryStrategy* strategy = nullptr);
    void setDeliveryStrategy(IDeliveryStrategy* newStrategy);
    double getDeliveryCost(double orderAmount, double distance) const;
};

// Клієнтський код
int main() {
    double orderAmount = 550.0;
    double distance = 4.5;

    // Самовивіз
    IDeliveryStrategy* pickup = new PickupStrategy();
    FoodDeliveryApp* app = new FoodDeliveryApp(pickup);
    double pickupCost = app->getDeliveryCost(orderAmount, distance);

    // Доставка зовнішньою службою
    IDeliveryStrategy* externalDelivery = new ExternalDeliveryStrategy();
    app->setDeliveryStrategy(externalDelivery);
    double externalCost = app->getDeliveryCost(orderAmount, distance);

    // Доставка власною службою
    IDeliveryStrategy* ownDelivery = new OwnDeliveryStrategy();
    app->setDeliveryStrategy(ownDelivery);
    double ownCost = app->getDeliveryCost(orderAmount, distance);

    delete app;
    delete pickup;
    delete externalDelivery;
    delete ownDelivery;

    return 0;
}
```

---

## Висновок
Під час виконання лабораторної роботи я ознайомився з поведінковим патерном проектування «Стратегія» (Strategy). Було спроектовано структуру класів на мові C++ для додатку доставки їжі, яка виносить кожен алгоритм розрахунку вартості в окремий клас-стратегію та дозволяє вільно перемикати способи доставки під час роботи програми без зміни коду основного додатку.
