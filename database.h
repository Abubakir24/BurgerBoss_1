#pragma once
// ============================================================
//  BurgerBoss — database.h
//  Bu faylda ma'lumotlar bazasi sinfi mavjud:
//   - Singleton pattern   : faqat bitta Database ob'ekti
//   - STL: vector         : MenuCollection ichida
//   - STL: list           : orders, bookings
//   - STL: deque          : reviews (SimpleStack)
//   - Assotsiativ: map    : priceCache, nameCache, categorySales
//   - Assotsiativ: set    : registeredPhones (takrorlanmasin)
//   - Assotsiativ: unordered_map : tezkor id qidirish
// ============================================================
#include "models.h"
#include <list>
#include <unordered_map>
#include <iostream>

class Database {
private:
    // --- Ma'lumot saqlash (STL konteynerlar) ---
    MenuCollection            menu;
    list<Order>               orders;          // STL: list
    list<Booking>             bookings;        // STL: list
    SimpleStack<Review>       reviews;         // Template sinf + deque
    map<string,int>           categorySales;   // Assotsiativ: map
    set<string>               registeredPhones;// Assotsiativ: set
    unordered_map<int,double> priceCache;      // Assotsiativ: unordered_map
    unordered_map<int,string> nameCache;       // Assotsiativ: unordered_map

    // Singleton — faqat bitta instance bo'lsin
    static Database* instance;
    Database() { seedMenu(); seedReviews(); }

    // ---------------------------------------------------
    // Menyu ma'lumotlarini to'ldirish
    // Polimorfizm: Burger*, Drink*, SideDish*, Dessert*
    //             hammasi MenuItem* sifatida saqlanadi
    // ---------------------------------------------------
    void seedMenu() {
        auto reg = [&](MenuItem* it) {
            priceCache[it->getId()] = it->getPrice();
            nameCache[it->getId()]  = it->getName();
            menu.addItem(it);
        };

        // BURGERLAR — class Burger : public MenuItem
        reg(new Burger(1,  "Classic Boss",       "Mol go'shti, chedder pishloq, salat, pomidor, maxsus sous",    45000, "mol",     650, true));
        reg(new Burger(2,  "Double Smash",        "2x mol go'shti patty, bekon, ched, karamelized piyoz",         65000, "mol",     820, false));
        reg(new Burger(3,  "Spicy Inferno",       "O'tkir jalapeno sous, mol go'shti, qovurilgan piyoz halqa",    48000, "mol",     700, true));
        reg(new Burger(4,  "Veggie Delight",      "Avokado, grilled sabzavot, pesto sous, briosh non",            38000, "sabzavot",420, false));
        reg(new Burger(5,  "BBQ Bacon King",      "BBQ sous, krtishli bekon, ched, karamelized piyoz, pickle",    58000, "mol",     750, true));
        reg(new Burger(6,  "Mushroom Swiss",      "Qo'ziqorin, shveysariya pishloq, truffle mayo, mol go'shti",  55000, "mol",     680, false));
        reg(new Burger(7,  "Texas Smash",         "Ikki qatlam smash patty, texas sous, jalapeno, ched pishloq", 70000, "mol",     900, true));
        reg(new Burger(8,  "Avocado Boss",        "Yangi avokado, mol go'shti, mozzarella, chipotle sous",        60000, "mol",     720, false));
        reg(new Burger(9,  "Truffle Burger",      "Truffle yog'i, mol go'shti, parmesan, karamelized piyoz",     80000, "mol",     780, false));
        reg(new Burger(10, "Korean Burger",       "Gochujang sous, kimchi, mol go'shti, sesam urug'i",            62000, "mol",     710, false));
        reg(new Burger(11, "Breakfast Burger",    "Tuxum, bekon, ched, mol go'shti, ingliz muffin",               50000, "mol",     760, false));
        reg(new Burger(12, "Mini Boss (4x)",      "4 ta kichik burger, 4 xil sous bilan, do'stlar uchun",         75000, "mol",     600, true));
        reg(new Burger(13, "Wagyu Boss",          "Premium wagyu mol go'shti, truffle pishloq, caramelized piyoz",120000,"mol",    850, true));
        reg(new Burger(14, "BBQ Smoked",          "Dudlangan mol go'shti, BBQ sous, crispy bekon, onion straws",  68000, "mol",     800, false));
        reg(new Burger(15, "Bacon Crispy",        "3 ta bekon, mol go'shti, ranch sous, pickled jalapeno",        52000, "mol",     730, false));

        // TOVUQ — class Burger : public MenuItem (tovuq turi)
        reg(new Burger(16, "Crispy Chicken",     "Crispy tovuq fileti, ranch sous, karam, pomidor",               42000, "tovuq",  560, true));
        reg(new Burger(17, "Spicy Chicken",      "Nashville hot sous, crispy tovuq, pickle, butter toast",        46000, "tovuq",  590, true));
        reg(new Burger(18, "Grilled Chicken",    "Grilled tovuq, avokado, pesto, briosh non",                     44000, "tovuq",  510, false));
        reg(new Burger(19, "Hot Honey Chicken",  "Hot honey glaze, crispy tovuq, pickled cucumber, briosh",       50000, "tovuq",  620, true));
        reg(new Burger(20, "Teriyaki Chicken",   "Teriyaki sous, grilled tovuq, pineapple salsa, sesam non",      47000, "tovuq",  580, false));
        reg(new Burger(21, "Buffalo Wings (8)",  "8 ta buffalo wings, blue cheese sous, ranch, selery",           52000, "tovuq",  640, true));
        reg(new Burger(22, "Chicken Bucket",     "8 ta mixed pieces: legs, wings, breast, thigh",                 95000, "tovuq",  980, true));

        // YON TAOMLAR — class SideDish : public MenuItem
        reg(new SideDish(23, "Boss Combo",         "Burger + kartoshka fri + ichimlik",          75000, false, true));
        reg(new SideDish(24, "Onion Rings",        "Crispy piyoz halqalari, chipotle sous",      22000, true,  false));
        reg(new SideDish(25, "Waffle Fries",       "Waffle kartoshka fri, ched sous",            24000, true,  true));
        reg(new SideDish(26, "Sweet Potato Fries", "Shirin kartoshka fri, sriracha mayo",        26000, true,  false));
        reg(new SideDish(27, "Mac & Cheese",       "Kremli mac and cheese, breadcrumb topping",  30000, true,  false));
        reg(new SideDish(28, "Loaded Fries",       "Fries, ched sous, jalapeno, bekon, cream",   35000, false, true));
        reg(new SideDish(29, "Guacamole & Chips",  "Yangi guacamole, tortilla chips",            28000, true,  false));
        reg(new SideDish(30, "Cheese Sticks",      "6 ta mozzarella stick, marinara sous",       28000, true,  false));

        // ICHIMLIKLAR — class Drink : public MenuItem
        reg(new Drink(31, "Milkshake Shokolad", "Belgiyscha shokolad, yangi sut, premium icecream", 22000, 400, true,  true));
        reg(new Drink(32, "Milkshake Vanil",    "Madagaskar vanilla, yangi sut, whipped cream",     22000, 400, true,  false));
        reg(new Drink(33, "Fresh Orange Juice", "Yangi siqilgan apelsin sharbati",                  18000, 300, false, false));
        reg(new Drink(34, "Lemonade Boss",      "Uy limonadi, limon, nanachi, qand, muz",           18000, 400, true,  true));
        reg(new Drink(35, "Iced Coffee",        "Cold brew kofe, sut, caramel va vanil sharbati",   24000, 350, true,  false));
        reg(new Drink(36, "Berry Smoothie",     "Qulupnay, chernichka, yogurt, asal",               22000, 350, true,  false));
        reg(new Drink(37, "Cola 0.5L",          "Sovuq Coca-Cola, muz va limon bilan",              12000, 500, true,  false));
        reg(new Drink(38, "Mineral Water",      "Sovuq mineral suv 0.5L, gazli yoki gazsiz",         8000, 500, true,  false));

        // DESERTLAR — class Dessert : public MenuItem
        reg(new Dessert(39, "Brownie Boss",    "Issiq shokolad brownie, vanilla icecream, caramel sous", 28000, true,  true));
        reg(new Dessert(40, "Cheesecake",      "Nyu-York usulida cheesecake, strawberry topping",        30000, false, false));
        reg(new Dessert(41, "Waffles",         "Belgiyscha waffle, fresh strawberry, maple syrup",       32000, false, true));
        reg(new Dessert(42, "Churros (5 ta)",  "5 ta churros, shokolad va dulce de leche sous",          22000, false, false));
        reg(new Dessert(43, "Molten Cake",     "Issiq shokolad keki, icecream bilan, ichidan oqadi",     35000, true,  false));
        reg(new Dessert(44, "Ice Cream Sundae","3 ta icecream, hot fudge, whipped cream, cherry",        26000, true,  false));

        // Kategoriya bo'yicha boshlang'ich qiymat
        categorySales["burger"]   = 0;
        categorySales["tovuq"]    = 0;
        categorySales["yon"]      = 0;
        categorySales["ichimlik"] = 0;
        categorySales["dessert"]  = 0;
    }

    void seedReviews() {
        reviews.push(Review("Jasur T.",   5, "Toshkentdagi eng zo'r burger! Har kelganimda ovorman.",        "10.05.2026"));
        reviews.push(Review("Malika R.",  5, "Xizmat a'lo, toza va qulay muhit. Albatta qayta kelaman!",     "08.05.2026"));
        reviews.push(Review("Eldor E.",   4, "Spicy Inferno rostdan ham o'tkir ekan, maza qildi!",           "05.04.2026"));
        reviews.push(Review("Ahror A.",  5, "Crispy Chicken hayotimda yeganim eng mazzali tovuq burger!",   "02.04.2026"));
    }

public:
    // Singleton — faqat bitta instance
    static Database* getInstance() {
        if (!instance) instance = new Database();
        return instance;
    }

    // ---------------------------------------------------
    // MENYU
    // ---------------------------------------------------
    string getMenuJSON(const string& cat = "barchasi") {
        auto items = menu.filterByCat(cat);
        ostringstream o;
        o << "[";
        for (size_t i = 0; i < items.size(); i++) {
            if (i) o << ",";
            o << items[i]->toJSON();
        }
        o << "]";
        return o.str();
    }

    int getMenuSize() const { return menu.size(); }

    // ---------------------------------------------------
    // BUYURTMALAR — list<Order> (STL list)
    // ---------------------------------------------------
    string addOrder(const string& customer,
                    const map<int,int>& items)
    {
        map<int,double> prices;
        map<int,string> names;
        for (auto& [id, qty] : items) {
            if (priceCache.count(id)) prices[id] = priceCache[id];
            if (nameCache.count(id))  names[id]  = nameCache[id];
            // Kategoriya statistikasi yangilash (map<string,int>)
            // nameCache orqali kategoriyani aniqlash kerak — soddalashtirildi
        }
        orders.push_front(Order(customer, items, prices, names, getCurrentDate()));

        // Template findMax — eng qimmat mahsulotni topish
        vector<double> orderPrices;
        for (auto& [id, qty] : items)
            if (prices.count(id)) orderPrices.push_back(prices[id] * qty);
        if (!orderPrices.empty()) {
            double maxP = findMax(orderPrices);
            (void)maxP; // real loyihada log yoziladi
        }

        return orders.front().toJSON();
    }

    string getOrdersJSON() {
        ostringstream o;
        o << "[";
        bool first = true;
        for (auto& ord : orders) {
            if (!first) o << ",";
            o << ord.toJSON();
            first = false;
        }
        o << "]";
        return o.str();
    }

    int getOrdersCount() const { return (int)orders.size(); }

    // ---------------------------------------------------
    // BAND QILISHLAR — list<Booking> (STL list)
    // set<string> registeredPhones — takrorlanmasin
    // ---------------------------------------------------
    string addBooking(const string& name, const string& phone,
                      const string& date, const string& time,
                      int guests,         const string& wish)
    {
        registeredPhones.insert(phone); // set: avtomatik takrorlanmasin
        bookings.push_front(Booking(name, phone, date, time, guests, wish));
        return bookings.front().toJSON();
    }

    string getBookingsJSON() {
        ostringstream o;
        o << "[";
        bool first = true;
        for (auto& b : bookings) {
            if (!first) o << ",";
            o << b.toJSON();
            first = false;
        }
        o << "]";
        return o.str();
    }

    int getBookingsCount() const { return (int)bookings.size(); }

    // ---------------------------------------------------
    // IZOHLAR — SimpleStack<Review> (template sinf + deque)
    // ---------------------------------------------------
    void addReview(const string& name, int stars,
                   const string& text, const string& date)
    {
        reviews.push(Review(name, stars, text, date));
    }

    string getReviewsJSON() {
        ostringstream o;
        o << "[";
        bool first = true;
        for (auto& r : reviews.all()) {
            if (!first) o << ",";
            o << r.toJSON();
            first = false;
        }
        o << "]";
        return o.str();
    }

    // ---------------------------------------------------
    // STATISTIKA — map, set, unordered_map
    // ---------------------------------------------------
    string getStatsJSON() {
        ostringstream o;
        o << "{"
          << "\"totalOrders\":"    << orders.size()    << ","
          << "\"totalBookings\":"  << bookings.size()  << ","
          << "\"totalReviews\":"   << reviews.size()   << ","
          << "\"menuItems\":"      << menu.size()      << ","
          << "\"uniquePhones\":"   << registeredPhones.size() << ","
          << "\"categories\":{"
          << "\"burger\":"         << categorySales["burger"]   << ","
          << "\"tovuq\":"          << categorySales["tovuq"]    << ","
          << "\"yon\":"            << categorySales["yon"]      << ","
          << "\"ichimlik\":"       << categorySales["ichimlik"] << ","
          << "\"dessert\":"        << categorySales["dessert"]
          << "}"
          << "}";
        return o.str();
    }

    // ---------------------------------------------------
    // YORDAMCHI
    // ---------------------------------------------------
    string getCurrentDate() const {
        time_t now = time(nullptr);
        struct tm* t = localtime(&now);
        char buf[32];
        strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", t);
        return string(buf);
    }

    ~Database() {}
};

Database* Database::instance = nullptr;