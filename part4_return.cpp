// ЛР5, программа 4: возврат объектов из функций. func1-3: локальный объект, func4-6: new.
// Сборка: g++ -std=c++17 -Wall -o part4 part4_return.cpp
// Копирования без оптимизации видно с флагом -fno-elide-constructors
#include <iostream>
using namespace std;

class Base {
    int id;
    static int counter;

public:
    Base() : id(++counter) {
        cout << "    Base()      создан #" << id << "\n";
    }
    Base(Base *obj) : id(++counter) {
        cout << "    Base(Base*) создан #" << id << " из #" << obj->id << "\n";
    }
    Base(Base &obj) : id(++counter) {
        cout << "    Base(Base&) создан #" << id << " копия #" << obj.id << "\n";
    }
    ~Base() {
        cout << "    ~Base()     удалён #" << id << "\n";
    }
    int getId() const {
        return id;
    }
};
int Base::counter = 0;

Base func1() {  // локальный объект по значению: корректно
    Base obj;
    return obj;
}
Base *func2() {  // ОШИБКА: адрес локального объекта, он умрёт при выходе
    Base obj;
    return &obj;
}
Base &func3() {  // ОШИБКА: ссылка на локальный объект
    Base obj;
    return obj;
}
Base func4() {  // ОШИБКА: new + возврат копии, оригинал в куче теряется (утечка)
    Base *p = new Base();
    return *p;
}
Base *func5() {  // корректно, но удалять должен вызывающий
    return new Base();
}
Base &func6() {  // работает, но удаление через delete &ref неочевидно
    return *new Base();
}

int main() {
    cout << "### 1. func1: локальный объект по значению\n";
    {
        Base a = func1();
        cout << "  получен #" << a.getId() << ", конец блока:\n";
    }
    cout << "\n### 2. func2: указатель на локальный объект\n";
    {
        Base *b = func2();  // объект уже удалён, b висячий (GCC может обнулить его)
        cout << "  указатель " << (void *)b << " недействителен, обращаться к нему нельзя\n";
    }
    cout << "\n### 3. func3: ссылка на локальный объект\n";
    {
        Base &c = func3();  // висячая ссылка, использовать нельзя
        cout << "  ссылка " << (void *)&c << " недействительна\n";
    }
    cout << "\n### 4. func4: new + возврат по значению\n";
    {
        Base d = func4();
        cout << "  получена копия #" << d.getId() << ", конец блока:\n";
    }
    cout << "  (деструктор оригинала не вызван -> утечка памяти)\n";
    cout << "\n### 5. func5: new + указатель\n";
    {
        Base *e = func5();
        cout << "  получен #" << e->getId() << ", delete:\n";
        delete e;
    }
    cout << "\n### 6. func6: new + ссылка\n";
    {
        Base &f = func6();
        cout << "  получен #" << f.getId() << ", delete &f:\n";
        delete &f;
    }
    return 0;
}
