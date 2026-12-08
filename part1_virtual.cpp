// ЛР5, программа 1: перекрываемые и виртуальные методы, виртуальный деструктор.
#include <iostream>
using namespace std;

class Shape {
public:
    // virtual Shape() {}  // ОШИБКА компиляции: конструктор не может быть виртуальным
    Shape() {
        cout << "  Shape()\n";
    }
    virtual ~Shape() {
        cout << "  ~Shape()\n";
    }
    void plain() {  // невиртуальный метод
        cout << "  Shape::plain\n";
    }
    virtual void virt() {  // виртуальный метод
        cout << "  Shape::virt\n";
    }
    // method1: внутри вызывает method2 (и невиртуальный, и виртуальный)
    void call() {
        cout << "  Shape::call вызывает plain() и virt()\n";
        plain();
        virt();
    }
};

class Circle : public Shape {
public:
    Circle() {
        cout << "  Circle()\n";
    }
    ~Circle() override {
        cout << "  ~Circle()\n";
    }
    void plain() {  // скрывает Shape::plain
        cout << "  Circle::plain\n";
    }
    void virt() override {
        cout << "  Circle::virt\n";
    }
};

class Square : public Shape {  // ничего не перекрывает
};

// Деструкторы: потомок владеет динамическим массивом
struct NoVirt {
    ~NoVirt() {
        cout << "  ~NoVirt() (невиртуальный)\n";
    }
};
struct NoVirtDesc : NoVirt {
    int *data = new int[100];
    ~NoVirtDesc() {
        delete[] data;
        cout << "  ~NoVirtDesc(), массив освобождён\n";
    }
};
struct Virt {
    virtual ~Virt() {
        cout << "  ~Virt() (виртуальный)\n";
    }
};
struct VirtDesc : Virt {
    int *data = new int[100];
    ~VirtDesc() override {
        delete[] data;
        cout << "  ~VirtDesc(), массив освобождён\n";
    }
};

int main() {
    cout << "=== A/B. Перекрытый метод: невиртуальный и виртуальный ===\n";
    Circle c;
    Square s;
    Shape *pc = &c;  // указатель на предка, объект Circle
    Shape *ps = &s;  // указатель на предка, объект Square
    cout << "через Circle*:\n";
    c.plain();
    c.virt();
    cout << "через Shape* (объект Circle):\n";
    pc->plain();  // тип указателя -> Shape::plain
    pc->virt();   // тип объекта   -> Circle::virt
    cout << "через Shape* (объект Square, virt не перекрыт):\n";
    ps->virt();  // наследуемый Shape::virt

    cout << "\n=== C. method1 вызывает method2 (у Circle они перекрыты) ===\n";
    c.call();  // plain() -> Shape::plain, virt() -> Circle::virt

    cout << "\n=== D1. delete через указатель на предка, деструктор НЕвиртуальный ===\n";
    NoVirt *p1 = new NoVirtDesc();
    delete p1;  // ~NoVirtDesc не вызван -> утечка (формально UB)
    cout << "=== D2. то же, деструктор виртуальный ===\n";
    Virt *p2 = new VirtDesc();
    delete p2;  // ~VirtDesc, затем ~Virt

    cout << "\n=== Конец main ===\n";
    return 0;
}