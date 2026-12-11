#include "BaseProduct.hpp"
#include "PaperBook.hpp"
#include "EBook.hpp"
#include "book.hpp"
#include "reader.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <windows.h> 
#include "Sale.hpp"
#include "Price.hpp"
#include "Catalog.hpp"
#include "Utils.hpp"
using namespace bookstore;


int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "Russian");
    std::cout << "ЛР 6: Статический полиморфизм\n";
    auto author = std::make_shared<Author>("Дж. Роулинг");

    std::cout << "\n1. Перегрузка операторов\n";
    Price basePrice(1000, 50); 
    Price tax(200, 00);
    Price total = basePrice + tax; 
    Price totalWithCopies = total * 3;
    std::cout << "Базовая цена: " << basePrice << "\n";
    std::cout << "Цена с налогом: " << total << "\n";
    std::cout << "За 3 шт: " << totalWithCopies << "\n";

    if (basePrice < tax) {
        std::cout << "Базовая цена дешевле налога\n";
    }
    else {
        std::cout << "Налог дешевле базовой цены (сравнение <=> работает!)\n";
    }

    std::cout << "\n2. Перегрузка функций\n";
    auto p1 = std::make_shared<PaperBook>("Гарри Поттер", author, 1000.0, 5);
    auto p2 = std::make_shared<EBook>("Ведьмак (электронный)", author, 500.0, 2.5);
    std::vector<std::shared_ptr<BaseProduct>> shop = { p1, p2 };

    auto foundByTitle = Find(shop, "Гарри Поттер"); 
    auto foundById = Find(shop, 2); 

    if (foundByTitle) std::cout << "Найдено по названию: " << *foundByTitle << "\n";
    if (foundById) std::cout << "Найдено по ID: " << *foundById << "\n";

    std::cout << "\n3. Шаблонная функция\n";
    std::cout << "Процент (int): " << CalculatePercent(3, 12) << "%\n";  
    std::cout << "Процент (double): " << CalculatePercent(1.5, 6.0) << "%\n";

    std::cout << "\n4. Шаблонный класс (Catalog)\n";
    Catalog<PaperBook> paperBooks;
    paperBooks.Add(p1);

    Catalog<BaseProduct> generalCatalog;
    generalCatalog.Add(p2);

    std::cout << "Каталог бумажных книг до переноса:\n";
    paperBooks.PrintAll();

    paperBooks.TransferTo(generalCatalog);

    std::cout << "Общий каталог после переноса:\n";
    generalCatalog.PrintAll();

    return 0;
}