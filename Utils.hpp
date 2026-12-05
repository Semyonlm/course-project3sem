#pragma once
#include <concepts>
#include <stdexcept>
#include <string>
#include <iostream>
#include "BaseProduct.hpp"

namespace bookstore {
    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    template <Numeric T>
    double CalculatePercent(T part, T whole) {
        if (whole == 0) throw std::invalid_argument("На ноль делить нельзя!");
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

    inline std::shared_ptr<BaseProduct> Find(const std::vector<std::shared_ptr<BaseProduct>>& items, const std::string& title) {
        for (const auto& item : items) {
            if (item->GetTitle() == title) return item;
        }
        return nullptr;
    }

    inline std::shared_ptr<BaseProduct> Find(const std::vector<std::shared_ptr<BaseProduct>>& items, int id) {
        for (const auto& item : items) {
            if (item->GetId() == id) return item;
        }
        return nullptr;
    }

    inline std::ostream& operator<<(std::ostream& out, const BaseProduct& product) {
        return out << product.Describe();
    }

}