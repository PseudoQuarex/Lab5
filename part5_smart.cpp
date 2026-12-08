// ЛР5, программа 5: unique_ptr и shared_ptr.
// Сборка: g++ -std=c++17 -Wall -o part5 part5_smart.cpp
#include <iostream>
#include <memory>
using namespace std;

class Base {
    int id;
    static int counter;

public:
    Base() : id(++counter) {
        cout << "    Base()  создан #" << id << "\n";
    }
    ~Base() {
        cout << "    ~Base() удалён #" << id << "\n";
    }
    int getId() const {
        return id;
    }
};
int Base::counter = 0;

// unique_ptr
void takeUnique(unique_ptr<Base> p) {  // владение передаётся функции
    cout << "    takeUnique: владею #" << p->getId() << "\n";
}  // здесь p умирает -> объект удаляется
void useUnique(const unique_ptr<Base> &p) {  // только пользуемся, владелец прежний
    cout << "    useUnique: #" << p->getId() << "\n";
}
unique_ptr<Base> makeUnique() {  // владение уходит вызывающему
    return make_unique<Base>();
}
// shared_ptr
void takeSharedByValue(shared_ptr<Base> p) {  // счётчик +1 на время вызова
    cout << "    takeSharedByValue: use_count = " << p.use_count() << "\n";
}
void takeSharedByRef(const shared_ptr<Base> &p) {  // счётчик не меняется
    cout << "    takeSharedByRef: use_count = " << p.use_count() << "\n";
}

int main() {
    cout << "### 1. Локальный объект и unique_ptr: оба умирают в конце блока\n";
    {
        Base local;
        unique_ptr<Base> u = make_unique<Base>();
        cout << "  конец блока\n";
    }
    cout << "\n### 2. unique_ptr нельзя копировать, только перемещать\n";
    {
        unique_ptr<Base> u1 = make_unique<Base>();
        // unique_ptr<Base> u2 = u1;  // ОШИБКА компиляции
        unique_ptr<Base> u2 = move(u1);
        cout << "  после move: u1 " << (u1 ? "владеет" : "пуст") << ", u2 " << (u2 ? "владеет" : "пуст") << "\n";
    }
    cout << "\n### 3. unique_ptr в функциях\n";
    {
        unique_ptr<Base> u = make_unique<Base>();
        useUnique(u);
        takeUnique(move(u));  // объект удалится внутри функции
        cout << "  после вызова u " << (u ? "владеет" : "пуст") << "\n";
    }
    cout << "\n### 4. unique_ptr из функции\n";
    {
        unique_ptr<Base> u = makeUnique();
        cout << "  получен #" << u->getId() << ", конец блока\n";
    }
    cout << "\n### 5. shared_ptr: счётчик ссылок\n";
    {
        shared_ptr<Base> s1 = make_shared<Base>();
        {
            shared_ptr<Base> s2 = s1;
            cout << "  use_count с копией s2: " << s1.use_count() << "\n";
            takeSharedByValue(s1);
            takeSharedByRef(s1);
        }
        cout << "  s2 умер, use_count: " << s1.use_count() << " (объект жив)\n";
        s1.reset();
        cout << "  после reset use_count: " << s1.use_count() << "\n";
    }
    cout << "\n### 6. Создание через new (без make_*)\n";
    {
        unique_ptr<Base> u(new Base());
        shared_ptr<Base> s(new Base());
        cout << "  конец блока\n";
    }
    return 0;
}
