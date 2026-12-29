using namespace std;

// 1. Загальний інтерфейс Стратегії розрахунку вартості доставки
class IDeliveryStrategy {
public:
    virtual ~IDeliveryStrategy() = default;
    virtual double calculateCost(double orderAmount, double distance) const = 0;
};

// 2. Конкретна стратегія 1: Самовивіз
class PickupStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// 3. Конкретна стратегія 2: Доставка зовнішньою службою доставки
class ExternalDeliveryStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// 4. Конкретна стратегія 3: Доставка власною службою доставки
class OwnDeliveryStrategy : public IDeliveryStrategy {
public:
    double calculateCost(double orderAmount, double distance) const override;
};

// 5. Контекст (Умовний додаток доставки їжі)
class FoodDeliveryApp {
private:
    IDeliveryStrategy* strategy;

public:
    FoodDeliveryApp(IDeliveryStrategy* strategy = nullptr);

    // Метод для встановлення або зміни способу доставки "на льоту"
    void setDeliveryStrategy(IDeliveryStrategy* newStrategy);

    // Метод розрахунку вартості доставки, що делегує роботу обраній стратегії
    double getDeliveryCost(double orderAmount, double distance) const;
};

// 6. Клієнтський код (демонстрація вибору різних стратегій доставки)
int main() {
    double orderAmount = 550.0;
    double distance = 4.5;

    // 1. Користувач обирає самовивіз
    IDeliveryStrategy* pickup = new PickupStrategy();
    FoodDeliveryApp* app = new FoodDeliveryApp(pickup);
    double pickupCost = app->getDeliveryCost(orderAmount, distance);

    // 2. Користувач змінює спосіб на доставку зовнішньою службою
    IDeliveryStrategy* externalDelivery = new ExternalDeliveryStrategy();
    app->setDeliveryStrategy(externalDelivery);
    double externalCost = app->getDeliveryCost(orderAmount, distance);

    // 3. Користувач обирає доставку власною службою закладу
    IDeliveryStrategy* ownDelivery = new OwnDeliveryStrategy();
    app->setDeliveryStrategy(ownDelivery);
    double ownCost = app->getDeliveryCost(orderAmount, distance);

    // Очищення пам'яті
    delete app;
    delete pickup;
    delete externalDelivery;
    delete ownDelivery;

    return 0;
}
