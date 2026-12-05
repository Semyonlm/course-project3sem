#pragma once
#include <vector>
#include <memory>
#include <concepts>
#include <iostream>
#include "BaseProduct.hpp"

namespace bookstore {

    template <typename T>
        requires std::derived_from<T, BaseProduct>
    class Catalog {
    private:
        std::vector<std::shared_ptr<T>> m_items;

    public:
        Catalog() = default;
        void Add(std::shared_ptr<T> item) {
            m_items.push_back(item);
        }

        void PrintAll() const {
            for (const auto& item : m_items) {
                std::cout << "  - " << item->Describe() << "\n";
            }
        }

        template <typename U>
            requires std::derived_from<T, U>
        void TransferTo(Catalog<U>& otherCatalog) {
            for (auto& item : m_items) {
                otherCatalog.Add(item);
            }
            m_items.clear();
        }
    };

}