#include <sstream>
#include <algorithm>
#include "PaperBook.hpp"
#include "Exceptions.hpp"
#include <iostream>

namespace bookstore {

    PaperBook::PaperBook(std::string_view title,std::shared_ptr<Author> author, std::shared_ptr<Genre> genre, Price price, int stock)
        : BaseProduct{ title, std::move(author), std::move(genre), price }
        , m_stock{ stock } {
    }

    PaperBook::PaperBook(const PaperBook& other)
        : BaseProduct{ other.GetTitle(),std::make_shared<Author>(other.m_author->GetName()),std::make_shared<Genre>(other.m_genre->GetName()), other.GetPrice() }
        , m_stock{ other.m_stock } {
    }

    std::string PaperBook::Describe() const {
        return BaseProduct::Header()
            + " | Автор: " + m_author->GetName()
            + " | Жанр: " + m_genre->GetName()
            + " | Формат: " + GetFormat()
            + " | Цена: " + [this]() {
            std::ostringstream os;
            os << GetPrice();
            return os.str();
            }()
                + " | На складе: " + std::to_string(m_stock);
    }

    std::unique_ptr<BaseProduct> PaperBook::Clone() const {
        return std::make_unique<PaperBook>(*this);
    }

    void PaperBook::Sell(int quantity) {
        if (!BaseProduct::IsAvailable()) {
            throw OutOfStockException(GetTitle());
        }
        if (m_stock < quantity) {
            throw OutOfStockException(GetTitle());
        }
        m_stock -= quantity;
    }

}