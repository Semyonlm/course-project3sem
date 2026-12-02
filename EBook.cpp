#include "EBook.hpp"

namespace bookstore {

    EBook::EBook(std::string_view title, std::shared_ptr<Author> author, double price, double size)
        : BaseProduct{ title, std::move(author), price }
        , m_fileSizeMb{ size }
    {
        std::cout << "EBook конструктор: " << GetTitle() << "\n";
    }

    EBook::~EBook() {
        std::cout << "EBook деструктор: " << GetTitle() << "\n";
    }

    std::string EBook::Describe() const {
        return "Электронная книга \"" + std::string(GetTitle()) + "\" | Размер: " + std::to_string(m_fileSizeMb) + " МБ";
    }

    std::unique_ptr<BaseProduct> EBook::Clone() const {
        return std::make_unique<EBook>(*this); 
    }
    EBook::EBook(const EBook& other)
        : BaseProduct{ other.GetTitle(), other.m_author, other.GetPrice() } // Поверхностная копия автора
        , m_fileSizeMb{ other.m_fileSizeMb }
    {
        std::cout << "EBook конструктор копирования: " << GetTitle() << "\n";
    }
    void EBook::Sell(int quantity) {
        std::cout << "Успешно продан электронный ключ к книге \"" << GetTitle() << "\" (кол-во: " << quantity << ")\n";
    }
} // namespace bookstore