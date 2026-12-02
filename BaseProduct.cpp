#include "BaseProduct.hpp"

namespace bookstore {

    BaseProduct::BaseProduct(std::string_view title, std::shared_ptr<Author> author, double price)
        : m_id{ m_nextId++ }
        , m_title{ title }
        , m_author{ std::move(author) }
        , m_price{ price }
    {
        std::cout << "BaseProduct конструктор: " << m_title << "\n";
    }

} // namespace bookstore