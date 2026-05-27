#include <iostream>
#include <memory>
#include <string>
#include <windows.h>
using namespace std;

class Room {
public:
    virtual string getDescription() const = 0;
    virtual double getPrice() const = 0;
    virtual ~Room() {}
};

class StandardRoom : public Room {
public:
    string getDescription() const override {
        return "Стандартний номер";
    }

    double getPrice() const override {
        cout << "StandardRoom: базова ціна = 1200 грн" << endl;
        return 1200.0;
    }
};

class RoomDecorator : public Room {
protected:
    unique_ptr<Room> wrappedRoom;

public:
    RoomDecorator(unique_ptr<Room> room) {
        wrappedRoom = move(room);
    }
};

class BreakfastDecorator : public RoomDecorator {
public:
    BreakfastDecorator(unique_ptr<Room> room)
        : RoomDecorator(move(room)) {}

    string getDescription() const override {
        return wrappedRoom->getDescription() + " + сніданок";
    }

    double getPrice() const override {
        cout << "BreakfastDecorator: викликає getPrice() попереднього об'єкта" << endl;
        double basePrice = wrappedRoom->getPrice();
        cout << "BreakfastDecorator: додає 300 грн за сніданок" << endl;
        return basePrice + 300.0;
    }
};

class TransferDecorator : public RoomDecorator {
public:
    TransferDecorator(unique_ptr<Room> room)
        : RoomDecorator(move(room)) {}

    string getDescription() const override {
        return wrappedRoom->getDescription() + " + трансфер";
    }

    double getPrice() const override {
        cout << "TransferDecorator: викликає getPrice() попереднього об'єкта" << endl;
        double basePrice = wrappedRoom->getPrice();
        cout << "TransferDecorator: додає 500 грн за трансфер" << endl;
        return basePrice + 500.0;
    }
};

class SpaDecorator : public RoomDecorator {
public:
    SpaDecorator(unique_ptr<Room> room)
        : RoomDecorator(move(room)) {}

    string getDescription() const override {
        return wrappedRoom->getDescription() + " + SPA";
    }

    double getPrice() const override {
        cout << "SpaDecorator: викликає getPrice() попереднього об'єкта" << endl;
        double basePrice = wrappedRoom->getPrice();
        cout << "SpaDecorator: додає 700 грн за SPA" << endl;
        return basePrice + 700.0;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Рівень 2. Завдання 4: Рекурсивність декорування" << endl;
    cout << "================================================" << endl;

    cout << "Створюємо базовий номер і послідовно накладаємо декоратори." << endl;
    cout << endl;

    unique_ptr<Room> room(new StandardRoom());

    cout << "1. Базовий об'єкт:" << endl;
    cout << "Опис: " << room->getDescription() << endl;
    cout << "Ціна: " << room->getPrice() << " грн" << endl;

    cout << endl;

    cout << "2. Накладаємо BreakfastDecorator поверх StandardRoom." << endl;
    room = unique_ptr<Room>(new BreakfastDecorator(move(room)));
    cout << "Опис: " << room->getDescription() << endl;
    cout << "Ціна: " << room->getPrice() << " грн" << endl;

    cout << endl;

    cout << "3. Накладаємо TransferDecorator поверх BreakfastDecorator." << endl;
    room = unique_ptr<Room>(new TransferDecorator(move(room)));
    cout << "Опис: " << room->getDescription() << endl;
    cout << "Ціна: " << room->getPrice() << " грн" << endl;

    cout << endl;

    cout << "4. Накладаємо SpaDecorator поверх TransferDecorator." << endl;
    room = unique_ptr<Room>(new SpaDecorator(move(room)));
    cout << "Опис: " << room->getDescription() << endl;

    cout << endl;
    cout << "Рекурсивний ланцюжок обчислення ціни:" << endl;
    double finalPrice = room->getPrice();

    cout << endl;
    cout << "Фінальна ціна: " << finalPrice << " грн" << endl;

    cout << "================================================" << endl;
    cout << "Висновок:" << endl;
    cout << "Декоратор є нащадком базового інтерфейсу Room і водночас містить" << endl;
    cout << "всередині інший об'єкт Room. Тому один декоратор може огортати" << endl;
    cout << "інший декоратор. Виклик getPrice() верхнього декоратора рекурсивно" << endl;
    cout << "проходить через увесь ланцюжок і збирає фінальну вартість." << endl;

    return 0;
}