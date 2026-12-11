#define NOMINMAX
#include "BaseProduct.hpp"
#include "PaperBook.hpp"
#include "EBook.hpp"
#include "book.hpp"
#include "reader.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <functional>
#include <algorithm>
#include <windows.h> 
#include "Shop.hpp"
#include "Sale.hpp"
#include "Price.hpp"
#include "Catalog.hpp"
#include "Utils.hpp"
using namespace bookstore;
void ApplyDiscount(double basePrice, const std::function<double(double)>& discountRule) {
    double finalPrice = discountRule(basePrice);
    std::cout << "Базовая цена: " << basePrice << " руб. -> Итоговая: " << finalPrice << " руб.\n";
}
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "Russian");
    std::cout << "ЛР 7: Контейнеры, Алгоритмы и Лямбды\n";

    std::cout << "\n1. std::function и лямбды\n";
    double price = 1000.0;

    auto noDiscount = [](double p) { return p; };

    auto studentDiscount = [](double p) { return p * 0.85; };

    auto promoCode = [](double p) { return std::max(0.0, p - 100.0); };

    std::cout << "Без скидки: ";
    ApplyDiscount(price, noDiscount);

    std::cout << "Студенческая скидка: ";
    ApplyDiscount(price, studentDiscount);

    std::cout << "Промокод (-100 руб): ";
    ApplyDiscount(price, promoCode);

    std::cout << "\n2. Работа с каталогом\n";
    auto author = std::make_shared<Author>("Дж. Роулинг");
    auto p1 = std::make_shared<PaperBook>("Гарри Поттер", author, 1500.0, 5);
    auto p2 = std::make_shared<EBook>("Ведьмак", author, 500.0, 2.5);
    auto p3 = std::make_shared<PaperBook>("Хоббит", author, 800.0, 0); 

    Shop myShop;
    myShop.AddProduct(p1);
    myShop.AddProduct(p2);
    myShop.AddProduct(p3);
    std::cout << "\nДемонстрация алгоритмов\n";

    auto expensive = std::ranges::find_if(myShop.GetCatalog(), [](const auto& p) {
        return p->GetPrice() > 1000.0;
        });
    if (expensive != myShop.GetCatalog().end()) {
        std::cout << "Найден дорогой товар: " << (*expensive)->GetTitle() << "\n";
    }
    auto availableCount = std::ranges::count_if(myShop.GetCatalog(), [](const auto& p) {
        auto sellable = dynamic_cast<ISellable*>(p.get());
        return sellable && sellable->IsAvailable();
        });
    std::cout << "Доступных товаров: " << availableCount << "\n";

    auto maxPriceItem = std::ranges::max_element(myShop.GetCatalog(), {}, [](const auto& p) {
        return p->GetPrice();
        });
    std::cout << "Самый дорогой товар: " << (*maxPriceItem)->GetTitle() << "\n";

    std::cout << "\nЗахват по значению и по ссылке\n";
    int limit = 1000;

    auto captureByValue = [limit]() {
        std::cout << "По значению (внутри): " << limit << "\n";
        };
    auto captureByRef = [&limit]() {
        std::cout << "По ссылке (внутри): " << limit << "\n";
        };

    std::cout << "До изменения limit = " << limit << "\n";
    captureByValue(); 
    captureByRef();  

    limit = 500;
    std::cout << "После изменения limit = " << limit << "\n";

    captureByValue();
    captureByRef(); 
    myShop.PrintSortedByPrice();

    myShop.PrintAvailableProducts();

    std::cout << "\n3. std::variant (Способы оплаты)\n";
    std::variant<Cash, Card, BonusPoints> payment1 = Cash{ Price(1500, 0) };
    std::variant<Cash, Card, BonusPoints> payment2 = Card{ Price(500, 0), "1234" };
    std::variant<Cash, Card, BonusPoints> payment3 = BonusPoints{ 500 };

    myShop.ProcessPayment(payment1);
    myShop.ProcessPayment(payment2);
    myShop.ProcessPayment(payment3);


    std::cout << "\n4. std::map и std::array\n";
    std::map<std::string, Price> debts;
    debts["Иванов"] = Price(100, 0);
    debts["Петров"] += Price(50, 50); 

    for (const auto& [name, debt] : debts) {
        std::cout << "Долг " << name << ": " << debt << "\n";
    }
    return 0;
}