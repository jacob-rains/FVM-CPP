#include "test_common.hpp"
#include "fvm_io.hpp"

static const boost::regex float_regex(FVM::float_pattern);
static const std::string filepath = "inputs/";
static const std::string filename = "regextest.txt";

static bool
print_regex_patterns(std::string file) {
    std::vector<std::string> matches;
    std::string line;

    std::ifstream infile(file);
    
    if (infile.is_open()) {
        while (getline(infile, line)) {
            TEST_DMSG(line);
            matches = match_all_regex(float_regex, line);
            if (matches.size() > 0) {
                TEST_DMSG(matches.size() << " matches");
                for (std::size_t i = 0; i < matches.size(); i++) {
                    TEST_DMSG(matches[i]);
                }
            } else {
                TEST_DMSG("No matches");
            }
        }
        infile.close();
    } else {
        TEST_DMSG("Unable to open " << filepath);
        return false;
    }

    return true;
}

static void
test_regex() {
    std::string line;
    std::string errmsg;
    bool result;
    TEST_DMSG("Regex pattern: " << FVM::float_pattern);
    result = print_regex_patterns(filepath + filename);
    assert((int) result);
}

int 
main(void) {
    std::cout << "========= test_regex =========" << std::endl;
    test_regex();
    std::cout << "===== test_regex: PASSED =====" << std::endl;

    return 0;
}