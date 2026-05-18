# BurgerBoss — C++ Backend + HTML Frontend

## Loyiha tuzilmasi

```
BurgerBoss/
├── BurgerBoss.vcxproj     ← Visual Studio loyiha fayli
├── backend/
│   ├── main.cpp           ← Kirish nuqtasi (server ishga tushadi)
│   ├── models.h           ← OOP sinflar (abstrakt, meros, polimorfizm)
│   ├── database.h         ← Ma'lumotlar bazasi (STL, Singleton)
│   └── server.h           ← HTTP server (WinSock2)
└── frontend/
    └── burgerboss.html    ← To'liq HTML/CSS/JS frontend
```

---

## Visual Studio 2022/2026 da ochish

### Usul 1 — .vcxproj faylini ochish (tavsiya etiladi)
1. `BurgerBoss.vcxproj` faylini ikki marta bosing
2. Visual Studio avtomatik ochadi
3. `Ctrl+F5` — ishga tushiring

### Usul 2 — Yangi loyiha yaratish
1. `File → New → Project`
2. `Console App (C++)` tanlang
3. Nom: `BurgerBoss`
4. `backend/` papkasidagi barcha fayllarni loyiha papkasiga ko'chiring
5. Visual Studio da `Source Files` ga `main.cpp` qo'shing
6. `Header Files` ga `models.h`, `database.h`, `server.h` qo'shing

---

## Kerakli sozlamalar

### ws2_32.lib bog'lash (WinSock2)
`#pragma comment(lib, "ws2_32.lib")` kodi `server.h` da allaqachon bor.
Agar ishlamasa:
```
Project Properties
  → Linker → Input
  → Additional Dependencies
  → ws2_32.lib qo'shing
```

### C++17 standarti
```
Project Properties
  → C/C++ → Language
  → C++ Language Standard → ISO C++17 (/std:c++17)
```

---

## Ishga tushirish tartibi

```
1. Visual Studio da  Ctrl+F5  bosing
   → Konsol oynasi ochiladi
   → "Server tayyor. burgerboss.html ni brauzerda oching." xabari keladi

2. burgerboss.html faylini brauzerda oching
   → Chrome, Edge, Firefox ishlaydi

3. Natija:
   → Frontend C++ backend dan ma'lumot oladi
   → Agar backend offline bo'lsa — HTML o'z ma'lumotlari bilan ishlaydi
```

---

## API Endpointlar (C++ server.h)

| Method | URL                     | Tavsif                        |
|--------|-------------------------|-------------------------------|
| GET    | /api/menu               | Barcha menyu (vector<MenuItem*>) |
| GET    | /api/menu?cat=burger    | Kategoriya bo'yicha filtrlash |
| POST   | /api/orders             | Yangi buyurtma (list<Order>)  |
| GET    | /api/orders             | Barcha buyurtmalar            |
| POST   | /api/bookings           | Joy band qilish (list<Booking>) |
| GET    | /api/bookings           | Barcha bronlar                |
| POST   | /api/reviews            | Yangi izoh (SimpleStack<Review>) |
| GET    | /api/reviews            | Barcha izohlar                |
| GET    | /api/stats              | Statistika (map, set, size()) |

---

## OOP Tushunchalar Jadvali

| Tushuncha         | Fayl         | Sinf / Funksiya                           |
|-------------------|--------------|-------------------------------------------|
| Abstrakt sinf     | models.h     | `MenuItem` — `getType()=0`                |
| Merosxo'rlik      | models.h     | `Burger`, `Drink`, `SideDish`, `Dessert`  |
| Polimorfizm       | models.h     | `MenuCollection` — `vector<MenuItem*>`    |
| Virtual funksiya  | models.h     | `getType()`, `getDiscount()`, `toJSON()`  |
| Inkapsulyatsiya   | models.h     | `Order`, `Booking` — barcha maydon private |
| Template funksiya | models.h     | `findMax<T>()`, `findMin<T>()`            |
| Template sinf     | models.h     | `SimpleStack<T>` (deque asosida)          |
| STL vector        | database.h   | `MenuCollection::items`                   |
| STL list          | database.h   | `orders`, `bookings`                      |
| STL deque         | models.h     | `SimpleStack<T>::data`                    |
| Assotsiativ map   | database.h   | `priceCache`, `categorySales`             |
| Assotsiativ set   | database.h   | `registeredPhones`                        |
| unordered_map     | database.h   | `priceCache`, `nameCache`                 |
| Singleton         | database.h   | `Database::getInstance()`                 |
| GUI / Frontend    | burgerboss.html | HTML/CSS/JS interfeys               |
| Chart grafik      | burgerboss.html | Chart.js: Pie, Bar, Doughnut        |
| Ko'p forma aloqa  | burgerboss.html | menyu→buyurtma→statistika→izohlar   |
