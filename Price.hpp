#pragma once
#include <iostream>
#include <compare>

namespace bookstore {

    class Price {
    private:
        long long m_kopecks{ 0 };

    public:
        Price() = default;
        explicit Price(long long rubles, int kopecks = 0)
            : m_kopecks{ rubles * 100 + kopecks } {
        }

        Price& operator+=(const Price& other) {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        friend Price operator+(Price left, const Price& right) {
            left += right;
            return left;
        }

        friend Price operator*(const Price& price, int count) {
            Price result;
            result.m_kopecks = price.m_kopecks * count;
            return result;
        }
        friend std::ostream& operator<<(std::ostream& out, const Price& price) {
            out << price.m_kopecks / 100 << ","
                << (price.m_kopecks % 100 < 10 ? "0" : "")
                << price.m_kopecks % 100 << " руб.";
            return out;
        }

        auto operator<=>(const Price&) const = default;
    };

}