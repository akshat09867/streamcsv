#include "streamcsv/filter.hpp"
#include "streamcsv/processor.hpp"
#include "streamcsv/csv_parser.hpp"

#include <iostream>
#include<charconv>
#include<cstddef>
#include<string_view>
#include<optional>
#include<string>
#include<exception>

namespace{
   std::optional<std::size_t> parse_index(std::string_view sv){
       size_t value{};
       auto [ptr, ec] = std::from_chars(sv.data(), sv.data()+sv.size(), value);
       if(ec==std::errc() && ptr==sv.data()+sv.size()) return value;
       return std::nullopt;
   }
   std::optional<streamcsv::FilterOp> parse_op(std::string_view sv){
       if(sv=="eq") return streamcsv::FilterOp::Eq;
       else if(sv=="gt") return streamcsv::FilterOp::Gt;
       else if(sv=="ge") return streamcsv::FilterOp::Ge;
       else if(sv=="lt") return streamcsv::FilterOp::Lt;
       else if(sv=="le") return streamcsv::FilterOp::Le;
       else if(sv=="ne") return streamcsv::FilterOp::Ne;
       return std::nullopt;
   }
   void print_opt(std::string_view label, std::optional<double> val){
       std::cout << label << ": ";
           if (val.has_value()) {
               std::cout << *val << '\n';
           } else {
               std::cout << "N/A\n";
           }
   }

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: streamcsv <file_path>\n";
        return 1;
    }
    std::string file_path;
    streamcsv::QueryConfig config;
   for(int i=1; i<argc; i++){
       std::string_view arg= argv[i];
       if(arg== "-h" || arg== "--help"){
           std::cout << "Usage: streamcsv <file_path> [--header] [--col <idx>] "
                                    "[--delimiter <char>] [--filter <col> <op> <val>]\n";
           return 0;
       }
       else if(arg == "--header") config.has_header_=true;
       else if(arg=="--col"){
           if(i+1>=argc) {
               std::cerr << "Error: --col requires an index\n";
               return 1;
           }
           auto col = parse_index(argv[++i]);
           if (!col) {
                std::cerr << "Error: invalid column index\n";
                return 1;
            }
           config.target_col_ = *col;
       }
       else if (arg == "--delimiter" || arg == "-d") {
                   if (i + 1 >= argc) {
                       std::cerr << "Error: --delimiter requires a character\n";
                       return 1;
                   }
                   std::string_view delim = argv[++i];
                   if (delim == "\\t") {
                       config.delimiter_ = '\t';
                   } else if (delim.size() == 1) {
                       config.delimiter_ = delim[0];
                   } else {
                       std::cerr << "Error: delimiter must be a single character\n";
                       return 1;
                   }
               }
       else if(arg=="--filter"){
           if (i + 3 >= argc) {
                           std::cerr << "Error: --filter requires <col> <op> <val>\n";
                           return 1;
                       }
           auto col = parse_index(argv[++i]);
           auto op=parse_op(argv[++i]);
           std::string_view raw_val= argv[++i];
           if (!col || !op) {
                std::cerr << "Error: invalid filter column or operator\n";
                return 1;
            }
           streamcsv::Filter filter;
           filter.col_in_ = *col;
           filter.op_=*op;
           if (auto num_val = streamcsv::parse_double(raw_val)) {
                           filter.target_ = *num_val;
            } else {
                filter.target_ = std::string(raw_val);
                }
           config.filter_ = filter;
       }
       else if (arg.starts_with('-')) {
               std::cerr << "Unknown flag: " << arg << '\n';
               return 1;
           } else {
               if (!file_path.empty()) { return 1; }
               file_path = arg;
           }
   }
   try{
       if(file_path.empty()){
          std::cerr<<"File path not found";
         return 1;
       }
      streamcsv::SummaryStats st = streamcsv::process_file(file_path, config);
      print_opt("Mean", st.mean());
      print_opt("Invalid", st.invalid_count());
   }
   catch(const std::exception& err){
       std::cout<<err.what();
   }

    return 0;
}
