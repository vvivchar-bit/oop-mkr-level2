#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <windows.h>
using namespace std;

// =====================================================
// PART 1. Classic OOP approach
// =====================================================

class ShapeOOP {
public:
    virtual string getName() const = 0;
    virtual double area() const = 0;

    // New operation.
    // In classic OOP, adding a new operation requires changing
    // the base class and all derived classes.
    virtual double perimeter() const = 0;

    virtual ~ShapeOOP() {}
};

class CircleOOP : public ShapeOOP {
private:
    double radius;

public:
    CircleOOP(double r) : radius(r) {}

    string getName() const override {
        return "Коло";
    }

    double area() const override {
        return 3.14 * radius * radius;
    }

    double perimeter() const override {
        return 2 * 3.14 * radius;
    }
};

class RectangleOOP : public ShapeOOP {
private:
    double width;
    double height;

public:
    RectangleOOP(double w, double h) : width(w), height(h) {}

    string getName() const override {
        return "Прямокутник";
    }

    double area() const override {
        return width * height;
    }

    double perimeter() const override {
        return 2 * (width + height);
    }
};

// New type in classic OOP.
// It is easy to add because client code works through ShapeOOP.
class TriangleOOP : public ShapeOOP {
private:
    double base;
    double sideB;
    double sideC;
    double height;

public:
    TriangleOOP(double b, double sB, double sC, double h)
        : base(b), sideB(sB), sideC(sC), height(h) {}

    string getName() const override {
        return "Трикутник";
    }

    double area() const override {
        return base * height / 2;
    }

    double perimeter() const override {
        return base + sideB + sideC;
    }
};

void showOOPAreas(const vector<unique_ptr<ShapeOOP>>& shapes) {
    cout << "Площі фігур у звичайному ООП:" << endl;

    for (const auto& shape : shapes) {
        cout << "- " << shape->getName() << ": " << shape->area() << endl;
    }
}

void showOOPPerimeters(const vector<unique_ptr<ShapeOOP>>& shapes) {
    cout << "Периметри фігур у звичайному ООП:" << endl;

    for (const auto& shape : shapes) {
        cout << "- " << shape->getName() << ": " << shape->perimeter() << endl;
    }
}

// =====================================================
// PART 2. Visitor approach
// =====================================================

class CircleElement;
class RectangleElement;
class TriangleElement;

class ShapeVisitor {
public:
    virtual void visit(const CircleElement& circle) = 0;
    virtual void visit(const RectangleElement& rectangle) = 0;

    // When a new type TriangleElement appears,
    // this method must be added to the visitor interface.
    virtual void visit(const TriangleElement& triangle) = 0;

    virtual ~ShapeVisitor() {}
};

class ShapeElement {
public:
    virtual void accept(ShapeVisitor& visitor) const = 0;
    virtual ~ShapeElement() {}
};

class CircleElement : public ShapeElement {
private:
    double radius;

public:
    CircleElement(double r) : radius(r) {}

    double getRadius() const {
        return radius;
    }

    string getName() const {
        return "Коло";
    }

    void accept(ShapeVisitor& visitor) const override {
        visitor.visit(*this);
    }
};

class RectangleElement : public ShapeElement {
private:
    double width;
    double height;

public:
    RectangleElement(double w, double h) : width(w), height(h) {}

    double getWidth() const {
        return width;
    }

    double getHeight() const {
        return height;
    }

    string getName() const {
        return "Прямокутник";
    }

    void accept(ShapeVisitor& visitor) const override {
        visitor.visit(*this);
    }
};

// New type in Visitor approach.
// Adding this type requires changes in ShapeVisitor
// and in all concrete visitor classes.
class TriangleElement : public ShapeElement {
private:
    double base;
    double sideB;
    double sideC;
    double height;

public:
    TriangleElement(double b, double sB, double sC, double h)
        : base(b), sideB(sB), sideC(sC), height(h) {}

    double getBase() const {
        return base;
    }

    double getSideB() const {
        return sideB;
    }

    double getSideC() const {
        return sideC;
    }

    double getHeight() const {
        return height;
    }

    string getName() const {
        return "Трикутник";
    }

    void accept(ShapeVisitor& visitor) const override {
        visitor.visit(*this);
    }
};

// Operation 1
class AreaVisitor : public ShapeVisitor {
public:
    void visit(const CircleElement& circle) override {
        cout << "- " << circle.getName()
             << ": " << 3.14 * circle.getRadius() * circle.getRadius() << endl;
    }

    void visit(const RectangleElement& rectangle) override {
        cout << "- " << rectangle.getName()
             << ": " << rectangle.getWidth() * rectangle.getHeight() << endl;
    }

    void visit(const TriangleElement& triangle) override {
        cout << "- " << triangle.getName()
             << ": " << triangle.getBase() * triangle.getHeight() / 2 << endl;
    }
};

// Operation 2.
// In Visitor, adding a new operation is easy:
// create a new visitor without changing element classes.
class DescriptionVisitor : public ShapeVisitor {
public:
    void visit(const CircleElement& circle) override {
        cout << "- " << circle.getName()
             << ": фігура з радіусом " << circle.getRadius() << endl;
    }

    void visit(const RectangleElement& rectangle) override {
        cout << "- " << rectangle.getName()
             << ": фігура з шириною " << rectangle.getWidth()
             << " і висотою " << rectangle.getHeight() << endl;
    }

    void visit(const TriangleElement& triangle) override {
        cout << "- " << triangle.getName()
             << ": фігура з основою " << triangle.getBase()
             << " і висотою " << triangle.getHeight() << endl;
    }
};

void showVisitorOperation(const vector<unique_ptr<ShapeElement>>& shapes, ShapeVisitor& visitor) {
    for (const auto& shape : shapes) {
        shape->accept(visitor);
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Рівень 2. Завдання 3: Стабільність ООП-коду" << endl;
    cout << "================================================" << endl;

    cout << endl;
    cout << "1. Звичайне ООП" << endl;
    cout << "------------------------------------------------" << endl;

    vector<unique_ptr<ShapeOOP>> oopShapes;
    oopShapes.push_back(unique_ptr<ShapeOOP>(new CircleOOP(5)));
    oopShapes.push_back(unique_ptr<ShapeOOP>(new RectangleOOP(4, 6)));

    cout << "Початкова система має два типи: Circle і Rectangle." << endl;
    showOOPAreas(oopShapes);

    cout << endl;
    cout << "Додаємо новий тип Triangle." << endl;
    cout << "Клієнтський код showOOPAreas() не змінюється." << endl;
    oopShapes.push_back(unique_ptr<ShapeOOP>(new TriangleOOP(8, 5, 5, 3)));
    showOOPAreas(oopShapes);

    cout << endl;
    cout << "Додаємо нову операцію perimeter()." << endl;
    cout << "Для цього потрібно змінити базовий клас ShapeOOP" << endl;
    cout << "і реалізувати новий метод у всіх похідних класах." << endl;
    showOOPPerimeters(oopShapes);

    cout << endl;
    cout << "2. Патерн Visitor" << endl;
    cout << "------------------------------------------------" << endl;

    vector<unique_ptr<ShapeElement>> visitorShapes;
    visitorShapes.push_back(unique_ptr<ShapeElement>(new CircleElement(5)));
    visitorShapes.push_back(unique_ptr<ShapeElement>(new RectangleElement(4, 6)));
    visitorShapes.push_back(unique_ptr<ShapeElement>(new TriangleElement(8, 5, 5, 3)));

    cout << "У Visitor легко додати нову операцію." << endl;
    cout << "AreaVisitor обчислює площі:" << endl;
    AreaVisitor areaVisitor;
    showVisitorOperation(visitorShapes, areaVisitor);

    cout << endl;
    cout << "Додаємо нову операцію DescriptionVisitor." << endl;
    cout << "Класи фігур при цьому не змінюються:" << endl;
    DescriptionVisitor descriptionVisitor;
    showVisitorOperation(visitorShapes, descriptionVisitor);

    cout << endl;
    cout << "Але якщо у Visitor додати новий тип TriangleElement," << endl;
    cout << "потрібно змінити інтерфейс ShapeVisitor" << endl;
    cout << "і всі конкретні visitor-класи." << endl;

    cout << "================================================" << endl;
    cout << "Висновок:" << endl;
    cout << "Звичайне ООП стабільніше при додаванні нових типів," << endl;
    cout << "але менш стабільне при додаванні нових операцій." << endl;
    cout << "Visitor навпаки: зручно додавати нові операції," << endl;
    cout << "але поява нового типу вимагає змін у всіх відвідувачах." << endl;

    return 0;
}