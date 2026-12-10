#pragma once
#include<optional>
#include<cstddef>
#include<array>

namespace streamcsv{
    class PSquareMedian{
        std::size_t count_=0;
        std::array<double, 5> q_{};
        std::array<double, 5> n_={1,2,3,4,5};
        std::array<double, 5> n_prime_={1,2,3,4,5};
        std::array<double, 5> dn_prime_={0, 0.25, 0.5, 0.75, 1};
        public:
            void update(double x) noexcept;
            [[nodiscard]] std::optional<double> estimate() const noexcept;
            [[nodiscard]] std::size_t count() const noexcept;
    };
    class SummaryStats{
        std::size_t count_ = 0;
        std::optional<double> min_ = 0;
        std::optional<double> max_ = 0;
        double sum_ = 0;
        PSquareMedian median_;
        std::size_t invalid_count_ = 0;
        public:
            void add(double x) noexcept;
            void record_invalid() noexcept;
            [[nodiscard]] std::size_t count() const noexcept;
            [[nodiscard]] std::size_t invalid_count() const noexcept;
            [[nodiscard]] double sum() const noexcept;
            [[nodiscard]] std::optional<double> mean() const noexcept;
            [[nodiscard]] std::optional<double> min() const noexcept;
            [[nodiscard]] std::optional<double> max() const noexcept;
            [[nodiscard]] std::optional<double> median() const noexcept;
    };
}
