#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
using namespace std;

void printSeparator() {
    cout << "---------------------------------------------------------------------------------------------------------------" << endl;
}

void printRow(
    const string& category,
    const string& pattern,
    const string& purpose,
    const string& hotelExample
) {
    cout << left
         << setw(18) << category
         << setw(22) << pattern
         << setw(38) << purpose
         << setw(35) << hotelExample
         << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Рівень 2. Завдання 6: Порівняльна характеристика патернів проектування" << endl;
    cout << "===============================================================================================================" << endl;

    printRow("Категорія", "Патерн", "Призначення", "Приклад у системі готелю");
    printSeparator();

    printRow(
        "Породжувальний",
        "Factory Method",
        "Створює об'єкти через фабричний метод",
        "Створення Admin, Client, Manager"
    );

    printRow(
        "Породжувальний",
        "Singleton",
        "Гарантує один екземпляр класу",
        "Єдиний об'єкт HotelSettings"
    );

    printRow(
        "Породжувальний",
        "Builder",
        "Покроково створює складний об'єкт",
        "Формування бронювання з послугами"
    );

    printRow(
        "Породжувальний",
        "Dependency Injection",
        "Передає залежності ззовні",
        "BookingService отримує NotificationService"
    );

    printSeparator();

    printRow(
        "Структурний",
        "Decorator",
        "Додає обов'язки без зміни класу",
        "Номер + сніданок + SPA"
    );

    printRow(
        "Структурний",
        "Adapter",
        "Узгоджує несумісні інтерфейси",
        "Підключення старої платіжної системи"
    );

    printRow(
        "Структурний",
        "Facade",
        "Спрощує доступ до складної підсистеми",
        "Один метод для бронювання номера"
    );

    printRow(
        "Структурний",
        "Composite",
        "Працює з групами як з одним об'єктом",
        "Готель складається з корпусів і номерів"
    );

    printSeparator();

    printRow(
        "Поведінковий",
        "Observer",
        "Повідомляє підписників про зміни",
        "Зміна ціни номера повідомляє клієнта"
    );

    printRow(
        "Поведінковий",
        "Visitor",
        "Додає операції до стабільних класів",
        "Обчислення площі, опису, звіту"
    );

    printRow(
        "Поведінковий",
        "Strategy",
        "Дозволяє змінювати алгоритм",
        "Різні способи розрахунку знижки"
    );

    printRow(
        "Поведінковий",
        "Command",
        "Інкапсулює дію як об'єкт",
        "Команда створення або скасування броні"
    );

    printSeparator();

    cout << endl;
    cout << "Короткі приклади використання:" << endl;
    cout << "Factory Method: UserFactory::createUser(\"admin\")" << endl;
    cout << "Singleton: HotelSettings::getInstance()" << endl;
    cout << "Decorator: new SpaDecorator(new BreakfastDecorator(new StandardRoom()))" << endl;
    cout << "Observer: observer->updatePush(newPrice)" << endl;
    cout << "Visitor: shape->accept(areaVisitor)" << endl;
    cout << "Strategy: booking.setDiscountStrategy(new SeasonalDiscount())" << endl;
    cout << "Adapter: paymentAdapter.pay(amount)" << endl;
    cout << "Command: command->execute()" << endl;

    cout << endl;
    cout << "Висновок:" << endl;
    cout << "Породжувальні патерни контролюють створення об'єктів." << endl;
    cout << "Структурні патерни організовують зв'язки між класами та об'єктами." << endl;
    cout << "Поведінкові патерни описують взаємодію та розподіл відповідальності між об'єктами." << endl;

    return 0;
}