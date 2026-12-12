#pragma once
#include<cstddef>
#include<variant>
#include<string>
#include<vector>
#include<string_view>



namespace streamcsv{
    enum class FilterOp {Eq, Ne, Gt, Lt, Ge, Le};
    struct Filter{
        std::size_t col_in_ = 0 ;
        FilterOp op_ = FilterOp::Eq;
        std::variant<double, std::string> target_;
        public:
        [[nodiscard]] bool matches(const std::vector<std::string_view>& fields) const noexcept;
    };

    }
