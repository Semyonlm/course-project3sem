#include "PaperBook.hpp"

namespace bookstore {

    PaperBook::PaperBook(std::string_view title, std::shared_ptr<Author> author, double price, int stock)
        : BaseProduct{ title, std::move(author), price } 
        , m_stock{ stock }
    {
        std::cout << "PaperBook конструктор: " << GetTitle() << "\n";
    }

    PaperBook::PaperBook(const PaperBook& other)
        : BaseProduct{ other.GetTitle(), std::make_shared<Author>(*other.m_author), other.GetPrice() }
        , m_stock{ other.m_stock }
    {
        std::cout << "PaperBook конструктор копирования: " << GetTitle() << "\n";
    }

    PaperBook::~PaperBook() noexcept {
        std::cout << "PaperBook деструктор: " << GetTitle() << "\n";
    }

    std::string PaperBook::Describe() const {
        return Header() + " | Формат: " + GetFormat() + " | Наличие на складе: " + std::to_string(m_stock) + " шт.";
    }

    std::unique_ptr<BaseProduct> PaperBook::Clone() const {
        return std::make_unique<PaperBook>(*this);
    }
    void PaperBook::Sell(int quantity) {
        if (m_stock < quantity) {
            throw OutOfStockException(GetTitle());
        }
        m_stock -= quantity;
        std::cout << "Успешно продано " << quantity << " шт. книги \"" << GetTitle() << "\"\n";
    }

} // namespace bookstore