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

static std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text) {
    boost_it match_iterator(text.begin(), text.end(), reg, 0);
    boost_it end;
    std::vector<std::string> matches;
    for (; match_iterator != end; ++match_iterator) {
        matches.push_back(*match_iterator);
    }
    return matches;
}

static void
print_regex_patterns(std::string file) {
    std::vector<std::string> matches;
    std::string line;

    std::ifstream infile(file);
    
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
}

int 
main(int argc, char* argv[]) {
    std::string line;
    std::string errmsg;
    if (argc == 1) {
        errmsg = "No input files...";
        std::cerr << errmsg << std::endl;
        throw(errmsg);
    } else if (argc > 2) {
        errmsg = "Too many input files (" + std::to_string(argc - 1)
               + ").  Only one is needed...";
        std::cerr << errmsg << std::endl;
        throw(errmsg);
    } else {
        std::cout << "Regex pattern: " << float_pattern << std::endl;
        print_regex_patterns(argv[1]);
    }

    return 0;
}