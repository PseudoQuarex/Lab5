// ЛР5, программа 3: передача объектов в функции по значению, указателю и ссылке.
// Сборка: g++ -std=c++17 -Wall -o part3 part3_params.cpp
#include <iostream>
using namespace std;

class Base {
protected:
    int id;
    static int counter;  // номер объекта для отладочного вывода
public:
    Base() : id(++counter) {
        cout << "    Base()      #" << id << "\n";
    }
    Base(Base *obj) : id(++counter) {
        cout << "    Base(Base*) #" << id << " по указателю на #" << obj->id << "\n";
    }
    Base(Base &obj) : id(++counter) {
        cout << "    Base(Base&) #" << id << " копия #" << obj.id << "\n";
    }
    virtual ~Base() {
        cout << "    ~Base()     #" << id << "\n";
    }  // виртуальный: нужен для dynamic_cast
    virtual void hello() {
        cout << "    Base::hello #" << id << "\n";
    }
};
int Base::counter = 0;

class Desc : public Base {
public:
    Desc() : Base() {
        cout << "    Desc()      #" << id << "\n";
    }
    Desc(Desc *obj) : Base(obj) {
        cout << "    Desc(Desc*) #" << id << "\n";
    }
    Desc(Desc &obj) : Base(obj) {
        cout << "    Desc(Desc&) #" << id << "\n";
    }
    ~Desc() override {
        cout << "    ~Desc()     #" << id << "\n";
    }
    void hello() override {
        cout << "    Desc::hello #" << id << "\n";
    }
};

// Приведение к Desc внутри функций: nullptr, если объект не Desc
void func1(Base obj) {  // по значению: копия типа Base (срезка)
    cout << "  func1:\n";
    obj.hello();
    cout << "    dynamic_cast<Desc*>: " << (dynamic_cast<Desc *>(&obj) ? "успех" : "nullptr") << "\n";
}
void func2(Base *obj) {  // по указателю: копирования нет
    cout << "  func2:\n";
    obj->hello();
    cout << "    dynamic_cast<Desc*>: " << (dynamic_cast<Desc *>(obj) ? "успех" : "nullptr") << "\n";
}
void func3(Base &obj) {  // по ссылке: копирования нет
    cout << "  func3:\n";
    obj.hello();
    cout << "    dynamic_cast<Desc*>: " << (dynamic_cast<Desc *>(&obj) ? "успех" : "nullptr") << "\n";
}

int main() {
    cout << "### Создаём b (Base) и d (Desc)\n";
    Base b;
    Desc d;

    cout << "\n### По значению\n";
    func1(b);
    func1(d);
    cout << "\n### По указателю\n";
    func2(&b);
    func2(&d);
    cout << "\n### По ссылке\n";
    func3(b);
    func3(d);

    cout << "\n### Динамический Desc, переданный через указатель на Base\n";
    Base *p = new Desc();
    func1(*p);  // копируется только Base-часть
    func2(p);
    func3(*p);
    delete p;  // виртуальный деструктор: ~Desc, затем ~Base

    cout << "\n### Остальные конструкторы\n";
    Base fromPtr(&b);
    Desc descFromPtr(&d);
    Desc descCopy(d);

    cout << "\n### Конец main (удаление в обратном порядке)\n";
    return 0;
}
