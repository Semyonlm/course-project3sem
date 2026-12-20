#include "Shop.hpp"
#include "Reader.hpp"
#include "ISellable.hpp"
#include "Exceptions.hpp"
#include "Statistics.hpp"
#include "PaperBook.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace bookstore {

    namespace {

        std::size_t Utf8Length(const std::string& s) {
            std::size_t len = 0;
            for (unsigned char c : s) {
                if ((c & 0xC0) != 0x80) {
                    ++len;
                }
            }
            return len;
        }

        std::string TruncateUtf8(const std::string& s, std::size_t maxChars) {
            std::size_t chars = 0;
            for (std::size_t i = 0; i < s.size(); ++i) {
                if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) {
                    if (chars == maxChars) {
                        return s.substr(0, i);
                    }
                    ++chars;
                }
            }
            return s;
        }

        std::string PadRight(const std::string& s, std::size_t width) {
            std::string t = TruncateUtf8(s, width);
            const std::size_t len = Utf8Length(t);
            if (len < width) {
                t.append(width - len, ' ');
            }
            return t;
        }

        bool IsProductAvailable(const BaseProduct& product) {
            if (const auto* sellable = dynamic_cast<const ISellable*>(&product)) {
                return sellable->IsAvailable();
            }
            return product.IsAvailable();
        }

        std::string FormatPrice(Price price) {
            const long long total = price.TotalKopecks();
            std::ostringstream os;
            os << total / 100 << ',';
            const int kop = static_cast<int>(total % 100);
            if (kop < 10) {
                os << '0';
            }
            os << kop;
            return os.str();
        }

        std::string FormatStock(const BaseProduct& product) {
            if (!IsProductAvailable(product)) {
                return "снята";
            }
            if (const auto* paper = dynamic_cast<const PaperBook*>(&product)) {
                return std::to_string(paper->GetStock()) + " шт.";
            }
            return "—";
        }

        void PrintBooksTable(const std::vector<std::shared_ptr<BaseProduct>>& books) {
            constexpr std::size_t wId = 3;
            constexpr std::size_t wTitle = 22;
            constexpr std::size_t wAuthor = 16;
            constexpr std::size_t wGenre = 10;
            constexpr std::size_t wFormat = 11;
            constexpr std::size_t wPrice = 10;
            constexpr std::size_t wStock = 9;

            const std::size_t totalWidth =
                2 + wId + 3 + wTitle + 3 + wAuthor + 3 + wGenre + 3 + wFormat +
                3 + wPrice + 3 + wStock + 2;

            const std::string line(totalWidth, '-');

            std::cout << line << '\n';
            std::cout << "| " << PadRight("№", wId)
                << "| " << PadRight("Название", wTitle)
                << " | " << PadRight("Автор", wAuthor)
                << " | " << PadRight("Жанр", wGenre)
                << " | " << PadRight("Формат", wFormat)
                << " | " << PadRight("Цена, руб.", wPrice)
                << " | " << PadRight("Наличие", wStock) << " |\n";
            std::cout << line << '\n';

            int index = 1;
            for (const auto& b : books) {
                std::cout << "| " << PadRight(std::to_string(index), wId)
                    << " | " << PadRight(b->GetTitle(), wTitle)
                    << " | " << PadRight(b->GetAuthor()->GetName(), wAuthor)
                    << " | " << PadRight(b->GetGenre()->GetName(), wGenre)
                    << " | " << PadRight(b->GetFormat(), wFormat)
                    << " | " << PadRight(FormatPrice(b->GetPrice()), wPrice)
                    << " | " << PadRight(FormatStock(*b), wStock)
                    << " |\n";
                ++index;
            }

            std::cout << line << '\n';
        }

    } // namespace

    void Shop::AddProduct(std::shared_ptr<BaseProduct> product) {
        if (!product) {
            return;
        }
        m_catalogById[product->GetId()] = product;
        m_catalog.push_back(std::move(product));
    }

    std::shared_ptr<BaseProduct> Shop::FindById(int id) const {
        const auto it = m_catalogById.find(id);
        return it == m_catalogById.end() ? nullptr : it->second;
    }

    std::shared_ptr<BaseProduct> Shop::FindByTitle(std::string_view title) const {
        const auto it = std::find_if(
            m_catalog.begin(), m_catalog.end(),
            [title](const auto& b) {
                return std::string_view(b->GetTitle()) == title;
            });
        return it == m_catalog.end() ? nullptr : *it;
    }

    void Shop::PrintCatalog() const {
        std::cout << "\n=== Каталог ===\n";
        PrintBooksTable(m_catalog);
    }

    void Shop::PrintAvailable() const {
        std::vector<std::shared_ptr<BaseProduct>> available;
        available.reserve(m_catalog.size());
        for (const auto& b : m_catalog) {
            if (IsProductAvailable(*b)) {
                available.push_back(b);
            }
        }

        std::cout << "\n=== Доступные к продаже ===\n";
        PrintBooksTable(available);
    }

    void Shop::PrintSortedByPrice() const {
        auto sorted = m_catalog;
        std::ranges::sort(sorted, [](const auto& a, const auto& b) {
            return a->GetPrice() < b->GetPrice();
            });

        std::cout << "\n=== Отсортировано по цене ===\n";
        PrintBooksTable(sorted);
    }

    void Shop::PrintTransactions() const {
        std::cout << "\n=== История покупок ===\n";
        if (m_transactions.empty()) {
            std::cout << "  (история пуста)\n";
            return;
        }
        for (const auto& t : m_transactions) {
            std::cout << "  " << t.readerName << " купил \"" << t.productTitle
                << "\" x" << t.quantity << '\n';
        }
    }

    void Shop::SellToReader(Reader& reader, int bookId, int quantity) {
        const auto book = FindById(bookId);
        if (!book) {
            throw BookNotFoundException(std::to_string(bookId));
        }

        auto* sellable = dynamic_cast<ISellable*>(book.get());
        if (!sellable) {
            throw std::runtime_error("Товар нельзя продать: " + book->GetTitle());
        }

        sellable->Sell(quantity);
        reader.BuyBook(book, quantity);

        Transaction tx{
            reader.GetName(),
            book->GetTitle(),
            quantity,
            true
        };
        m_transactions.push_back(std::move(tx));
    }

    void Shop::BuildRecommendations(Reader& reader) const {
        if (!reader.HasActivity()) {
            std::cout << "Недостаточно данных для персональных рекомендаций\n";
            return;
        }

        auto& list = reader.Recommendations();
        list.Clear();

        std::map<std::string, int> genreWeights;
        for (const auto& g : reader.GetPreferredGenres()) {
            genreWeights[g] += 2;
        }
        for (const auto& [bookId, rating] : reader.GetRatings()) {
            if (rating >= 4) {
                const auto book = FindById(bookId);
                if (book) {
                    genreWeights[book->GetGenre()->GetName()] += (rating - 3);
                }
            }
        }

        std::vector<std::pair<int, std::shared_ptr<BaseProduct>>> scored;
        for (const auto& b : m_catalog) {
            if (!IsProductAvailable(*b)) {
                continue;
            }
            if (reader.HasPurchased(b->GetTitle())) {
                continue;
            }

            const auto it = genreWeights.find(b->GetGenre()->GetName());
            const int score = (it == genreWeights.end()) ? 0 : it->second;
            if (score > 0) {
                scored.emplace_back(score, b);
            }
        }

        std::sort(scored.begin(), scored.end(),
            [](const auto& a, const auto& b) { return a.first > b.first; });

        for (const auto& [score, b] : scored) {
            (void)score;
            if (!list.AddBook(b)) {
                break;
            }
        }

        std::cout << "Сформировано рекомендаций: " << list.GetSize() << '\n';
    }

    Price Shop::AveragePrice() const {
        if (m_catalog.empty()) {
            return Price{};
        }

        Statistics<long long> stats;
        for (const auto& b : m_catalog) {
            stats.Add(b->GetPrice().TotalKopecks());
        }

        const long long averageKopecks = stats.Average();
        return Price{ averageKopecks / 100, static_cast<int>(averageKopecks % 100) };
    }

}