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
            : m_kopecks(rubles * 100 + kopecks) {
        }

        [[nodiscard]] long long Rubles() const { return m_kopecks / 100; }
        [[nodiscard]] long long TotalKopecks() const { return m_kopecks; }

        Price& operator+=(const Price& other) {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        friend Price operator+(Price left, const Price& right) {
            left += right;
            return left;
        }

        friend Price operator*(const Price& p, int count) {
            Price r;
            r.m_kopecks = p.m_kopecks * count;
            return r;
        }

        friend Price operator*(int count, const Price& p) {
            return p * count;
        }

        friend std::ostream& operator<<(std::ostream& out, const Price& p) {
            out << p.m_kopecks / 100 << ","
                << (p.m_kopecks % 100 < 10 ? "0" : "")
                << p.m_kopecks % 100 << " руб.";
            return out;
        }

        auto operator<=>(const Price&) const = default;
    };

}