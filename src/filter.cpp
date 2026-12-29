#include "streamcsv/filter.hpp"
#include "streamcsv/csv_parser.hpp"
#include<vector>
#include<string_view>
#include<optional>
#include<variant>



namespace streamcsv{
    namespace {
        template<typename L, typename R>
        bool apply_op(FilterOp op, const L& lhs, const R& rhs) noexcept{
            switch(op){
                case FilterOp::Eq:
                    return lhs==rhs;
                case FilterOp::Gt:
                    return lhs>rhs;
                case FilterOp::Lt:
                    return lhs<rhs;
                case FilterOp::Ne:
                    return lhs!=rhs;
                case FilterOp::Le:
                    return lhs<=rhs;
                case FilterOp::Ge:
                    return lhs>=rhs;
                default:
                    return false;
            }
        }
        std::string_view trim(std::string_view s) noexcept{
                auto a= s.find_first_not_of(" \t\r");
                if(a != std::string_view::npos){
                    s.remove_prefix(a);
                }
                else return {};
                auto b= s.find_last_not_of(" \t\r");
                if(b != std::string_view::npos){
                    s.remove_suffix(s.size()- (b+1));
                }
                else return {};
                if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
                    s.remove_prefix(1);
                    s.remove_suffix(1);
                }
            return s;
        }
    }
    bool Filter::matches(const std::vector<std::string_view>& fields) const noexcept{
        if(col_in_ >= fields.size()) return false;
        if(const double* rhs = std::get_if<double>(&this->target_)){
            std::optional<double> col_ = parse_double(fields[col_in_]);
            if(col_ == std::nullopt) return false;
             return apply_op(op_, *col_, *rhs);
        }
        else if (const auto* rhs = std::get_if<std::string>(&target_)){
             std::string_view trimmed = trim(fields[col_in_]);
             return apply_op(op_, trimmed, *rhs);
        }
        return false;
    }
}
