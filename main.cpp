#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <boost/regex.hpp>

typedef boost::sregex_token_iterator boost_it;

static const std::string filepath = "./";
static const std::string filename = "regextest.txt";
static const std::string float_pattern = "\\d+\\.?\\d*";
static const boost::regex float_re(float_pattern);

std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text) {
    boost_it match_iterator(text.begin(), text.end(), reg, 0);
    boost_it end;
    std::vector<std::string> matches;
    for (; match_iterator != end; ++match_iterator) {
        matches.push_back(*match_iterator);
    }
    return matches;
}



int 
main(int argc, char* argv[]) {
    std::string line;
    std::ifstream infile(filepath + filename);
    std::vector<std::string> matches;

    std::cout << "Regex pattern: " << float_pattern << std::endl;
    if (infile.is_open()) {
        while (getline(infile, line)) {
            std::cout << line << std::endl;
            matches = match_all_regex(float_re, line);
            if (matches.size() > 0) {
                std::cout << matches.size() << " matches" << std::endl;
                for (std::size_t i = 0; i < matches.size(); i++) {
                    std::cout << matches[i] << std::endl;
                }
            } else {
                std::cout << "No matches" << std::endl;
            }
        }
        infile.close();
    } else {
        std::cout << "Unable to open " << filepath << std::endl;
    }

    return 0;
}