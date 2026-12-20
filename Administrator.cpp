#include "Administrator.hpp"
#include "Shop.hpp"
#include "PaperBook.hpp"
#include <iostream>

namespace bookstore {

    Administrator::Administrator(std::string_view name, Shop* shop)
        : m_name{ name }, m_shop{ shop } {
    }

    void Administrator::AddBook(std::shared_ptr<BaseProduct> book) {
        if (!m_shop || !book) return;
        m_shop->AddProduct(std::move(book));
        std::cout << "Администратор " << m_name << " добавил книгу\n";
    }

    void Administrator::ChangeStock(const std::shared_ptr<BaseProduct>& book, int newStock) {
        if (!book) return;
        if (auto* paper = dynamic_cast<PaperBook*>(book.get())) {
            paper->ChangeStock(newStock);
            std::cout << "Администратор " << m_name
                << " изменил наличие \"" << book->GetTitle()
                << "\" на " << newStock << " шт.\n";
        }
    }

    void Administrator::WithdrawFromSale(const std::shared_ptr<BaseProduct>& book) {
        if (!book) return;
        book->WithdrawFromSale();
        std::cout << "Администратор " << m_name
            << " снял с продажи \"" << book->GetTitle() << "\"\n";
    }

}