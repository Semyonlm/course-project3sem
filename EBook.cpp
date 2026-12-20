#include "EBook.hpp"
#include "Exceptions.hpp"
#include <sstream>

namespace bookstore {

    EBook::EBook(std::string_view title,
        std::shared_ptr<Author> author,
        std::shared_ptr<Genre> genre,
        Price price, double size)
        : BaseProduct{ title, std::move(author), std::move(genre), price }
        , m_fileSizeMb{ size } {
    }

    std::string EBook::Describe() const {
        std::ostringstream os;
        os << "Электронная книга \"" << GetTitle() << "\""
            << " | Автор: " << m_author->GetName()
            << " | Жанр: " << m_genre->GetName()
            << " | Размер: " << m_fileSizeMb << " МБ"
            << " | Цена: " << GetPrice();
        return os.str();
    }

    std::unique_ptr<BaseProduct> EBook::Clone() const {
        return std::make_unique<EBook>(*this);
    }

    void EBook::Sell(int quantity) {
        if (!BaseProduct::IsAvailable()) {
            throw OutOfStockException(GetTitle());
        }
        (void)quantity;
    }

}