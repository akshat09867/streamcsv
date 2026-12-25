#pragma once
#include<cstddef>
#include "streamcsv/filter.hpp"
#include<optional>
#include "streamcsv/aggregator.hpp"
#include<filesystem>

namespace streamcsv{
    struct QueryConfig{
        bool has_header_ = false;
        std::size_t target_col_ = 0;
        char delimiter_ = ',';
        std::optional<Filter> filter_;
    };
    [[nodiscard]] SummaryStats process_file(const std::filesystem::path& path, const QueryConfig& config);
}
