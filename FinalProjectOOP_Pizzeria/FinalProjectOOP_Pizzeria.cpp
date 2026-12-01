#include <iostream>
#include <iomanip> //щоб ціна виглядала як 150.00, а не 150
#include <string>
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

    // Забороняємо копіювання: замовлення володіє вказівниками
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



int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
#endif
    cout << fixed << setprecision(2);

    Pizzeria pizzeria;

    StandardPizza* margherita = new StandardPizza("Маргарита", 150);
    margherita->add_ingredient(Ingredient("тісто", 50));
    margherita->add_ingredient(Ingredient("соус", 20));
    margherita->add_ingredient(Ingredient("сир", 30));
    margherita->add_ingredient(Ingredient("базилік", 10));
    pizzeria.add_pizza(margherita);

    StandardPizza* pepperoni = new StandardPizza("Пепероні", 190);
    pepperoni->add_ingredient(Ingredient("тісто", 50));
    pepperoni->add_ingredient(Ingredient("соус", 20));
    pepperoni->add_ingredient(Ingredient("сир", 30));
    pepperoni->add_ingredient(Ingredient("салямі", 45));
    pizzeria.add_pizza(pepperoni);

    pizzeria.add_ingredient(Ingredient("сир", 30));
    pizzeria.add_ingredient(Ingredient("гриби", 25));
    pizzeria.add_ingredient(Ingredient("оливки", 20));
    pizzeria.add_ingredient(Ingredient("шинка", 40));
    pizzeria.add_ingredient(Ingredient("ананас", 25));

    int choice = -1;
    while (choice != 0) {
        cout << endl << "===== ПІЦЕРІЯ =====" << endl;
        cout << "1. Переглянути меню" << endl;
        cout << "2. Переглянути продукти" << endl;
        cout << "3. Зробити замовлення" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        choice = read_number(0, 3);
        if (choice == 1) {
            pizzeria.show_menu();
        }
        else if (choice == 2) {
            pizzeria.show_ingredients();
        }
        else if (choice == 3) {
            make_order(pizzeria);
        }

    }



}