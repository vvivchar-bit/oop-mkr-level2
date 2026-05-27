#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
using namespace std;

class BookingPriceSystem;

// Інтерфейс спостерігача
class IObserver {
public:
    virtual void updatePush(double newPrice) = 0;
    virtual void updatePull(BookingPriceSystem* subject) = 0;
    virtual ~IObserver() {}
};

// Суб'єкт, за яким спостерігають
class BookingPriceSystem {
private:
    vector<IObserver*> observers;
    int roomNumber;
    string roomType;
    double currentPrice;

public:
    BookingPriceSystem(int room, const string& type, double price) {
        roomNumber = room;
        roomType = type;
        currentPrice = price;
    }

    void addObserver(IObserver* observer) {
        observers.push_back(observer);
    }

    int getRoomNumber() const {
        return roomNumber;
    }

    string getRoomType() const {
        return roomType;
    }

    double getCurrentPrice() const {
        return currentPrice;
    }

    void changePricePush(double newPrice) {
        currentPrice = newPrice;

        cout << u8"Push-модель: суб'єкт передає нову ціну напряму через updatePush(newPrice)." << endl;

        for (IObserver* observer : observers) {
            observer->updatePush(newPrice);
        }
    }

    void changePricePull(double newPrice) {
        currentPrice = newPrice;

        cout << u8"Pull-модель: суб'єкт передає посилання на себе через updatePull(this)." << endl;

        for (IObserver* observer : observers) {
            observer->updatePull(this);
        }
    }
};

// Конкретний спостерігач 1
class ReceptionObserver : public IObserver {
public:
    void updatePush(double newPrice) override {
        cout << u8"Рецепція отримала нову ціну напряму: "
             << newPrice << u8" грн" << endl;
    }

    void updatePull(BookingPriceSystem* subject) override {
        cout << u8"Рецепція сама отримала дані із суб'єкта:" << endl;
        cout << u8"Номер: " << subject->getRoomNumber() << endl;
        cout << u8"Тип номера: " << subject->getRoomType() << endl;
        cout << u8"Поточна ціна: " << subject->getCurrentPrice() << u8" грн" << endl;
    }
};

// Конкретний спостерігач 2
class ClientObserver : public IObserver {
public:
    void updatePush(double newPrice) override {
        cout << u8"Клієнт отримав повідомлення: нова ціна номера "
             << newPrice << u8" грн" << endl;
    }

    void updatePull(BookingPriceSystem* subject) override {
        cout << u8"Клієнт сам отримав потрібну інформацію:" << endl;
        cout << u8"Тип номера: " << subject->getRoomType() << endl;
        cout << u8"Нова ціна: " << subject->getCurrentPrice() << u8" грн" << endl;
    }
};

// Конкретний спостерігач 3
class AnalyticsObserver : public IObserver {
public:
    void updatePush(double newPrice) override {
        cout << u8"Аналітика отримала тільки нову ціну: "
             << newPrice << u8" грн" << endl;
    }

    void updatePull(BookingPriceSystem* subject) override {
        cout << u8"Аналітика отримала повніші дані через геттери:" << endl;
        cout << u8"Номер: " << subject->getRoomNumber()
             << u8", тип: " << subject->getRoomType()
             << u8", ціна: " << subject->getCurrentPrice() << u8" грн" << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << u8"Рівень 2. Завдання 2: Observer і параметри Update" << endl;
    cout << u8"--------------------------------------------------" << endl;

    BookingPriceSystem bookingSystem(305, "Deluxe", 2200.0);

    ReceptionObserver reception;
    ClientObserver client;
    AnalyticsObserver analytics;

    bookingSystem.addObserver(&reception);
    bookingSystem.addObserver(&client);
    bookingSystem.addObserver(&analytics);

    cout << u8"1. Приклад Push-моделі" << endl;
    bookingSystem.changePricePush(2500.0);

    cout << endl;

    cout << u8"2. Приклад Pull-моделі" << endl;
    bookingSystem.changePricePull(2700.0);

    cout << u8"--------------------------------------------------" << endl;
    cout << u8"Висновок:" << endl;
    cout << u8"У Push-моделі дані передаються напряму через параметри Update." << endl;
    cout << u8"У Pull-моделі передається посилання на суб'єкт, а спостерігач сам отримує потрібні дані." << endl;

    return 0;
}