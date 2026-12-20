#pragma once
#include <memory>
#include <algorithm>

namespace bookstore {

    class IDiscountPolicy {
    public:
        virtual ~IDiscountPolicy() = default;
        [[nodiscard]] virtual double Apply(double basePrice) const = 0;
    };

    class NoDiscount final : public IDiscountPolicy {
    public:
        [[nodiscard]] double Apply(double basePrice) const override { return basePrice; }
    };

    class StudentDiscount final : public IDiscountPolicy {
    public:
        [[nodiscard]] double Apply(double basePrice) const override {
            return basePrice * 0.85;
        }
    };

    class PromoDiscount final : public IDiscountPolicy {
    private:
        double m_amount;
    public:
        explicit PromoDiscount(double amount) : m_amount{ amount } {}
        [[nodiscard]] double Apply(double basePrice) const override {
            return std::max(0.0, basePrice - m_amount);
        }
    };

}