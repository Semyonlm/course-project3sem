#pragma once
#include <memory>
#include <iostream>

namespace bookstore {
    class IDiscountPolicy {
    public:
        virtual ~IDiscountPolicy() = default;
        [[nodiscard]] virtual double CalculateDiscount(double price) const = 0;
    };

    class NoDiscount final : public IDiscountPolicy {
    public:
        [[nodiscard]] double CalculateDiscount(double price) const override {
            return price;
        }
    };
    class StudentDiscount final : public IDiscountPolicy {
    public:
        [[nodiscard]] double CalculateDiscount(double price) const override {
            return price * 0.85;
        }
    };

}