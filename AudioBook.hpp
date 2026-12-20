#pragma once
#include "BaseProduct.hpp"
#include "ISellable.hpp"

namespace bookstore {

    class AudioBook : public BaseProduct, public ISellable {
    private:
        int m_durationMinutes;
        std::string m_narrator;

    public:
        AudioBook(std::string_view title,
            std::shared_ptr<Author> author,
            std::shared_ptr<Genre> genre,
            Price price, int duration, std::string_view narrator);
        ~AudioBook() noexcept override = default;

        [[nodiscard]] std::string GetFormat() const override { return "Аудио"; }
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseProduct> Clone() const override;

        void Sell(int quantity) override;
        [[nodiscard]] bool IsAvailable() const override { return BaseProduct::IsAvailable(); }
    };

}