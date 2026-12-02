#include <iostream>
#include <iomanip> //щоб ціна виглядала як 150.00, а не 150
#include <string>
#include <algorithm>
#include <vector>

#ifdef _WIN32 //щоб код працював і на інших системах
#include <windows.h>
#endif

using namespace std;


// Ingredient

class Ingredient {
private:
    string name_;
    double price_;

public:
    Ingredient(string name, double price) {
        name_ = name;
        price_ = 0;
        set_price(price);
    }

    string get_name() const {
        return name_;
    }

    double get_price() const {
        return price_;
    }

    // Інкапсуляція- ціна має бути більшою за 0
    void set_price(double price) {
        if (price > 0) {
            price_ = price;
        }
        else {
            cout << "Помилка: ціна має бути більшою за 0" << endl;
        }
    }
};


// Pizza - абстрактний базовий клас

class Pizza {
protected:
    string name_;
    vector<Ingredient> ingredients_;

public:
    Pizza(string name) {
        name_ = name;
    }

    //щоб delete через Pizza* працював правильно
    virtual ~Pizza() {}

    void add_ingredient(Ingredient ingredient) {
        ingredients_.push_back(ingredient);
    }

    string get_name() const {
        return name_;
    }

    void set_name(string name) {
        name_ = name;
    }

    // перевіряє, чи є в піци продукт з такою назвою (find_if + лямбда)
    bool has_ingredient(string ingredient_name) const {
        vector<Ingredient>::const_iterator it = find_if(
            ingredients_.begin(), ingredients_.end(),
            [&ingredient_name](const Ingredient& ingredient) {
                return ingredient.get_name() == ingredient_name;
            });
        if (it == ingredients_.end()) {
            return false;
        }
        return true;
    }
    //склад піци 1м рядком
    string get_composition() const {
        string result = "";
        int count = ingredients_.size();
        int i = 0;
        while (i < count) {
            result = result + ingredients_[i].get_name();
            if (i < count - 1) {
                result = result + ", ";
            }
            i = i + 1;
        }
        return result;
    }

    //чисто віртуальні функції: кожен нащадок реалізує по своєму
    virtual double get_price() const = 0;
    virtual string get_type() const = 0;

    //створює копію піци того ж типу
    virtual Pizza* clone() const = 0;

    void print() const {
        cout << name_ << " (" << get_type() << ") | "
            << get_composition() << " | "
            << get_price() << " грн" << endl;
    }
};


// StandardPizza - піца з меню, фіксована ціна

class StandardPizza : public Pizza {
private:
    double price_;

public:
    StandardPizza(string name, double price) : Pizza(name) {
        price_ = price;
    }

    double get_price() const override {
        return price_;
    }
    void set_price(double price) {
        if (price > 0) {
            price_ = price;
        }
        else {
            cout << "Помилка: ціна має бути більшою за 0" << endl;
        }
    }
    string get_type() const override {
        return "стандартна";
    }

    Pizza* clone() const override {
        return new StandardPizza(*this);
    }
};


//CustomPizza - піца, яку склав клієнт
//ціна = основа (тісто + соус) + сума складників

class CustomPizza : public Pizza {
private:
    double base_price_;

public:
    CustomPizza() : Pizza("Власна піца") {
        base_price_ = 80;
    }

    double get_price() const override {
        double sum = base_price_;
        int count = ingredients_.size();
        int i = 0;
        while (i < count) {
            sum = sum + ingredients_[i].get_price();
            i = i + 1;
        }
        return sum;
    }

    string get_type() const override {
        return "власна";
    }

    Pizza* clone() const override {
        return new CustomPizza(*this);
    }
};


//Order - замовлення клієнта (к-ка піц)
class Order {
private:
    vector<Pizza*> pizzas_;

public:
    Order() {}

    // забороняємо копіювання: замовлення володіє вказівниками
    Order(const Order& other) = delete;
    Order& operator=(const Order& other) = delete;

    ~Order() {
        int i = 0;
        while (i < (int)pizzas_.size()) {
            delete pizzas_[i];
            i = i + 1;
        }
    }

    // додаємо копію піци через clone
    void add_pizza(const Pizza* pizza) {
        pizzas_.push_back(pizza->clone());
    }

    double get_total() const {
        double total = 0;
        int i = 0;
        while (i < (int)pizzas_.size()) {
            total = total + pizzas_[i]->get_price();
            i = i + 1;
        }
        return total;
    }

    void print() const {
        cout << "--- ЗАМОВЛЕННЯ ---" << endl;
        int i = 0;
        while (i < (int)pizzas_.size()) {
            cout << i + 1 << ". ";
            pizzas_[i]->print();   // поліморфний виклик
            i = i + 1;
        }
        cout << "Разом: " << get_total() << " грн" << endl;
    }
};


// Pizzeria - меню піцерії 

class Pizzeria {
private:
    vector<Pizza*> menu_;
    vector<Ingredient> ingredients_;   // продукти 

public:
    Pizzeria() {}

    Pizzeria(const Pizzeria& other) = delete;
    Pizzeria& operator=(const Pizzeria& other) = delete;

    ~Pizzeria() {
        int i = 0;
        while (i < (int)menu_.size()) {
            delete menu_[i];
            i = i + 1;
        }
    }

    //піцерія зберігає піцу і сама її видаляє
    void add_pizza(Pizza* pizza) {
        menu_.push_back(pizza);
    }

    const Pizza* get_pizza(int index) const {
        return menu_[index];
    }
    int get_pizza_count() const {
        return menu_.size();
    }

    void add_ingredient(Ingredient ingredient) {
        ingredients_.push_back(ingredient);
    }

    int get_ingredient_count() const {
        return ingredients_.size();
    }

    Ingredient get_ingredient(int index) const {
        return ingredients_[index];

    }
    void show_ingredients() const {
        cout << "--- ПРОДУКТИ ---" << endl;
        int i = 0;
        while (i < (int)ingredients_.size()) {
            cout << i + 1 << ". " << ingredients_[i].get_name()
                << " - " << ingredients_[i].get_price() << " грн" << endl;
            i = i + 1;
        }
    }
    void show_menu() const {
        cout << "--- МЕНЮ ПІЦ ---" << endl;
        int i = 0;
        while (i < (int)menu_.size()) {
            cout << i + 1 << ". ";
            menu_[i]->print();
            i = i + 1;
        }
    }
    // не const версія: потрібна, щоб змінювати піцу з меню
    Pizza* get_pizza_for_edit(int index) {
        return menu_[index];
    }

    // піцерія володіє піцою, тому спочатку delete, потім прибираємо вказівник
    void remove_pizza(int index) {
        delete menu_[index];
        menu_.erase(menu_.begin() + index);
    }

    void remove_ingredient(int index) {
        ingredients_.erase(ingredients_.begin() + index);
    }

    void edit_ingredient(int index, string name, double price) {
        ingredients_[index] = Ingredient(name, price);
    }

    // сортування меню за ціною (від дешевої до дорогої)
    void sort_by_price() {
        sort(menu_.begin(), menu_.end(),
            [](const Pizza* first, const Pizza* second) {
                return first->get_price() < second->get_price();
            });
    }

    // сортування меню за назвою
    void sort_by_name() {
        sort(menu_.begin(), menu_.end(),
            [](const Pizza* first, const Pizza* second) {
                return first->get_name() < second->get_name();
            });
    }

    // виводить усі піци, у складі яких є продукт
    void show_pizzas_with_ingredient(string ingredient_name) const {
        cout << "--- ПІЦИ З ПРОДУКТОМ: " << ingredient_name << " ---" << endl;
        int found = 0;
        vector<Pizza*>::const_iterator it = menu_.begin();
        while (it != menu_.end()) {
            // find_if шукає наступну піцу, що підходить, починаючи з it
            it = find_if(it, menu_.end(),
                [&ingredient_name](const Pizza* pizza) {
                    return pizza->has_ingredient(ingredient_name);
                });
            if (it != menu_.end()) {
                (*it)->print();
                found = found + 1;
                it = it + 1;
            }
        }
        if (found == 0) {
            cout << "Нічого не знайдено" << endl;
        }
    }
};

// читає число від min до max, поки не введуть правильне
int read_number(int min, int max) {
    int number;
    while (true) {
        cin >> number;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Введіть число: ";
        }
        else if (number < min || number > max) {
            cout << "Число має бути від " << min << " до " << max << ": ";
        }
        else {
            return number;
        }
    }
}

// складання власної піци клієнтом
void make_custom_pizza(const Pizzeria& pizzeria, Order& order) {
    CustomPizza custom;
    pizzeria.show_ingredients();
    int choice = -1;
    while (choice != 0) {
        cout << "Додати продукт (0 - закінчити): ";
        choice = read_number(0, pizzeria.get_ingredient_count());
        if (choice != 0) {
            custom.add_ingredient(pizzeria.get_ingredient(choice - 1));
            cout << "Додано: " << pizzeria.get_ingredient(choice - 1).get_name() << endl;
        }
    }
    cout << "Власна піца готова: " << custom.get_price() << " грн" << endl;
    order.add_pizza(&custom);
}

//замовлення: піца з меню + власна піца
void make_order(const Pizzeria& pizzeria) {
    Order order;
    int choice = -1;
    while (choice != 3) {
        cout << endl << "--- ЗАМОВЛЕННЯ: ДІЇ ---" << endl;
        cout << "1. Додати піцу з меню" << endl;
        cout << "2. Скласти власну піцу" << endl;
        cout << "3. Завершити замовлення" << endl;
        cout << "Ваш вибір: ";
        choice = read_number(1, 3);
        if (choice == 1) {
            pizzeria.show_menu();
            cout << "Номер піци: ";
            int number = read_number(1, pizzeria.get_pizza_count());
            order.add_pizza(pizzeria.get_pizza(number - 1));
            cout << "Додано до замовлення" << endl;
        }
        else if (choice == 2) {
            make_custom_pizza(pizzeria, order);
        }
    }
    cout << endl;
    order.print();
}
// читає непорожній рядок (назва може бути з пробілами)
string read_text() {
    string text = "";
    while (text == "") {
        getline(cin, text);
    }
    return text;
}

// читає ціну, поки не введуть число більше 0
double read_price() {
    double price;
    while (true) {
        cin >> price;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Введіть число: ";
        }
        else if (price <= 0) {
            cout << "Ціна має бути більшою за 0: ";
        }
        else {
            return price;
        }
    }
}

// додавання нової піци в меню
void add_menu_pizza(Pizzeria& pizzeria) {
    cout << "Назва піци: ";
    string name = read_text();
    cout << "Ціна: ";
    double price = read_price();
    StandardPizza* pizza = new StandardPizza(name, price);
    if (pizzeria.get_ingredient_count() > 0) {
        pizzeria.show_ingredients();
        int choice = -1;
        while (choice != 0) {
            cout << "Додати склад. (0 - закінчити): ";
            choice = read_number(0, pizzeria.get_ingredient_count());
            if (choice != 0) {
                pizza->add_ingredient(pizzeria.get_ingredient(choice - 1));
            }
        }
    }
    pizzeria.add_pizza(pizza);
    cout << "Піцу додано" << endl;
}

// видалення піци з меню
void delete_menu_pizza(Pizzeria& pizzeria) {
    if (pizzeria.get_pizza_count() == 0) {
        cout << "Меню порожнє" << endl;
        return;
    }
    pizzeria.show_menu();
    cout << "Номер піци для видалення (0 - скасувати): ";
    int number = read_number(0, pizzeria.get_pizza_count());
    if (number != 0) {
        pizzeria.remove_pizza(number - 1);
        cout << "Піцу видалено" << endl;
    }
}

// зміна назви і ціни піци з меню
void edit_menu_pizza(Pizzeria& pizzeria) {
    if (pizzeria.get_pizza_count() == 0) {
        cout << "Меню порожнє" << endl;
        return;
    }
    pizzeria.show_menu();
    cout << "Номер піци для зміни (0 - скасувати): ";
    int number = read_number(0, pizzeria.get_pizza_count());
    if (number == 0) {
        return;
    }
    Pizza* pizza = pizzeria.get_pizza_for_edit(number - 1);
    // set_price є тільки у StandardPizza, тому перевіряємо тип через dynamic_cast
    StandardPizza* standard = dynamic_cast<StandardPizza*>(pizza);
    if (standard == nullptr) {
        cout << "Цю піцу змінити не можна" << endl;
        return;
    }
    cout << "Нова назва: ";
    standard->set_name(read_text());
    cout << "Нова ціна: ";
    standard->set_price(read_price());
    cout << "Піцу змінено" << endl;
}

// додавання продукту
void add_menu_ingredient(Pizzeria& pizzeria) {
    cout << "Назва продукту: ";
    string name = read_text();
    cout << "Ціна: ";
    double price = read_price();
    pizzeria.add_ingredient(Ingredient(name, price));
    cout << "Продукт додано" << endl;
}

// видалення продукту
void delete_menu_ingredient(Pizzeria& pizzeria) {
    if (pizzeria.get_ingredient_count() == 0) {
        cout << "Продуктів немає" << endl;
        return;
    }
    pizzeria.show_ingredients();
    cout << "Номер продукту для видалення (0 - скасувати): ";
    int number = read_number(0, pizzeria.get_ingredient_count());
    if (number != 0) {
        pizzeria.remove_ingredient(number - 1);
        cout << "Продукт видалено" << endl;
    }
}

// зміна назви і ціни продукту
void edit_menu_ingredient(Pizzeria& pizzeria) {
    if (pizzeria.get_ingredient_count() == 0) {
        cout << "Продуктів немає" << endl;
        return;
    }
    pizzeria.show_ingredients();
    cout << "Номер продукту для зміни (0 - скасувати): ";
    int number = read_number(0, pizzeria.get_ingredient_count());
    if (number == 0) {
        return;
    }
    cout << "Нова назва: ";
    string name = read_text();
    cout << "Нова ціна: ";
    double price = read_price();
    pizzeria.edit_ingredient(number - 1, name, price);
    cout << "Продукт змінено" << endl;
}

// підменю керування піцами і продуктами
void manage_menu(Pizzeria& pizzeria) {
    int choice = -1;
    while (choice != 0) {
        cout << endl << "--- КЕРУВАННЯ ---" << endl;
        cout << "1. Додати піцу" << endl;
        cout << "2. Видалити піцу" << endl;
        cout << "3. Змінити піцу" << endl;
        cout << "4. Додати продукт" << endl;
        cout << "5. Видалити продукт" << endl;
        cout << "6. Змінити продукт" << endl;
        cout << "0. Назад" << endl;
        cout << "Ваш вибір: ";
        choice = read_number(0, 6);
        if (choice == 1) {
            add_menu_pizza(pizzeria);
        }
        else if (choice == 2) {
            delete_menu_pizza(pizzeria);
        }
        else if (choice == 3) {
            edit_menu_pizza(pizzeria);
        }
        else if (choice == 4) {
            add_menu_ingredient(pizzeria);
        }
        else if (choice == 5) {
            delete_menu_ingredient(pizzeria);
        }
        else if (choice == 6) {
            edit_menu_ingredient(pizzeria);
        }
    }
    // пошук піци за складником: клієнт обирає продукт зі списку
    void search_pizza(const Pizzeria & pizzeria) {
        if (pizzeria.get_ingredient_count() == 0) {
            cout << "Продуктів немає" << endl;
            return;
        }
        pizzeria.show_ingredients();
        cout << "Номер продукту (0 - скасувати): ";
        int number = read_number(0, pizzeria.get_ingredient_count());
        if (number != 0) {
            pizzeria.show_pizzas_with_ingredient(pizzeria.get_ingredient(number - 1).get_name());
        }
    }

    // сортування меню
    void sort_menu(Pizzeria & pizzeria) {
        cout << "1. За ціною" << endl;
        cout << "2. За назвою" << endl;
        cout << "0. Скасувати" << endl;
        cout << "Ваш вибір: ";
        int choice = read_number(0, 2);
        if (choice == 1) {
            pizzeria.sort_by_price();
            pizzeria.show_menu();
        }
        else if (choice == 2) {
            pizzeria.sort_by_name();
            pizzeria.show_menu();
        }
    }
}
// створює стандартну піцу і одразу додає основу (тісто і соус)
StandardPizza* create_pizza(string name, double price) {
    StandardPizza* pizza = new StandardPizza(name, price);
    pizza->add_ingredient(Ingredient("тісто", 50));
    pizza->add_ingredient(Ingredient("соус", 20));
    return pizza;
}

// початкове наповнення піцерії: піци і продукти
void fill_pizzeria(Pizzeria& pizzeria) {
    StandardPizza* pizza = create_pizza("Маргарита", 150);
    pizza->add_ingredient(Ingredient("моцарела", 35));
    pizza->add_ingredient(Ingredient("базилік", 10));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Пепероні", 190);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("салямі", 45));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Гавайська", 200);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("шинка", 40));
    pizza->add_ingredient(Ingredient("ананас", 25));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Чотири сири", 230);
    pizza->add_ingredient(Ingredient("моцарела", 35));
    pizza->add_ingredient(Ingredient("пармезан", 40));
    pizza->add_ingredient(Ingredient("горгонзола", 45));
    pizza->add_ingredient(Ingredient("сир", 30));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Мисливська", 210);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("бекон", 40));
    pizza->add_ingredient(Ingredient("салямі", 45));
    pizza->add_ingredient(Ingredient("цибуля", 10));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Грибна", 180);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("гриби", 25));
    pizza->add_ingredient(Ingredient("цибуля", 10));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Морська", 260);
    pizza->add_ingredient(Ingredient("моцарела", 35));
    pizza->add_ingredient(Ingredient("креветки", 80));
    pizza->add_ingredient(Ingredient("лосось", 70));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Вегетаріанська", 170);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("помідори", 20));
    pizza->add_ingredient(Ingredient("перець", 20));
    pizza->add_ingredient(Ingredient("оливки", 20));
    pizza->add_ingredient(Ingredient("кукурудза", 15));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("М'ясна", 240);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("курка", 40));
    pizza->add_ingredient(Ingredient("бекон", 40));
    pizza->add_ingredient(Ingredient("шинка", 40));
    pizzeria.add_pizza(pizza);

    pizza = create_pizza("Барбекю", 220);
    pizza->add_ingredient(Ingredient("сир", 30));
    pizza->add_ingredient(Ingredient("курка", 40));
    pizza->add_ingredient(Ingredient("цибуля", 10));
    pizza->add_ingredient(Ingredient("перець", 20));
    pizzeria.add_pizza(pizza);

    pizzeria.add_ingredient(Ingredient("сир", 30));
    pizzeria.add_ingredient(Ingredient("моцарела", 35));
    pizzeria.add_ingredient(Ingredient("пармезан", 40));
    pizzeria.add_ingredient(Ingredient("гриби", 25));
    pizzeria.add_ingredient(Ingredient("оливки", 20));
    pizzeria.add_ingredient(Ingredient("шинка", 40));
    pizzeria.add_ingredient(Ingredient("салямі", 45));
    pizzeria.add_ingredient(Ingredient("бекон", 40));
    pizzeria.add_ingredient(Ingredient("курка", 40));
    pizzeria.add_ingredient(Ingredient("ананас", 25));
    pizzeria.add_ingredient(Ingredient("помідори", 20));
    pizzeria.add_ingredient(Ingredient("перець", 20));
    pizzeria.add_ingredient(Ingredient("цибуля", 10));
    pizzeria.add_ingredient(Ingredient("кукурудза", 15));
    pizzeria.add_ingredient(Ingredient("лосось", 70));
    pizzeria.add_ingredient(Ingredient("креветки", 80));
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
#endif
    cout << fixed << setprecision(2);

    Pizzeria pizzeria;
    fill_pizzeria(pizzeria); 

    int choice = -1;
    while (choice != 0) {
        cout << endl << "===== ПІЦЕРІЯ =====" << endl;
        cout << "1. Переглянути меню" << endl;
        cout << "2. Переглянути продукти" << endl;
        cout << "3. Зробити замовлення" << endl;
        cout << "4. Керування меню" << endl;
        cout << "5. Пошук піци за складником" << endl;
        cout << "6. Сортувати меню" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        choice = read_number(0, 6);
        if (choice == 1) {
            pizzeria.show_menu();
        }
        else if (choice == 2) {
            pizzeria.show_ingredients();
        }
        else if (choice == 3) {
            make_order(pizzeria);
        }
        else if (choice == 4) {
            manage_menu(pizzeria);
        
        }
        else if (choice == 5) {
            search_pizza(pizzeria);
        }
        else if (choice == 6) {
            sort_menu(pizzeria);
        }
    }
}