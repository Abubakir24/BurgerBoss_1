// ============================================================
//  BurgerBoss — main.cpp
//  Visual Studio 2022/2026 Console Application
//
//  Ishga tushirish:
//    1. Bu loyihani Visual Studio da oching
//    2. Ctrl+F5 (debug'siz ishga tushirish)
//    3. Brauzerda burgerboss.html ni oching
//
//  Kerakli sozlama:
//    Project Properties -> Linker -> Input ->
//    Additional Dependencies: ws2_32.lib  qo'shing
//    (yoki #pragma comment bor — avtomatik ulanganligi)
// ============================================================
#include <iostream>
#include <string>
#include "server.h"

using namespace std;

// ============================================================
// API endpointlarni konsolga chiqarish
// ============================================================
void printBanner() {
    cout << "\n";
    cout << "  ==========================================\n";
    cout << "   !!  BurgerBoss C++ Backend Server  !!\n";
    cout << "  ==========================================\n\n";
    cout << "  C++ OOP Tushunchalari:\n";
    cout << "    Abstrakt sinf    : MenuItem\n";
    cout << "    Merosxo'rlik     : Burger, Drink, SideDish, Dessert\n";
    cout << "    Polimorfizm      : MenuCollection (vector<MenuItem*>)\n";
    cout << "    Virtual funksiya : getType(), getDiscount(), toJSON()\n";
    cout << "    Inkapsulyatsiya  : Order, Booking (private fields)\n";
    cout << "    Template funksiya: findMax<T>, findMin<T>\n";
    cout << "    Template sinf    : SimpleStack<T>\n";
    cout << "    STL: vector      : MenuCollection.items\n";
    cout << "    STL: list        : orders, bookings\n";
    cout << "    STL: deque       : SimpleStack<Review>\n";
    cout << "    Assotsiativ: map : priceCache, categorySales\n";
    cout << "    Assotsiativ: set : registeredPhones\n";
    cout << "    unordered_map    : priceCache (tezkor qidirish)\n";
    cout << "    Singleton        : Database::getInstance()\n\n";
    cout << "  ==========================================\n\n";
    cout << "  Server manzil: http://localhost:8080\n\n";
    cout << "  API Endpointlar:\n";
    cout << "    GET  /api/menu              -- Barcha menyu\n";
    cout << "    GET  /api/menu?cat=burger   -- Kategoriya bo'yicha\n";
    cout << "    GET  /api/orders            -- Barcha buyurtmalar\n";
    cout << "    POST /api/orders            -- Yangi buyurtma\n";
    cout << "    GET  /api/bookings          -- Barcha bronlar\n";
    cout << "    POST /api/bookings          -- Yangi bron\n";
    cout << "    GET  /api/reviews           -- Barcha izohlar\n";
    cout << "    POST /api/reviews           -- Yangi izoh\n";
    cout << "    GET  /api/stats             -- Statistika\n\n";
    cout << "  Menyu mahsulotlari: " << Database::getInstance()->getMenuSize() << " ta\n\n";
    cout << "  To'xtatish uchun: Ctrl+C\n";
    cout << "  ==========================================\n\n";
}

int main() {
    // Konsol o'zbek belgisini qo'llab-quvvatlash
    SetConsoleOutputCP(65001);

    printBanner();

    // HTTP Server yaratish va ishga tushirish
    HttpServer server(8080);

    if (!server.start()) {
        cerr << "\n[XATO] Server ishga tushmadi!\n";
        cerr << "  - 8080 port band emasligini tekshiring\n";
        cerr << "  - ws2_32.lib bog'liq ekanligini tekshiring\n";
        cerr << "\nDavom etish uchun Enter bosing...\n";
        cin.get();
        return 1;
    }

    cout << "[OK]  Server tayyor. burgerboss.html ni brauzerda oching.\n\n";

    // Cheksiz tsikl — so'rovlarni qabul qilish
    server.run();

    return 0;
}
