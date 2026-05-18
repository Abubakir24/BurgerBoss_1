#pragma once
// ============================================================
//  BurgerBoss — models.h
//  Bu faylda barcha OOP tushunchalar mavjud:
//   - Abstrakt sinf      : MenuItem
//   - Merosxo'rlik       : Burger, Drink, SideDish, Dessert
//   - Polimorfizm        : MenuCollection (vector<MenuItem*>)
//   - Virtual funksiya   : getType(), getDiscount(), toJSON()
//   - Template funksiya  : findMax<T>, findMin<T>
//   - Template sinf      : SimpleStack<T>
//   - STL konteynerlar   : vector, map, deque, list
// ============================================================
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <deque>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <ctime>
using namespace std;

// ============================================================
// ABSTRAKT SINF — MenuItem
// getType() = 0  =>  bu sinf to'g'ridan ob'ekt yaratib bo'lmaydi
// ============================================================
class MenuItem {
protected:
    int    id;
    string name;
    string description;
    double price;
    string category;
    bool   isPopular;

public:
    MenuItem(int id_, string name_, string desc_,
             double price_, string cat_, bool pop_ = false)
        : id(id_), name(name_), description(desc_),
          price(price_), category(cat_), isPopular(pop_) {}

    virtual ~MenuItem() {}

    // --- Getterlar (Inkapsulyatsiya: private/protected maydonlar) ---
    int    getId()          const { return id; }
    string getName()        const { return name; }
    string getDescription() const { return description; }
    double getPrice()       const { return price; }
    string getCategory()    const { return category; }
    bool   getIsPopular()   const { return isPopular; }

    // --- ABSTRAKT virtual funksiya (sof virtual) ---
    virtual string getType()     const = 0;

    // --- VIRTUAL funksiya (override qilinishi mumkin) ---
    virtual double getDiscount() const { return 0.0; }

    // --- VIRTUAL JSON chiqarish ---
    virtual string toJSON() const {
        ostringstream o;
        o << "{"
          << "\"id\":"      << id      << ","
          << "\"name\":\""  << escapeJson(name)        << "\","
          << "\"desc\":\""  << escapeJson(description) << "\","
          << "\"price\":"   << (int)price << ","
          << "\"cat\":\""   << category   << "\","
          << "\"popular\":" << (isPopular ? "true" : "false") << ","
          << "\"type\":\""  << getType()  << "\""
          << "}";
        return o.str();
    }

    // JSON uchun maxsus belgilarni tozalash
    static string escapeJson(const string& s) {
        string r;
        for (char c : s) {
            if      (c == '"')  r += "\\\"";
            else if (c == '\\') r += "\\\\";
            else if (c == '\n') r += "\\n";
            else                r += c;
        }
        return r;
    }
};

// ============================================================
// MEROSXO'RLIK — Burger : public MenuItem
// getDiscount() override — 5% chegirma
// ============================================================
class Burger : public MenuItem {
private:
    string meatType;
    int    calories;
public:
    Burger(int id_, string name_, string desc_, double price_,
           string meat_, int cal_, bool pop_ = false)
        : MenuItem(id_, name_, desc_, price_, "burger", pop_),
          meatType(meat_), calories(cal_) {}

    string getType()     const override { return "Burger"; }
    double getDiscount() const override { return price * 0.05; }
    string getMeat()     const { return meatType; }
    int    getCalories() const { return calories; }

    string toJSON() const override {
        ostringstream o;
        o << "{"
          << "\"id\":"       << id    << ","
          << "\"name\":\""   << escapeJson(name)        << "\","
          << "\"desc\":\""   << escapeJson(description) << "\","
          << "\"price\":"    << (int)price << ","
          << "\"cat\":\""    << category   << "\","
          << "\"popular\":"  << (isPopular ? "true" : "false") << ","
          << "\"type\":\""   << getType()  << "\","
          << "\"meat\":\""   << meatType   << "\","
          << "\"calories\":" << calories
          << "}";
        return o.str();
    }
};

// ============================================================
// MEROSXO'RLIK — Drink : public MenuItem
// ============================================================
class Drink : public MenuItem {
private:
    int  volumeMl;
    bool isCold;
public:
    Drink(int id_, string name_, string desc_, double price_,
          int vol_, bool cold_, bool pop_ = false)
        : MenuItem(id_, name_, desc_, price_, "ichimlik", pop_),
          volumeMl(vol_), isCold(cold_) {}

    string getType()     const override { return "Drink"; }
    double getDiscount() const override { return 0.0; }
    int    getVolume()   const { return volumeMl; }
    bool   getCold()     const { return isCold; }
};

// ============================================================
// MEROSXO'RLIK — SideDish : public MenuItem
// ============================================================
class SideDish : public MenuItem {
private:
    bool isVegetarian;
public:
    SideDish(int id_, string name_, string desc_, double price_,
             bool veg_, bool pop_ = false)
        : MenuItem(id_, name_, desc_, price_, "yon", veg_),
          isVegetarian(veg_) {}

    string getType()   const override { return "SideDish"; }
    bool   isVeg()     const { return isVegetarian; }
};

// ============================================================
// MEROSXO'RLIK — Dessert : public MenuItem
// ============================================================
class Dessert : public MenuItem {
private:
    bool hasIceCream;
public:
    Dessert(int id_, string name_, string desc_, double price_,
            bool ice_, bool pop_ = false)
        : MenuItem(id_, name_, desc_, price_, "dessert", pop_),
          hasIceCream(ice_) {}

    string getType()      const override { return "Dessert"; }
    double getDiscount()  const override { return price * 0.03; }
    bool   hasIce()       const { return hasIceCream; }
};

// ============================================================
// POLIMORFIZM — MenuCollection
// vector<MenuItem*> — turli kichik sinflar bir joyda
// getType() har birida BOSHQACHA natija qaytaradi => polimorfizm
// ============================================================
class MenuCollection {
private:
    vector<MenuItem*> items;  // STL: vector

public:
    void addItem(MenuItem* item) { items.push_back(item); }

    // Polimorfik ko'rish — getType() virtual bo'lgani uchun
    // har bir item o'zining toJSON() ni chaqiradi
    vector<string> getAllJSON() const {
        vector<string> res;
        for (auto* it : items)
            res.push_back(it->toJSON());   // <-- polimorfizm shu yerda
        return res;
    }

    vector<MenuItem*> filterByCat(const string& cat) const {
        if (cat == "barchasi") return items;
        vector<MenuItem*> r;
        for (auto* it : items)
            if (it->getCategory() == cat) r.push_back(it);
        return r;
    }

    int size() const { return (int)items.size(); }

    ~MenuCollection() {
        for (auto* it : items) delete it;
    }
};

// ============================================================
// TEMPLATE FUNKSIYA — umumiy max/min
// ============================================================
template<typename T>
T findMax(const vector<T>& v) {
    if (v.empty()) throw runtime_error("Bo'sh vector");
    return *max_element(v.begin(), v.end());
}

template<typename T>
T findMin(const vector<T>& v) {
    if (v.empty()) throw runtime_error("Bo'sh vector");
    return *min_element(v.begin(), v.end());
}

// ============================================================
// TEMPLATE SINF — SimpleStack<T>  (deque asosida)
// ============================================================
template<typename T>
class SimpleStack {
private:
    deque<T> data;   // STL: deque
    size_t   maxSz;
public:
    explicit SimpleStack(size_t max = 200) : maxSz(max) {}

    void push(const T& val) {
        if (data.size() >= maxSz) data.pop_back();
        data.push_front(val);
    }
    T    top()   const { if (data.empty()) throw runtime_error("Stack bo'sh"); return data.front(); }
    void pop()         { if (!data.empty()) data.pop_front(); }
    bool empty() const { return data.empty(); }
    int  size()  const { return (int)data.size(); }

    // Barcha elementlarni iterator bilan ko'rish
    const deque<T>& all() const { return data; }
};

// ============================================================
// INKAPSULYATSIYA — Order sinfi
// Barcha maydonlar private, faqat getter/setter orqali kirish
// ============================================================
class Order {
private:
    static int counter;
    int              orderId;
    string           customerName;
    map<int,int>     cartItems;   // STL: map (itemId -> qty)
    map<int,double>  cartPrices;  // STL: map (itemId -> price)
    map<int,string>  cartNames;   // STL: map (itemId -> name)
    double           totalAmount;
    string           status;
    string           orderDate;

public:
    Order() : orderId(0), totalAmount(0) {}

    Order(const string& name,
          const map<int,int>& items,
          const map<int,double>& prices,
          const map<int,string>& names,
          const string& date)
        : orderId(++counter), customerName(name),
          cartItems(items), cartPrices(prices), cartNames(names),
          totalAmount(0.0), status("cooking"), orderDate(date)
    {
        for (auto& [id, qty] : cartItems) {
            auto it = cartPrices.find(id);
            if (it != cartPrices.end())
                totalAmount += it->second * qty;
        }
    }

    // --- Getterlar ---
    int    getId()      const { return orderId; }
    string getName()    const { return customerName; }
    string getStatus()  const { return status; }
    double getTotal()   const { return totalAmount; }
    string getDate()    const { return orderDate; }

    void setStatus(const string& s) { status = s; }

    string toJSON() const {
        ostringstream o;
        o << "{\"id\":\"#BB-" << orderId << "\","
          << "\"customer\":\"" << MenuItem::escapeJson(customerName) << "\","
          << "\"total\":"      << (int)totalAmount << ","
          << "\"status\":\""   << status << "\","
          << "\"date\":\""     << orderDate << "\","
          << "\"items\":[";
        bool first = true;
        for (auto& [id, qty] : cartItems) {
            if (!first) o << ",";
            double pr = cartPrices.count(id) ? cartPrices.at(id) : 0;
            string nm = cartNames.count(id)  ? cartNames.at(id)  : "";
            o << "{\"id\":" << id
              << ",\"name\":\"" << MenuItem::escapeJson(nm) << "\""
              << ",\"qty\":"  << qty
              << ",\"price\":" << (int)pr << "}";
            first = false;
        }
        o << "]}";
        return o.str();
    }
};
int Order::counter = 0;

// ============================================================
// INKAPSULYATSIYA — Booking sinfi
// ============================================================
class Booking {
private:
    static int counter;
    int    bookingId;
    string guestName;
    string phone;
    string date;
    string time;
    int    guests;
    string wish;

public:
    Booking() : bookingId(0), guests(0) {}

    Booking(const string& name_, const string& ph_,
            const string& d_,   const string& t_,
            int g_,             const string& w_)
        : bookingId(++counter), guestName(name_), phone(ph_),
          date(d_), time(t_), guests(g_), wish(w_) {}

    string getId()   const { return "#BK-" + to_string(bookingId); }
    string getName() const { return guestName; }
    string getPhone()const { return phone; }

    string toJSON() const {
        ostringstream o;
        o << "{"
          << "\"id\":\""     << getId()  << "\","
          << "\"name\":\""   << MenuItem::escapeJson(guestName) << "\","
          << "\"phone\":\""  << phone    << "\","
          << "\"date\":\""   << date     << "\","
          << "\"time\":\""   << time     << "\","
          << "\"guests\":"   << guests   << ","
          << "\"wish\":\""   << MenuItem::escapeJson(wish) << "\""
          << "}";
        return o.str();
    }
};
int Booking::counter = 0;

// ============================================================
// Review sinfi
// ============================================================
class Review {
public:
    string name, text, date;
    int    stars;

    Review(const string& n, int s, const string& t, const string& d)
        : name(n), stars(s), text(t), date(d) {}

    string toJSON() const {
        ostringstream o;
        o << "{"
          << "\"name\":\""  << MenuItem::escapeJson(name) << "\","
          << "\"stars\":"   << stars << ","
          << "\"text\":\""  << MenuItem::escapeJson(text) << "\","
          << "\"date\":\""  << date << "\""
          << "}";
        return o.str();
    }
};
