#include <iostream>
#include <iomanip> //щоб ціна виглядала як 150.00, а не 150
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdlib>

#ifdef _WIN32 //щоб код працював і на інших системах
#include <windows.h>
#endif

using namespace std;



const string category_sauce = "соус";
const string category_filling = "начинка";
const string category_extra = "додаток";

//продукти і піци зберігаються окремо
const string ingredients_file = "ingredients.txt";
const string pizzas_file = "pizzas.txt";




class Table {
private:
    vector<string> header_;
    vector<vector<string> > rows_;

    void print_line(const vector<int>& widths) const {
        cout << "+";
        int i = 0;
        while (i < (int)widths.size()) {
            cout << string(widths[i] + 2, '-') << "+";
            i = i + 1;
        }
        cout << endl;
    }

    void print_row(const vector<string>& row, const vector<int>& widths) const {
        cout << "|";
        int i = 0;
        while (i < (int)widths.size()) {
            cout << " " << left << setw(widths[i]) << row[i] << " |";
            i = i + 1;
        }
        cout << endl;
    }

public:
    Table(vector<string> header) {
        header_ = header;
    }

    void add_row(vector<string> row) {
        rows_.push_back(row);
    }


    static string money(double value) {
        ostringstream out;
        out << fixed << setprecision(2) << value;
        return out.str();
    }

    void print() const {

        vector<int> widths;
        int i = 0;
        while (i < (int)header_.size()) {
            widths.push_back((int)header_[i].size());
            i = i + 1;
        }
        i = 0;
        while (i < (int)rows_.size()) {
            int j = 0;
            while (j < (int)widths.size()) {
                if ((int)rows_[i][j].size() > widths[j]) {
                    widths[j] = (int)rows_[i][j].size();
                }
                j = j + 1;
            }
            i = i + 1;
        }
        print_line(widths);
        print_row(header_, widths);
        print_line(widths);
        i = 0;
        while (i < (int)rows_.size()) {
            print_row(rows_[i], widths);
            i = i + 1;
        }
        print_line(widths);
    }
};



class Ingredient {
private:
    string name_;
    double price_;
    string category_;

public:
  
    Ingredient(string name, double price, string category = "інше") {
        if (name == "") {
            throw invalid_argument("назва не може бути порожньою");
        }
        name_ = name;
        price_ = 0;
        category_ = category;
        set_price(price);
    }

    string get_name() const {
        return name_;
    }

    double get_price() const {
        return price_;
    }

    string get_category() const {
        return category_;
    }

    // інкапсуляція
    void set_price(double price) {
        if (price > 0) {
            price_ = price;
        }
        else {
            throw invalid_argument("ціна має бути більшою за 0");
        }
    }

    //рядок для файлу: назва;ціна;категорія
    string to_line() const {
        return name_ + ";" + Table::money(price_) + ";" + category_;
    }
};


//абстрактний базовий клас

class Pizza {
protected:
    string name_;
    vector<Ingredient> ingredients_;

public:
    Pizza(string name) {
        set_name(name);
    }

    
    virtual ~Pizza() {}

    void add_ingredient(Ingredient ingredient) {
        ingredients_.push_back(ingredient);
    }

    string get_name() const {
        return name_;
    }

    void set_name(string name) {
        if (name == "") {
            throw invalid_argument("назва не може бути порожньою");
        }
        name_ = name;
    }

    // перевіряє
    bool has_ingredient(string ingredient_name) const {
        vector<Ingredient>::const_iterator it = find_if(
            ingredients_.begin(), ingredients_.end(),
            [&ingredient_name](const Ingredient& ingredient) {
                return ingredient.get_name() == ingredient_name;
            });
        return it != ingredients_.end();
    }


    string get_composition() const {
        string result = "";
        int count = (int)ingredients_.size();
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


    virtual double get_price() const = 0;
    virtual string get_type() const = 0;

    //створює копію піци того ж типу
    virtual Pizza* clone() const = 0;


    string to_line() const {
        string line = name_ + ";" + Table::money(get_price());
        int i = 0;
        while (i < (int)ingredients_.size()) {
            line = line + ";" + ingredients_[i].to_line();
            i = i + 1;
        }
        return line;
    }
};


class StandardPizza : public Pizza {
private:
    double price_;

public:
    StandardPizza(string name, double price) : Pizza(name) {
        price_ = 0;
        set_price(price);
    }

    double get_price() const override {
        return price_;
    }

    void set_price(double price) {
        if (price > 0) {
            price_ = price;
        }
        else {
            throw invalid_argument("ціна має бути більшою за 0");
        }
    }

    string get_type() const override {
        return "стандартна";
    }

    Pizza* clone() const override {
        return new StandardPizza(*this);
    }
};




class CustomPizza : public Pizza {
private:
    double base_price_;

public:
    CustomPizza() : Pizza("Власна піца") {
        base_price_ = 60;
    }

    double get_price() const override {
        double sum = base_price_;
        int i = 0;
        while (i < (int)ingredients_.size()) {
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

    Order(const Order& other) = delete;
    Order& operator=(const Order& other) = delete;

    ~Order() {
        int i = 0;
        while (i < (int)pizzas_.size()) {
            delete pizzas_[i];
            i = i + 1;
        }
    }

    // додає копію піци через clone
    void add_pizza(const Pizza* pizza) {
        pizzas_.push_back(pizza->clone());
    }

    bool is_empty() const {
        return pizzas_.empty();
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

    // чек
    void print_receipt(double paid) const {
        cout << endl << "===== ЧЕК =====" << endl;
        Table table({ "№", "Піца", "Тип", "Ціна, грн" });
        int i = 0;
        while (i < (int)pizzas_.size()) {
            // поліморфний виклик
            table.add_row({ to_string(i + 1), pizzas_[i]->get_name(),
                pizzas_[i]->get_type(), Table::money(pizzas_[i]->get_price()) });
            i = i + 1;
        }
        table.print();
        double total = get_total();
        cout << "Разом до сплати: " << Table::money(total) << " грн" << endl;
        cout << "Внесено:         " << Table::money(paid) << " грн" << endl;
        if (paid >= total) {
            cout << "Решта:           " << Table::money(paid - total) << " грн" << endl;
            cout << "Дякуємо за замовлення!" << endl;
        }
        else {
            cout << "НЕДОСТАТНЬО ГРОШЕЙ! Не вистачає: " << Table::money(total - paid) << " грн" << endl;
            cout << "Замовлення не оформлено" << endl;
        }
    }
};



class Pizzeria {
private:
    vector<Pizza*> menu_;
    vector<Ingredient> ingredients_;  

    
    static vector<string> split(const string& line, char separator) {
        vector<string> parts;
        string part = "";
        int i = 0;
        while (i < (int)line.size()) {
            if (line[i] == separator) {
                parts.push_back(part);
                part = "";
            }
            else {
                part = part + line[i];
            }
            i = i + 1;
        }
        parts.push_back(part);
        return parts;
    }

    static void delete_pizzas(vector<Pizza*>& list) {
        int i = 0;
        while (i < (int)list.size()) {
            delete list[i];
            i = i + 1;
        }
        list.clear();
    }

    
    void add_standard(string name, double price, string ingredient_names) {
        StandardPizza* pizza = new StandardPizza(name, price);
        menu_.push_back(pizza);
        pizza->add_ingredient(Ingredient("тісто", 50));
        vector<string> names = split(ingredient_names, ',');
        int i = 0;
        while (i < (int)names.size()) {
            int index = find_ingredient_index(names[i]);
            if (index == -1) {
                throw runtime_error("немає продукту: " + names[i]);
            }
            pizza->add_ingredient(ingredients_[index]);
            i = i + 1;
        }
    }

public:
    Pizzeria() {}

    Pizzeria(const Pizzeria& other) = delete;
    Pizzeria& operator=(const Pizzeria& other) = delete;

    ~Pizzeria() {
        delete_pizzas(menu_);
    }

    
    void add_pizza(Pizza* pizza) {
        if (find_pizza_index(pizza->get_name()) != -1) {
            delete pizza;
            throw invalid_argument("піца з такою назвою вже є");
        }
        menu_.push_back(pizza);
    }

    // at() кидає виняток out_of_range, якщо індекс неправильний
    const Pizza* get_pizza(int index) const {
        return menu_.at(index);
    }

    // зміна назви 
    void edit_pizza(int index, string name, double price) {
       
        StandardPizza* standard = dynamic_cast<StandardPizza*>(menu_.at(index));
        if (standard == nullptr) {
            throw invalid_argument("цю піцу змінити не можна");
        }
        int found = find_pizza_index(name);
        if (found != -1) {
            if (found != index) {
                throw invalid_argument("піца з такою назвою вже є");
            }
        }
        standard->set_price(price);
        standard->set_name(name);
    }

    int get_pizza_count() const {
        return (int)menu_.size();
    }


    void remove_pizza(int index) {
        delete menu_.at(index);
        menu_.erase(menu_.begin() + index);
    }

    void add_ingredient(Ingredient ingredient) {
        if (find_ingredient_index(ingredient.get_name()) != -1) {
            throw invalid_argument("продукт з такою назвою вже є");
        }
        ingredients_.push_back(ingredient);
    }

    int get_ingredient_count() const {
        return (int)ingredients_.size();
    }

    Ingredient get_ingredient(int index) const {
        return ingredients_.at(index);
    }

    void remove_ingredient(int index) {
        ingredients_.at(index);
        ingredients_.erase(ingredients_.begin() + index);
    }


    void edit_ingredient(int index, string name, double price) {
        int found = find_ingredient_index(name);
        if (found != -1) {
            if (found != index) {
                throw invalid_argument("продукт з такою назвою вже є");
            }
        }
        string category = ingredients_.at(index).get_category();
        ingredients_[index] = Ingredient(name, price, category);
    }

    // індекс продукту за назвою або -1, якщо такого немає (find_if)
    int find_ingredient_index(string name) const {
        vector<Ingredient>::const_iterator it = find_if(
            ingredients_.begin(), ingredients_.end(),
            [&name](const Ingredient& ingredient) {
                return ingredient.get_name() == name;
            });
        if (it == ingredients_.end()) {
            return -1;
        }
        return (int)(it - ingredients_.begin());
    }

    // індекс піци за назвою або -1, якщо такої немає (find_if)
    int find_pizza_index(string name) const {
        vector<Pizza*>::const_iterator it = find_if(
            menu_.begin(), menu_.end(),
            [&name](const Pizza* pizza) {
                return pizza->get_name() == name;
            });
        if (it == menu_.end()) {
            return -1;
        }
        return (int)(it - menu_.begin());
    }

    // продукти однієї категорії
    vector<Ingredient> get_ingredients_by_category(string category) const {
        vector<Ingredient> result;
        int i = 0;
        while (i < (int)ingredients_.size()) {
            if (ingredients_[i].get_category() == category) {
                result.push_back(ingredients_[i]);
            }
            i = i + 1;
        }
        return result;
    }

    
    vector<Pizza*> find_pizzas_with(string ingredient_name) const {
        vector<Pizza*> result;
        vector<Pizza*>::const_iterator it = menu_.begin();
        while (it != menu_.end()) {
            it = find_if(it, menu_.end(),
                [&ingredient_name](const Pizza* pizza) {
                    return pizza->has_ingredient(ingredient_name);
                });
            if (it != menu_.end()) {
                result.push_back(*it);
                it = it + 1;
            }
        }
        return result;
    }

    // сортування меню за ціною
    void sort_by_price() {
        sort(menu_.begin(), menu_.end(),
            [](const Pizza* first, const Pizza* second) {
                return first->get_price() < second->get_price();
            });
    }


    static void print_pizzas(const vector<Pizza*>& list) {
        Table table({ "№", "Назва", "Склад", "Ціна, грн" });
        int i = 0;
        while (i < (int)list.size()) {
            table.add_row({ to_string(i + 1), list[i]->get_name(),
                list[i]->get_composition(), Table::money(list[i]->get_price()) });
            i = i + 1;
        }
        table.print();
    }

    static void print_ingredients(const vector<Ingredient>& list) {
        Table table({ "№", "Продукт", "Ціна, грн", "Категорія" });
        int i = 0;
        while (i < (int)list.size()) {
            table.add_row({ to_string(i + 1), list[i].get_name(),
                Table::money(list[i].get_price()), list[i].get_category() });
            i = i + 1;
        }
        table.print();
    }

    void show_menu() const {
        print_pizzas(menu_);
    }

    void show_ingredients() const {
        print_ingredients(ingredients_);
    }


    bool save_all() const {
        ofstream ingredients_out(ingredients_file);
        ofstream pizzas_out(pizzas_file);
        if (ingredients_out.is_open() == false) {
            cout << "Не вдалося зберегти файл " << ingredients_file << endl;
            return false;
        }
        if (pizzas_out.is_open() == false) {
            cout << "Не вдалося зберегти файл " << pizzas_file << endl;
            return false;
        }
        int i = 0;
        while (i < (int)ingredients_.size()) {
            ingredients_out << ingredients_[i].to_line() << endl;
            i = i + 1;
        }
        i = 0;
        while (i < (int)menu_.size()) {
            pizzas_out << menu_[i]->to_line() << endl;
            i = i + 1;
        }
        return true;
    }


    bool load_all() {
        ifstream ingredients_in(ingredients_file);
        ifstream pizzas_in(pizzas_file);
        if (ingredients_in.is_open() == false) {
            return false;
        }
        if (pizzas_in.is_open() == false) {
            return false;
        }
        vector<Ingredient> new_ingredients;
        vector<Pizza*> new_menu;
        string line;
        try {
            while (getline(ingredients_in, line)) {
                if (line != "") {
                    vector<string> parts = split(line, ';');
                    if (parts.size() != 3) {
                        throw runtime_error("поганий рядок продуктів: " + line);
                    }
                    new_ingredients.push_back(Ingredient(parts[0], stod(parts[1]), parts[2]));
                }
            }
            while (getline(pizzas_in, line)) {
                if (line != "") {
                    vector<string> parts = split(line, ';');
                    if (parts.size() < 2) {
                        throw runtime_error("поганий рядок піц: " + line);
                    }
                    if ((parts.size() - 2) % 3 != 0) {
                        throw runtime_error("поганий склад піци: " + line);
                    }
                    StandardPizza* pizza = new StandardPizza(parts[0], stod(parts[1]));
                    new_menu.push_back(pizza);
                    int i = 2;
                    while (i < (int)parts.size()) {
                        pizza->add_ingredient(Ingredient(parts[i], stod(parts[i + 1]), parts[i + 2]));
                        i = i + 3;
                    }
                }
            }
        }
        catch (const exception&) {
            cout << "Файли пошкоджені або мають неправильний формат, беремо початкову базу" << endl;
            delete_pizzas(new_menu);
            return false;
        }
        delete_pizzas(menu_);
        menu_ = new_menu;
        ingredients_ = new_ingredients;
        return true;
    }


    void fill_defaults() {
        add_ingredient(Ingredient("томатний соус", 20, category_sauce));
        add_ingredient(Ingredient("білий соус", 25, category_sauce));
        add_ingredient(Ingredient("песто", 30, category_sauce));
        add_ingredient(Ingredient("моцарела", 35, category_filling));
        add_ingredient(Ingredient("шинка", 40, category_filling));
        add_ingredient(Ingredient("салямі", 45, category_filling));
        add_ingredient(Ingredient("курка", 40, category_filling));
        add_ingredient(Ingredient("гриби", 25, category_filling));
        add_ingredient(Ingredient("оливки", 20, category_filling));
        add_ingredient(Ingredient("ананас", 25, category_filling));
        add_ingredient(Ingredient("мед", 15, category_extra));
        add_ingredient(Ingredient("гострий соус", 10, category_extra));
        add_ingredient(Ingredient("оливкова олія", 10, category_extra));
        add_ingredient(Ingredient("фісташки", 30, category_extra));
        add_ingredient(Ingredient("мигдаль", 30, category_extra));

        add_standard("Маргарита", 150, "томатний соус,моцарела,оливкова олія");
        add_standard("Пепероні", 190, "томатний соус,моцарела,салямі,гострий соус");
        add_standard("Гавайська", 200, "томатний соус,моцарела,шинка,ананас");
        add_standard("Грибна", 180, "білий соус,моцарела,гриби,оливкова олія");
        add_standard("Курка з грибами", 220, "білий соус,моцарела,курка,гриби");
        add_standard("Вегетаріанська", 170, "томатний соус,моцарела,оливки,гриби");
        add_standard("Песто з куркою", 230, "песто,моцарела,курка,фісташки");
        add_standard("Гостра з медом", 210, "томатний соус,моцарела,салямі,мед,гострий соус");
    }
};




class Input {
private:

    static void skip_bad_input() {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Введіть число: ";
    }

public:

    static int read_number(int min, int max) {
        int number;
        while (true) {
            cin >> number;
            if (cin.fail()) {
                skip_bad_input();
            }
            else {
                cin.ignore(1000, '\n');
                if (number >= min) {
                    if (number <= max) {
                        return number;
                    }
                }
                cout << "Число має бути від " << min << " до " << max << ": ";
            }
        }
    }


    static double read_double(double min) {
        double number;
        while (true) {
            cin >> number;
            if (cin.fail()) {
                skip_bad_input();
            }
            else {
                cin.ignore(1000, '\n');
                if (number >= min) {
                    return number;
                }
                cout << "Число має бути не менше " << min << ": ";
            }
        }
    }

    static string read_text() {
        string text = "";
        while (text == "") {
            getline(cin, text);
            if (cin.fail()) {
                exit(0);
            }
            if (text.find_first_not_of(' ') == string::npos) {
                text = "";
            }
            else if (text.size() > 30) {
                cout << "Занадто довга назва (максимум 30 символів): ";
                text = "";
            }
            else if (text.find(';') != string::npos) {
                cout << "Символ ; заборонений: ";
                text = "";
            }
        }
        return text;
    }
};




class App {
private:
    Pizzeria pizzeria_;

  
    int ask_number(string text, int count) {
        cout << text << " (0 - скасувати): ";
        return Input::read_number(0, count);
    }


    bool choose_step(Pizza& pizza, string category, string title,
        int min_count, int max_count) {
        vector<Ingredient> list = pizzeria_.get_ingredients_by_category(category);
        int list_size = (int)list.size();
        if (list_size == 0) {
            cout << "Немає продуктів категорії \"" << category << "\"" << endl;
            if (min_count > 0) {
                return false;
            }
            return true;
        }
        cout << endl << title << endl;
        Pizzeria::print_ingredients(list);
        int chosen = 0;
        bool finished = false;
        while (finished == false) {
            int number = 0;
            if (chosen < min_count) {
                cout << "Ваш вибір (номер): ";
                number = Input::read_number(1, list_size);
            }
            else {
                cout << "Ваш вибір (номер, 0 - далі): ";
                number = Input::read_number(0, list_size);
            }
            if (number == 0) {
                finished = true;
            }
            else if (pizza.has_ingredient(list[number - 1].get_name())) {
                cout << "Цей продукт уже додано" << endl;
            }
            else {
                pizza.add_ingredient(list[number - 1]);
                chosen = chosen + 1;
                cout << "Додано: " << list[number - 1].get_name() << endl;
                if (chosen == max_count) {
                    finished = true;
                }
            }
        }
        return true;
    }

    // 3 кроки складання піци: соус, начинка, додатки 
    bool build_pizza(Pizza& pizza) {
        if (choose_step(pizza, category_sauce, "КРОК 1 з 3: оберіть соус (один)", 1, 1) == false) {
            return false;
        }
        if (choose_step(pizza, category_filling, "КРОК 2 з 3: оберіть начинку (від 1 до 5)", 1, 5) == false) {
            return false;
        }
        choose_step(pizza, category_extra, "КРОК 3 з 3: оберіть додатки (до 3, можна пропустити)", 0, 3);
        return true;
    }


    void make_custom_pizza(Order& order) {
        CustomPizza custom;
        cout << endl << "=== СКЛАДАННЯ ВЛАСНОЇ ПІЦИ ===" << endl;
        cout << "Основа (тісто): " << Table::money(custom.get_price()) << " грн" << endl;
        if (build_pizza(custom) == false) {
            return;
        }
        cout << endl << "Ваша піца: " << custom.get_composition() << endl;
        cout << "Ціна: " << Table::money(custom.get_price()) << " грн" << endl;
        cout << "1 - додати до замовлення, 0 - скасувати: ";
        if (Input::read_number(0, 1) == 1) {
            order.add_pizza(&custom);
            cout << "Власну піцу додано до замовлення" << endl;
        }
    }

    void make_order() {
        Order order;
        int choice = -1;
        while (choice != 3) {
            cout << endl << "--- ЗАМОВЛЕННЯ: ДІЇ ---" << endl;
            cout << "1. Додати піцу з меню" << endl;
            cout << "2. Скласти власну піцу" << endl;
            cout << "3. Завершити замовлення" << endl;
            cout << "Ваш вибір: ";
            choice = Input::read_number(1, 3);
            if (choice == 1) {
                if (pizzeria_.get_pizza_count() == 0) {
                    cout << "Меню порожнє" << endl;
                }
                else {
                    pizzeria_.show_menu();
                    int number = ask_number("Номер піци", pizzeria_.get_pizza_count());
                    if (number != 0) {
                        order.add_pizza(pizzeria_.get_pizza(number - 1));
                        cout << "Додано до замовлення" << endl;
                    }
                }
            }
            else if (choice == 2) {
                make_custom_pizza(order);
            }
        }
        if (order.is_empty()) {
            cout << "Замовлення порожнє" << endl;
            return;
        }
        cout << endl << "До сплати: " << Table::money(order.get_total())
            << " грн. Скільки грошей вносить клієнт: ";
        double paid = Input::read_double(0);
        order.print_receipt(paid);
    }

    // додавання нової піци в меню 
    void add_pizza() {
        cout << "Назва піци: ";
        string name = Input::read_text();
        cout << "Ціна: ";
        StandardPizza pizza(name, Input::read_double(0.01));
        pizza.add_ingredient(Ingredient("тісто", 50));
        if (build_pizza(pizza)) {
            pizzeria_.add_pizza(pizza.clone());   // піцерія отримує копію і сама її видалить
            cout << "Піцу додано" << endl;
        }
    }

    // зміна назви 
    void edit_pizza() {
        pizzeria_.show_menu();
        int number = ask_number("Номер піци для зміни", pizzeria_.get_pizza_count());
        if (number != 0) {
            cout << "Нова назва: ";
            string name = Input::read_text();
            cout << "Нова ціна: ";
            pizzeria_.edit_pizza(number - 1, name, Input::read_double(0.01));
            cout << "Піцу змінено" << endl;
        }
    }

    // додав продукту
    void add_ingredient() {
        cout << "Назва продукту: ";
        string name = Input::read_text();
        cout << "Ціна: ";
        double price = Input::read_double(0.01);
        cout << "Категорія: 1 - соус, 2 - начинка, 3 - додаток: ";
        int number = Input::read_number(1, 3);
        string category = category_extra;
        if (number == 1) {
            category = category_sauce;
        }
        else if (number == 2) {
            category = category_filling;
        }
        pizzeria_.add_ingredient(Ingredient(name, price, category));
        cout << "Продукт додано" << endl;
    }


    void edit_ingredient() {
        pizzeria_.show_ingredients();
        int number = ask_number("Номер продукту для зміни", pizzeria_.get_ingredient_count());
        if (number != 0) {
            cout << "Нова назва: ";
            string name = Input::read_text();
            cout << "Нова ціна: ";
            pizzeria_.edit_ingredient(number - 1, name, Input::read_double(0.01));
            cout << "Продукт змінено" << endl;
        }
    }

  
    void manage() {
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
            choice = Input::read_number(0, 6);
          
            try {
                if (choice == 1) {
                    add_pizza();
                }
                else if (choice == 2) {
                    pizzeria_.show_menu();
                    int number = ask_number("Номер піци для видалення", pizzeria_.get_pizza_count());
                    if (number != 0) {
                        pizzeria_.remove_pizza(number - 1);
                        cout << "Піцу видалено" << endl;
                    }
                }
                else if (choice == 3) {
                    edit_pizza();
                }
                else if (choice == 4) {
                    add_ingredient();
                }
                else if (choice == 5) {
                    pizzeria_.show_ingredients();
                    int number = ask_number("Номер продукту для видалення", pizzeria_.get_ingredient_count());
                    if (number != 0) {
                        pizzeria_.remove_ingredient(number - 1);
                        cout << "Продукт видалено" << endl;
                    }
                }
                else if (choice == 6) {
                    edit_ingredient();
                }
            }
            catch (const exception& error) {
                cout << "Помилка: " << error.what() << endl;
            }
            if (choice != 0) {
                pizzeria_.save_all();
            }
        }
    }

    void search() {
        pizzeria_.show_ingredients();
        int number = ask_number("Номер продукту", pizzeria_.get_ingredient_count());
        if (number != 0) {
            string name = pizzeria_.get_ingredient(number - 1).get_name();
            vector<Pizza*> found = pizzeria_.find_pizzas_with(name);
            if (found.empty()) {
                cout << "Піц з продуктом \"" << name << "\" немає" << endl;
            }
            else {
                cout << "Піци з продуктом \"" << name << "\":" << endl;
                Pizzeria::print_pizzas(found);
            }
        }
    }

public:
    void run() {
        if (pizzeria_.load_all() == false) {
            pizzeria_.fill_defaults();
            pizzeria_.save_all();
        }
        int choice = -1;
        while (choice != 0) {
            try {
                cout << endl << "===== ПІЦЕРІЯ =====" << endl;
                cout << "1. Меню піц" << endl;
                cout << "2. Продукти" << endl;
                cout << "3. Зробити замовлення" << endl;
                cout << "4. Керування меню" << endl;
                cout << "5. Пошук піци за складником" << endl;
                cout << "6. Сортувати меню за ціною" << endl;
                cout << "0. Вихід" << endl;
                cout << "Ваш вибір: ";
                choice = Input::read_number(0, 6);
                if (choice == 1) {
                    pizzeria_.show_menu();
                }
                else if (choice == 2) {
                    pizzeria_.show_ingredients();
                }
                else if (choice == 3) {
                    make_order();
                }
                else if (choice == 4) {
                    manage();
                }
                else if (choice == 5) {
                    search();
                }
                else if (choice == 6) {
                    pizzeria_.sort_by_price();
                    pizzeria_.show_menu();
                    pizzeria_.save_all();
                }
            }
            catch (const exception& error) {
                cout << "Помилка: " << error.what() << endl;
            }
        }
        pizzeria_.save_all();  
    }
};


int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
#endif
    App app;
    app.run();
}