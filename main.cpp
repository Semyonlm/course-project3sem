#define  NOMINMAX
#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include <sstream>
#include <windows.h>
#include <clocale>

#include "Shop.hpp"
#include "Reader.hpp"
#include "Administrator.hpp"
#include "PaperBook.hpp"
#include "EBook.hpp"
#include "AudioBook.hpp"
#include "Sale.hpp"
#include "IDiscountPolicy.hpp"
#include "Exceptions.hpp"

using namespace bookstore;

static std::string readLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            continue;
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) return line;
        std::cout << "Ошибка: строка не может быть пустой\n";
    }
}

static int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            std::size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos == line.size() && value >= minVal && value <= maxVal) {
                return value;
            }
        }
        catch (...) {
        }
        std::cout << "Ошибка: введите целое число от " << minVal
            << " до " << maxVal << "\n";
    }
}

static double readDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            std::size_t pos = 0;
            double value = std::stod(line, &pos);
            if (pos == line.size() && value >= minVal && value <= maxVal) {
                return value;
            }
        }
        catch (...) {
        }
        std::cout << "Ошибка: введите число от " << minVal
            << " до " << maxVal << "\n";
    }
}

static std::string readString(const std::string& prompt) {
    return readLine(prompt);
}

static Price readPrice(const std::string& prompt) {
    std::cout << prompt << "\n";
    long long rub = readInt("  Рубли: ", 0, 9999999);
    int kop = readInt("  Копейки: ", 0, 99);
    return Price(rub, kop);
}

static void printBooksWithIds(const Shop& shop) {
    std::cout << "\n=== Книги в каталоге (ID) ===\n";
    if (shop.Catalog().empty()) {
        std::cout << "  (каталог пуст)\n";
        return;
    }
    for (const auto& b : shop.Catalog()) {
        std::cout << "  #" << b->GetId()
            << "  " << b->GetTitle()
            << " [" << b->GetFormat() << "]"
            << "  цена: " << b->GetPrice()
            << (b->IsAvailable() ? "" : "  (снята/недоступна)")
            << "\n";
    }
}

// ---------- действия читателя ----------

static void actionRateBook(Reader& reader, const Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID книги для оценки (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    auto book = shop.FindById(id);
    if (!book) {
        std::cout << "Книга не найдена\n";
        return;
    }
    int rating = readInt("Оценка (1..5): ", 1, 5);
    try {
        reader.RateBook(*book, rating);
    }
    catch (const InvalidRatingException& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

static void actionAddFavorite(Reader& reader, const Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID книги для избранного (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    auto book = shop.FindById(id);
    if (!book) {
        std::cout << "Книга не найдена\n";
        return;
    }
    reader.AddToFavorites(book);
}

static void actionAddGenre(Reader& reader) {
    std::string genre = readString("Введите любимый жанр: ");
    reader.AddPreferredGenre(genre);
}

static void actionBuy(Reader& reader, Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID книги для покупки (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    int qty = readInt("Количество: ", 1, 1000);
    try {
        shop.SellToReader(reader, id, qty);
    }
    catch (const OutOfStockException& e) {
        std::cout << "Отказ: " << e.what() << "\n";
    }
    catch (const BookNotFoundException& e) {
        std::cout << "Отказ: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

static void actionRecommendations(Reader& reader, const Shop& shop) {
    shop.BuildRecommendations(reader);
}

static void actionShowDiscounts(const Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID книги для показа скидок (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    auto book = shop.FindById(id);
    if (!book) {
        std::cout << "Книга не найдена\n";
        return;
    }

    Sale sale(book, std::make_unique<NoDiscount>());
    std::cout << "Без скидки: ";
    sale.PrintFinalPrice();

    sale.SetPolicy(std::make_unique<StudentDiscount>());
    std::cout << "Студенческая: ";
    sale.PrintFinalPrice();

    sale.SetPolicy(std::make_unique<PromoDiscount>(100));
    std::cout << "Промокод 100 руб: ";
    sale.PrintFinalPrice();
}

// ---------- меню читателя ----------

static void menuReader(Shop& shop, Reader& reader) {
    while (true) {
        std::cout << "\n========== МЕНЮ ЧИТАТЕЛЯ ==========\n";
        std::cout << "1. Просмотреть каталог\n";
        std::cout << "2. Просмотреть доступные книги\n";
        std::cout << "3. Отсортировать по цене\n";
        std::cout << "4. Найти книгу по названию\n";
        std::cout << "5. Оценить книгу\n";
        std::cout << "6. Добавить книгу в избранное\n";
        std::cout << "7. Указать любимый жанр\n";
        std::cout << "8. Купить книгу\n";
        std::cout << "9. Показать моё состояние и рекомендации\n";
        std::cout << "10. Показать скидки для книги\n";
        std::cout << "11. Назад в главное меню\n";

        int choice = readInt("Выбор: ", 1, 12);
        switch (choice) {
        case 1: shop.PrintCatalog(); break;
        case 2: shop.PrintAvailable(); break;
        case 3: shop.PrintSortedByPrice(); break;
        case 4: {
            std::string title = readString("Введите название: ");
            auto book = shop.FindByTitle(title);
            if (!book) {
                std::cout << "Книга не найдена\n";
            }
            else {
                std::cout << "Найдено: " << book->Describe() << "\n";
            }
            break;
        }
        case 5: actionRateBook(reader, shop); break;
        case 6: actionAddFavorite(reader, shop); break;
        case 7: actionAddGenre(reader); break;
        case 8: actionBuy(reader, shop); break;
        case 9: actionRecommendations(reader, shop); reader.PrintStatus(); break;
        case 10: actionShowDiscounts(shop); break;
        case 11: return;
        }
    }
}

// ---------- действия администратора ----------

static void actionAddPaperBook(Administrator& admin) {
    std::string title = readString("Название: ");
    std::string author = readString("Автор: ");
    std::string genre = readString("Жанр: ");
    Price price = readPrice("Цена:");
    int stock = readInt("Количество на складе: ", 0, 1000000);

    auto book = std::make_shared<PaperBook>(
        title,
        std::make_shared<Author>(author),
        std::make_shared<Genre>(genre),
        price,
        stock);
    admin.AddBook(book);
}

static void actionAddEBook(Administrator& admin) {
    std::string title = readString("Название: ");
    std::string author = readString("Автор: ");
    std::string genre = readString("Жанр: ");
    Price price = readPrice("Цена:");
    double size = readDouble("Размер файла (МБ): ", 0.1, 10000.0);

    auto book = std::make_shared<EBook>(
        title,
        std::make_shared<Author>(author),
        std::make_shared<Genre>(genre),
        price,
        size);
    admin.AddBook(book);
}

static void actionAddAudioBook(Administrator& admin) {
    std::string title = readString("Название: ");
    std::string author = readString("Автор: ");
    std::string genre = readString("Жанр: ");
    Price price = readPrice("Цена:");
    int duration = readInt("Длительность (мин): ", 1, 100000);
    std::string narrator = readString("Чтец: ");

    auto book = std::make_shared<AudioBook>(
        title,
        std::make_shared<Author>(author),
        std::make_shared<Genre>(genre),
        price,
        duration,
        narrator);
    admin.AddBook(book);
}

static void actionChangeStock(Administrator& admin, const Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID печатной книги (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    auto book = shop.FindById(id);
    if (!book) {
        std::cout << "Книга не найдена\n";
        return;
    }
    if (dynamic_cast<PaperBook*>(book.get()) == nullptr) {
        std::cout << "Изменять наличие можно только у печатной книги\n";
        return;
    }
    int newStock = readInt("Новое количество на складе: ", 0, 1000000);
    admin.ChangeStock(book, newStock);
}

static void actionWithdraw(Administrator& admin, const Shop& shop) {
    printBooksWithIds(shop);
    int id = readInt("Введите ID книги для снятия с продажи (0 — отмена): ", 0, 1000000);
    if (id == 0) return;

    auto book = shop.FindById(id);
    if (!book) {
        std::cout << "Книга не найдена\n";
        return;
    }
    admin.WithdrawFromSale(book);
}

// ---------- меню администратора ----------

static void menuAdmin(Shop& shop, Administrator& admin) {
    while (true) {
        std::cout << "\n========== МЕНЮ АДМИНИСТРАТОРА ==========\n";
        std::cout << "1. Просмотреть каталог\n";
        std::cout << "2. Добавить печатную книгу\n";
        std::cout << "3. Добавить электронную книгу\n";
        std::cout << "4. Добавить аудиокнигу\n";
        std::cout << "5. Изменить наличие книги\n";
        std::cout << "6. Снять книгу с продажи\n";
        std::cout << "7. Средняя цена по каталогу\n";
        std::cout << "8. Назад в главное меню\n";

        int choice = readInt("Выбор: ", 1, 8);
        switch (choice) {
        case 1: shop.PrintCatalog(); break;
        case 2: actionAddPaperBook(admin); break;
        case 3: actionAddEBook(admin); break;
        case 4: actionAddAudioBook(admin); break;
        case 5: actionChangeStock(admin, shop); break;
        case 6: actionWithdraw(admin, shop); break;
        case 7:
            std::cout << "Средняя цена: " << shop.AveragePrice() << "\n";
            break;
        case 8: return;
        }
    }
}

// ---------- точка входа ----------

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::setlocale(LC_ALL, "Russian");

    Shop shop;
    Administrator admin("Администратор", &shop);

    auto tolkien = std::make_shared<Author>("J.R.R. Tolkien");
    auto fantasy = std::make_shared<Genre>("Fantasy");
    auto sciFi = std::make_shared<Genre>("Sci-Fi");

    shop.AddProduct(std::make_shared<PaperBook>(
        "The Hobbit", tolkien, fantasy, Price(800), 5));
    shop.AddProduct(std::make_shared<EBook>(
        "The Lord of the Rings", tolkien, fantasy, Price(500), 2.5));
    shop.AddProduct(std::make_shared<PaperBook>(
        "Dune", std::make_shared<Author>("F. Herbert"), sciFi, Price(1000), 2));
    shop.AddProduct(std::make_shared<AudioBook>(
        "The Silmarillion", tolkien, fantasy, Price(700), 600, "Narrator"));

    std::unique_ptr<Reader> currentReader;

    while (true) {
        std::cout << "\n================ ГЛАВНОЕ МЕНЮ ================\n";
        std::cout << "1. Войти как читатель\n";
        std::cout << "2. Войти как администратор\n";
        std::cout << "0. Выход\n";

        int choice = readInt("Выбор: ", 0, 2);
        if (choice == 0) {
            std::cout << "Выход из программы\n";
            break;
        }

        if (choice == 1) {
            if (!currentReader) {
                std::string name = readString("Введите ваше имя: ");
                currentReader = std::make_unique<Reader>(name);
                std::cout << "Читатель \"" << name << "\" создан\n";
            }
            menuReader(shop, *currentReader);
        }
        else {
            menuAdmin(shop, admin);
        }
    }

    return 0;
}