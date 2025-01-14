#ifndef FVM_IO_HPP_
#define FVM_IO_HPP_

#include <fstream>
#include <boost/regex.hpp>
#include "fvm_mesh.hpp"

namespace FVM {

typedef boost::sregex_token_iterator boost_token_it;
static const std::string float_pattern = "\\d+\\.?\\d*";

// Take a regular expression "reg", sample text "text", find all matches,
// and return a string vector containing all matches
std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text) {
    boost_token_it match_iterator(text.begin(), text.end(), reg, 0);
    boost_token_it end;
    std::vector<std::string> matches;
    for (; match_iterator != end; ++match_iterator) {
        matches.push_back(*match_iterator);
    }
    return matches;
}

}

#endif // FVM_IO_HPP_