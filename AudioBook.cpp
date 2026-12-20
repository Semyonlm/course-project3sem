#include "AudioBook.hpp"
#include "Exceptions.hpp"
#include <sstream>

namespace bookstore {

    AudioBook::AudioBook(std::string_view title,
        std::shared_ptr<Author> author,
        std::shared_ptr<Genre> genre,
        Price price, int duration, std::string_view narrator)
        : BaseProduct{ title, std::move(author), std::move(genre), price }
        , m_durationMinutes{ duration }
        , m_narrator{ narrator } {
    }

    std::string AudioBook::Describe() const {
        std::ostringstream os;
        os << "Аудиокнига \"" << GetTitle() << "\""
            << " | Автор: " << m_author->GetName()
            << " | Жанр: " << m_genre->GetName()
            << " | Длительность: " << m_durationMinutes << " мин."
            << " | Чтец: " << m_narrator
            << " | Цена: " << GetPrice();
        return os.str();
    }

    std::unique_ptr<BaseProduct> AudioBook::Clone() const {
        return std::make_unique<AudioBook>(*this);
    }

    void AudioBook::Sell(int quantity) {
        if (!BaseProduct::IsAvailable()) {
            throw OutOfStockException(GetTitle());
        }
        (void)quantity;
    }

}