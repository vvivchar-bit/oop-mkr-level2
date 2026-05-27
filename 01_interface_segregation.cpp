#include <iostream>
#include <string>
#include <stdexcept>
#include <windows.h>
using namespace std;

// =====================================================
// Невдалий приклад: "товстий" інтерфейс
// =====================================================

class IHotelWorkerBad {
public:
    virtual void cleanRoom() = 0;
    virtual void acceptPayment() = 0;
    virtual void orderFood() = 0;
    virtual void generateFinancialReport() = 0;
    virtual ~IHotelWorkerBad() {}
};

// Клас покоївки змушений реалізовувати методи,
// які не належать до її обов'язків.
class CleanerBad : public IHotelWorkerBad {
public:
    void cleanRoom() override {
        cout << u8"CleanerBad: прибирає номер готелю." << endl;
    }

    void acceptPayment() override {
        throw runtime_error(u8"CleanerBad: покоївка не приймає оплату.");
    }

    void orderFood() override {
        throw runtime_error(u8"CleanerBad: покоївка не оформлює замовлення їжі.");
    }

    void generateFinancialReport() override {
        throw runtime_error(u8"CleanerBad: покоївка не створює фінансові звіти.");
    }
};

void tryCall(const string& actionName, void (*action)()) {
    try {
        action();
    }
    catch (const exception& error) {
        cout << u8"Помилка: " << error.what() << endl;
    }
}

// =====================================================
// Правильний приклад: розділення інтерфейсів
// =====================================================

class ICleanable {
public:
    virtual void cleanRoom() = 0;
    virtual ~ICleanable() {}
};

class IPaymentProcessor {
public:
    virtual void acceptPayment() = 0;
    virtual ~IPaymentProcessor() {}
};

class IFoodOrderService {
public:
    virtual void orderFood() = 0;
    virtual ~IFoodOrderService() {}
};

class IFinancialReporter {
public:
    virtual void generateFinancialReport() = 0;
    virtual ~IFinancialReporter() {}
};

class Cleaner : public ICleanable {
public:
    void cleanRoom() override {
        cout << u8"Cleaner: прибирає номер готелю." << endl;
    }
};

class Accountant : public IPaymentProcessor, public IFinancialReporter {
public:
    void acceptPayment() override {
        cout << u8"Accountant: приймає оплату від клієнта." << endl;
    }

    void generateFinancialReport() override {
        cout << u8"Accountant: створює фінансовий звіт." << endl;
    }
};

class RestaurantService : public IFoodOrderService {
public:
    void orderFood() override {
        cout << u8"RestaurantService: оформлює замовлення їжі." << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << u8"Рівень 2. Завдання 1: Interface Segregation Principle" << endl;
    cout << u8"------------------------------------------------------" << endl;

    cout << u8"1. Невдалий приклад: один великий інтерфейс IHotelWorkerBad" << endl;

    CleanerBad badCleaner;

    badCleaner.cleanRoom();

    try {
        badCleaner.acceptPayment();
    }
    catch (const exception& error) {
        cout << u8"Помилка: " << error.what() << endl;
    }

    try {
        badCleaner.orderFood();
    }
    catch (const exception& error) {
        cout << u8"Помилка: " << error.what() << endl;
    }

    try {
        badCleaner.generateFinancialReport();
    }
    catch (const exception& error) {
        cout << u8"Помилка: " << error.what() << endl;
    }

    cout << endl;

    cout << u8"2. Правильний приклад: декілька малих інтерфейсів" << endl;

    Cleaner cleaner;
    Accountant accountant;
    RestaurantService restaurantService;

    cleaner.cleanRoom();
    accountant.acceptPayment();
    accountant.generateFinancialReport();
    restaurantService.orderFood();

    cout << u8"------------------------------------------------------" << endl;
    cout << u8"Висновок: великий інтерфейс створює зайві залежності." << endl;
    cout << u8"Клас повинен реалізовувати тільки ті методи, які йому справді потрібні." << endl;

    return 0;
}
