// ЛР5, программа 2: classname(), isA(), опасное и безопасное приведение типов.
// Сборка: g++ -std=c++17 -Wall -o part2 part2_typecheck.cpp
#include <iostream>
#include <string>
#include <typeinfo>
using namespace std;

class Shape {
public:
    virtual ~Shape() {
        cout << "  ~Shape\n";
    }
    virtual string classname() {
        return "Shape";
    }  // имя реального класса
    virtual bool isA(string name) {
        return name == "Shape";
    }  // свой класс или любой предок
};

class Circle : public Shape {
protected:
    double radius = 5.0;

public:
    ~Circle() override {
        cout << "  ~Circle\n";
    }
    string classname() override {
        return "Circle";
    }
    bool isA(string name) override {
        return name == "Circle" || Shape::isA(name);
    }
    void printRadius() {
        cout << "radius = " << radius << "\n";
    }  // метод только у Circle
};

class ColoredCircle : public Circle {
public:
    ~ColoredCircle() override {
        cout << "  ~ColoredCircle\n";
    }
    string classname() override {
        return "ColoredCircle";
    }
    bool isA(string name) override {
        return name == "ColoredCircle" || Circle::isA(name);
    }
};

class Rect : public Shape {
protected:
    double width = 111.0, height = 222.0;

public:
    ~Rect() override {
        cout << "  ~Rect\n";
    }
    string classname() override {
        return "Rect";
    }
    bool isA(string name) override {
        return name == "Rect" || Shape::isA(name);
    }
};

int main() {
    Shape *items[3] = {new Circle(), new ColoredCircle(), new Rect()};

    cout << "=== 1. classname() и isA(\"Circle\") ===\n";
    for (Shape *s : items) {
        cout << s->classname() << ": classname()==\"Circle\" -> " << (s->classname() == "Circle")
             << ", isA(\"Circle\") -> " << s->isA("Circle") << "\n";
    }
    cout << "(ColoredCircle - тоже круг, но classname() этого не видит, isA() видит)\n";

    cout << "\n=== 2. ОПАСНОЕ приведение: static_cast без проверки (Rect -> Circle) ===\n";
    static_cast<Circle *>(items[2])->printRadius();  // UB: читает поле width как radius

    cout << "\n=== 3. Безопасно вручную: isA + static_cast ===\n";
    for (Shape *s : items) {
        cout << s->classname() << ": ";
        if (s->isA("Circle")) {
            static_cast<Circle *>(s)->printRadius();
        } else {
            cout << "не Circle, приведение отклонено\n";
        }
    }

    cout << "\n=== 4. Безопасно через dynamic_cast ===\n";
    for (Shape *s : items) {
        Circle *c = dynamic_cast<Circle *>(s);  // nullptr, если объект не Circle
        cout << s->classname() << ": ";
        if (c) {
            c->printRadius();
        } else {
            cout << "dynamic_cast вернул nullptr\n";
        }
    }
    try {
        dynamic_cast<Circle &>(*items[2]);  // для ссылок - исключение
    } catch (const bad_cast &e) {
        cout << "dynamic_cast для ссылки: поймано " << e.what() << "\n";
    }

    cout << "\n=== Удаление ===\n";
    for (Shape *s : items) {
        delete s;
    }
    return 0;
}
