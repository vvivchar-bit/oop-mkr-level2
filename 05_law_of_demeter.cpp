#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

class Address {
private:
    string city;

public:
    Address(const string& clientCity) {
        city = clientCity;
    }

    string getCity() const {
        return city;
    }
};

class Client {
private:
    string name;
    Address address;

public:
    Client(const string& clientName, const Address& clientAddress)
        : name(clientName), address(clientAddress) {}

    string getName() const {
        return name;
    }

    Address getAddress() const {
        return address;
    }

    // Правильне делегування:
    // клас Client сам знає, як отримати місто зі своєї адреси.
    string getCity() const {
        return address.getCity();
    }
};

class Booking {
private:
    int roomNumber;
    Client client;

public:
    Booking(int room, const Client& bookingClient)
        : roomNumber(room), client(bookingClient) {}

    Client getClient() const {
        return client;
    }

    int getRoomNumber() const {
        return roomNumber;
    }

    // Правильне делегування:
    // зовнішньому коду не потрібно знати внутрішній шлях Client -> Address -> City.
    string getClientCity() const {
        return client.getCity();
    }

    string getClientName() const {
        return client.getName();
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Рівень 2. Завдання 5: Закон Деметри" << endl;
    cout << "================================================" << endl;

    Address address("Вінниця");
    Client client("Вадим", address);
    Booking booking(305, client);

    cout << "1. Поганий приклад: ланцюжок викликів" << endl;
    cout << "Код виглядає так: booking.getClient().getAddress().getCity()" << endl;

    string badCity = booking.getClient().getAddress().getCity();

    cout << "Результат: місто клієнта = " << badCity << endl;
    cout << "Проблема: клас, який викликає цей код, знає забагато про внутрішню структуру Booking, Client і Address." << endl;

    cout << endl;

    cout << "2. Правильний приклад: делегування" << endl;
    cout << "Код виглядає так: booking.getClientCity()" << endl;

    string goodCity = booking.getClientCity();

    cout << "Результат: місто клієнта = " << goodCity << endl;
    cout << "Перевага: зовнішній код звертається тільки до Booking і не лізе всередину вкладених об'єктів." << endl;

    cout << endl;

    cout << "3. Демонстрація правила \"не більше однієї крапки\"" << endl;
    cout << "Погано:  booking.getClient().getAddress().getCity()" << endl;
    cout << "Добре:   booking.getClientCity()" << endl;

    cout << "================================================" << endl;
    cout << "Висновок:" << endl;
    cout << "Закон Деметри означає, що об'єкт повинен взаємодіяти тільки" << endl;
    cout << "зі своїми безпосередніми сусідами. Ланцюжки викликів створюють" << endl;
    cout << "сильну залежність від внутрішньої структури інших класів." << endl;
    cout << "Правильніше приховати внутрішні переходи через метод-делегат." << endl;

    return 0;
}