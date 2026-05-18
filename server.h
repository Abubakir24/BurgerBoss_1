#pragma once
// ============================================================
//  BurgerBoss — server.h
//  HTTP server — Visual Studio / Windows uchun (WinSock2)
//  CORS yoqilgan: HTML sahifa to'g'ridan so'rov yuboradi
// ============================================================
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

#include <string>
#include <sstream>
#include <map>
#include <functional>
#include "database.h"

using namespace std;

// ============================================================
// YORDAMCHI: JSON body dan bitta qiymat olish
// ============================================================
static string jsonGet(const string& body, const string& key) {
    string search = "\"" + key + "\":";
    size_t pos = body.find(search);
    if (pos == string::npos) return "";
    pos += search.size();
    // Satr qiymati
    if (pos < body.size() && body[pos] == '"') {
        size_t end = body.find('"', pos + 1);
        if (end == string::npos) return "";
        return body.substr(pos + 1, end - pos - 1);
    }
    // Raqamli qiymat
    size_t end = body.find_first_of(",}\n", pos);
    string val = body.substr(pos, end - pos);
    // Bo'sh joylarni olib tashlash
    while (!val.empty() && (val.front()==' '||val.front()=='\t')) val.erase(0,1);
    while (!val.empty() && (val.back()==' ' ||val.back()=='\t'))  val.pop_back();
    return val;
}

// ============================================================
// YORDAMCHI: JSON array dan itemlarni o'qish
// [ {"id":1,"qty":2}, {"id":3,"qty":1} ]
// ============================================================
static map<int,int> parseItemsArray(const string& body) {
    map<int,int> res;
    size_t pos = body.find("\"items\":");
    if (pos == string::npos) return res;
    pos = body.find('[', pos);
    if (pos == string::npos) return res;
    size_t end = body.find(']', pos);
    if (end == string::npos) return res;
    string arr = body.substr(pos+1, end-pos-1);

    size_t p = 0;
    while (p < arr.size()) {
        size_t os = arr.find('{', p);
        if (os == string::npos) break;
        size_t oe = arr.find('}', os);
        if (oe == string::npos) break;
        string obj = arr.substr(os, oe-os+1);

        string sid = jsonGet(obj, "id");
        string sqt = jsonGet(obj, "qty");
        if (!sid.empty() && !sqt.empty()) {
            try { res[stoi(sid)] = stoi(sqt); } catch(...) {}
        }
        p = oe + 1;
    }
    return res;
}

// ============================================================
// HTTP SERVER sinfi
// ============================================================
class HttpServer {
private:
    SOCKET   serverSock = INVALID_SOCKET;
    int      port;
    Database* db;
    bool     running = false;

    // --------------------------------------------------------
    // HTTP javob yaratish
    // --------------------------------------------------------
    string makeResp(int code, const string& body,
                    const string& ctype = "application/json") const {
        string status;
        if      (code == 200) status = "200 OK";
        else if (code == 201) status = "201 Created";
        else if (code == 204) status = "204 No Content";
        else                  status = "400 Bad Request";

        ostringstream h;
        h << "HTTP/1.1 " << status << "\r\n"
          << "Content-Type: "  << ctype << "; charset=utf-8\r\n"
          << "Access-Control-Allow-Origin: *\r\n"
          << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
          << "Access-Control-Allow-Headers: Content-Type\r\n"
          << "Connection: close\r\n"
          << "Content-Length: " << body.size() << "\r\n"
          << "\r\n" << body;
        return h.str();
    }

    // --------------------------------------------------------
    // So'rovdan: method, path, body ajratish
    // --------------------------------------------------------
    string parseMethod(const string& r) const {
        size_t p = r.find(' ');
        return (p != string::npos) ? r.substr(0, p) : "";
    }
    string parsePath(const string& r) const {
        size_t s = r.find(' ');
        if (s == string::npos) return "";
        size_t e = r.find(' ', s+1);
        string full = r.substr(s+1, e - s - 1);
        // Query string bo'lmagan qismni qaytarish
        size_t q = full.find('?');
        return (q != string::npos) ? full.substr(0, q) : full;
    }
    string parseQuery(const string& r, const string& key) const {
        size_t s = r.find(' ');
        if (s == string::npos) return "";
        size_t e = r.find(' ', s+1);
        string full = r.substr(s+1, e - s - 1);
        size_t q = full.find('?' + key + "=");
        if (q == string::npos) {
            q = full.find('?' + key + "=");
            string search = key + "=";
            q = full.find(search);
            if (q == string::npos) return "";
            q += search.size();
        } else {
            q += key.size() + 2;
        }
        // Key ni qidirish
        string search = key + "=";
        size_t pos = full.find(search);
        if (pos == string::npos) return "";
        pos += search.size();
        size_t end2 = full.find('&', pos);
        return (end2 != string::npos) ? full.substr(pos, end2-pos) : full.substr(pos);
    }
    string parseBody(const string& r) const {
        size_t pos = r.find("\r\n\r\n");
        return (pos != string::npos) ? r.substr(pos + 4) : "";
    }

    // --------------------------------------------------------
    // Asosiy routing
    // --------------------------------------------------------
    string handleRequest(const string& raw) {
        string method = parseMethod(raw);
        string path   = parsePath(raw);
        string body   = parseBody(raw);

        // CORS preflight
        if (method == "OPTIONS") return makeResp(204, "");

        // ---------- GET /api/menu ----------
        if (method == "GET" && path == "/api/menu") {
            string cat = parseQuery(raw, "cat");
            if (cat.empty()) cat = "barchasi";
            return makeResp(200, db->getMenuJSON(cat));
        }

        // ---------- GET /api/orders ----------
        if (method == "GET" && path == "/api/orders")
            return makeResp(200, db->getOrdersJSON());

        // ---------- POST /api/orders ----------
        if (method == "POST" && path == "/api/orders") {
            string customer = jsonGet(body, "customer");
            if (customer.empty()) customer = "Mehmon";
            map<int,int> items = parseItemsArray(body);
            if (items.empty())
                return makeResp(400, "{\"error\":\"items bo'sh\"}");
            return makeResp(201, db->addOrder(customer, items));
        }

        // ---------- GET /api/bookings ----------
        if (method == "GET" && path == "/api/bookings")
            return makeResp(200, db->getBookingsJSON());

        // ---------- POST /api/bookings ----------
        if (method == "POST" && path == "/api/bookings") {
            string name   = jsonGet(body, "name");
            string phone  = jsonGet(body, "phone");
            string date   = jsonGet(body, "date");
            string time   = jsonGet(body, "time");
            string guests = jsonGet(body, "guests");
            string wish   = jsonGet(body, "wish");
            if (name.empty() || phone.empty())
                return makeResp(400, "{\"error\":\"name yoki phone yetishmaydi\"}");
            int g = guests.empty() ? 2 : stoi(guests);
            return makeResp(201, db->addBooking(name, phone, date, time, g, wish));
        }

        // ---------- GET /api/reviews ----------
        if (method == "GET" && path == "/api/reviews")
            return makeResp(200, db->getReviewsJSON());

        // ---------- POST /api/reviews ----------
        if (method == "POST" && path == "/api/reviews") {
            string name  = jsonGet(body, "name");
            string stars = jsonGet(body, "stars");
            string text  = jsonGet(body, "text");
            string date  = jsonGet(body, "date");
            if (name.empty() || text.empty())
                return makeResp(400, "{\"error\":\"name yoki text yetishmaydi\"}");
            int s = stars.empty() ? 5 : stoi(stars);
            if (date.empty()) date = db->getCurrentDate();
            db->addReview(name, s, text, date);
            return makeResp(201, "{\"ok\":true}");
        }

        // ---------- GET /api/stats ----------
        if (method == "GET" && path == "/api/stats")
            return makeResp(200, db->getStatsJSON());

        // ---------- 404 ----------
        return makeResp(400, "{\"error\":\"endpoint topilmadi\"}");
    }

public:
    explicit HttpServer(int p = 8080) : port(p) {
        db = Database::getInstance();
    }

    // --------------------------------------------------------
    // Serverni boshlash
    // --------------------------------------------------------
    bool start() {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
            cerr << "[ERR] WSAStartup muvaffaqiyatsiz!\n";
            return false;
        }

        serverSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSock == INVALID_SOCKET) {
            cerr << "[ERR] socket() muvaffaqiyatsiz: " << WSAGetLastError() << "\n";
            WSACleanup();
            return false;
        }

        // Port qayta ishlatish
        int opt = 1;
        setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR,
                   reinterpret_cast<const char*>(&opt), sizeof(opt));

        sockaddr_in addr{};
        addr.sin_family      = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port        = htons((u_short)port);

        if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
            cerr << "[ERR] bind() muvaffaqiyatsiz: " << WSAGetLastError() << "\n";
            closesocket(serverSock);
            WSACleanup();
            return false;
        }

        if (listen(serverSock, SOMAXCONN) == SOCKET_ERROR) {
            cerr << "[ERR] listen() muvaffaqiyatsiz!\n";
            closesocket(serverSock);
            WSACleanup();
            return false;
        }

        running = true;
        return true;
    }

    // --------------------------------------------------------
    // Asosiy tsikl — kelgan so'rovlarni qabul qilish
    // --------------------------------------------------------
    void run() {
        while (running) {
            sockaddr_in clientAddr{};
            int addrLen = sizeof(clientAddr);
            SOCKET client = accept(serverSock,
                                   reinterpret_cast<sockaddr*>(&clientAddr),
                                   &addrLen);
            if (client == INVALID_SOCKET) continue;

            // So'rovni o'qish
            char buf[16384] = {};
            int  received   = recv(client, buf, sizeof(buf) - 1, 0);
            if (received > 0) {
                string response = handleRequest(string(buf, received));
                send(client, response.c_str(), (int)response.size(), 0);
            }
            closesocket(client);
        }
    }

    void stop() {
        running = false;
        closesocket(serverSock);
        WSACleanup();
    }

    ~HttpServer() { stop(); }
};
