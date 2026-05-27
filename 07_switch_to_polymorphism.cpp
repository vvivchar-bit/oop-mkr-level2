#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <windows.h>
using namespace std;

// =====================================================
// 1. Поганий приклад: switch за типом користувача
// =====================================================

enum UserType {
    ADMIN,
    CLIENT,
    MANAGER
};

void doActionWithSwitch(UserType type) {
    switch (type) {
    case ADMIN:
        cout << "ADMIN: керує номерами, користувачами та налаштуваннями." << endl;
        break;

    case CLIENT:
        cout << "CLIENT: переглядає доступні номери та створює бронювання." << endl;
        break;

    case MANAGER:
        cout << "MANAGER: переглядає звіти та контролює бронювання." << endl;
        break;

    default:
        cout << "Невідомий тип користувача." << endl;
        break;
    }
}

void showMenuWithSwitch(UserType type) {
    switch (type) {
    case ADMIN:
        cout << "Меню ADMIN: користувачі, номери, системні налаштування." << endl;
        break;

    case CLIENT:
        cout << "Меню CLIENT: пошук номера, бронювання, історія." << endl;
        break;

    case MANAGER:
        cout << "Меню MANAGER: звіти, бронювання, статистика." << endl;
        break;

    default:
        cout << "Меню недоступне." << endl;
        break;
    }
}

// =====================================================
// 2. Правильний приклад: поліморфізм
// =====================================================

class User {
public:
    virtual void doAction() const = 0;
    virtual void showMenu() const = 0;
    virtual string getRoleName() const = 0;
    virtual ~User() {}
};

class Admin : public User {
public:
    string getRoleName() const override {
        return "ADMIN";
    }

    void doAction() const override {
        cout << "ADMIN: керує номерами, користувачами та налаштуваннями." << endl;
    }

    void showMenu() const override {
        cout << "Меню ADMIN: користувачі, номери, системні налаштування." << endl;
    }
};

class Client : public User {
public:
    string getRoleName() const override {
        return "CLIENT";
    }

    void doAction() const override {
        cout << "CLIENT: переглядає доступні номери та створює бронювання." << endl;
    }

    void showMenu() const override {
        cout << "Меню CLIENT: пошук номера, бронювання, історія." << endl;
    }
};

class Manager : public User {
public:
    string getRoleName() const override {
        return "MANAGER";
    }

    void doAction() const override {
        cout << "MANAGER: переглядає звіти та контролює бронювання." << endl;
    }

    void showMenu() const override {
        cout << "Меню MANAGER: звіти, бронювання, статистика." << endl;
    }
};

// Новий тип легко додати як новий клас
class Receptionist : public User {
public:
    string getRoleName() const override {
        return "RECEPTIONIST";
    }

    void doAction() const override {
        cout << "RECEPTIONIST: реєструє гостей і підтверджує заселення." << endl;
    }

    void showMenu() const override {
        cout << "Меню RECEPTIONIST: заселення, виселення, перевірка броні." << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Рівень 2. Завдання 7: Заміна switch поліморфізмом" << endl;
    cout << "==================================================" << endl;

    cout << endl;
    cout << "1. Поганий приклад: логіка залежить від switch" << endl;
    cout << "--------------------------------------------------" << endl;

    UserType type = ADMIN;

    cout << "Виклик doActionWithSwitch(type):" << endl;
    doActionWithSwitch(type);

    cout << "Виклик showMenuWithSwitch(type):" << endl;
    showMenuWithSwitch(type);

    cout << endl;
    cout << "Проблема: якщо додати новий тип користувача," << endl;
    cout << "потрібно змінювати всі switch у різних частинах програми." << endl;

    cout << endl;
    cout << "2. Правильний приклад: поліморфізм" << endl;
    cout << "--------------------------------------------------" << endl;

    vector<unique_ptr<User>> users;
    users.push_back(unique_ptr<User>(new Admin()));
    users.push_back(unique_ptr<User>(new Client()));
    users.push_back(unique_ptr<User>(new Manager()));
    users.push_back(unique_ptr<User>(new Receptionist()));

    for (const auto& user : users) {
        cout << "Роль: " << user->getRoleName() << endl;
        user->doAction();
        user->showMenu();
        cout << endl;
    }

    cout << "==================================================" << endl;
    cout << "Висновок:" << endl;
    cout << "Заміна switch поліморфізмом виправдана тоді," << endl;
    cout << "коли перевірка типу об'єкта повторюється в багатьох місцях." << endl;
    cout << "У поліморфному варіанті кожен клас сам реалізує свою поведінку," << endl;
    cout << "а клієнтський код викликає спільні віртуальні методи." << endl;

    return 0;
}