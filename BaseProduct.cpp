#include "BaseProduct.hpp"

namespace bookstore {

    BaseProduct::BaseProduct(std::string_view title,
        std::shared_ptr<Author> author,
        std::shared_ptr<Genre> genre,
        Price price)
        : m_id{ m_nextId++ }
        , m_title{ title }
        , m_price{ price }
        , m_author{ std::move(author) }
        , m_genre{ std::move(genre) } {
    }

}