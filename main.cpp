#include "BaseProduct.hpp"
#include "PaperBook.hpp"
#include "EBook.hpp"
#include "book.hpp"
#include "reader.hpp"
#include <iostream>
#include <memory>
#include <windows.h> 
#include "Sale.hpp"
using namespace bookstore;

void ProcessSale(ISellable& item, int quantity) {
    try {
        item.Sell(quantity);
    }
    catch (const OutOfStockException& e) {
        std::cout << "Ошибка магазина: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Неизвестная ошибка: " << e.what() << "\n";
    }
}
void DemoPolymorphism() {
    std::cout << "\nЛР 5: Полиморфизм и Исключения\n";
    auto author = std::make_shared<Author>("Дж. Роулинг");
    std::cout << "\n1. Раннее и позднее связывание\n";
    std::unique_ptr<BaseProduct> product = std::make_unique<PaperBook>("Гарри Поттер", author, 1000.0, 2);

    std::cout << "Раннее связывание (GetKind): " << product->GetKind() << "\n";
    std::cout << "Позднее связывание (Describe): " << product->Describe() << "\n";

    std::cout << "\n2. Проверка типа dynamic_cast\n";
    if (auto* sellable = dynamic_cast<ISellable*>(product.get())) {
        std::cout << "Объект реализует ISellable, его можно продать.\n";
    }
    else {
        std::cout << "Объект НЕ реализует ISellable.\n";
    }

    std::cout << "\n3. Демонстрация исключений\n";
    if (auto* sellable = dynamic_cast<ISellable*>(product.get())) {
        std::cout << "Пытаемся продать 1 шт...\n";
        ProcessSale(*sellable, 1);

        std::cout << "Пытаемся продать еще 2 шт...\n";
        ProcessSale(*sellable, 2); 
    }
    else {
        std::cout << "Этот объект нельзя продать (не реализует ISellable).\n";
    }

    std::cout << "\n4. Динамическое конфигурирование\n";
    auto ebook = std::make_shared<EBook>("Гарри Поттер (электронная)", author, 500.0, 2.5);

    Sale sale(ebook, std::make_unique<NoDiscount>());
    sale.PrintFinalPrice();

    sale.SetPolicy(std::make_unique<StudentDiscount>());
    sale.PrintFinalPrice();
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "Russian");
    DemoPolymorphism();
    return 0;
}