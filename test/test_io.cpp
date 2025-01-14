// #define PRINT_RESULTS
#include "test_common.hpp"
#include "fvm_io.hpp"

using FVM::idx_t;
using FVM::Point;
using FVM::Face;
using FVM::Element;
using FVM::float_pattern;
using FVM::vectors_equal;

static const boost::regex float_regex(float_pattern);
static const std::vector<Point> nonOrthogonal_points = {  
    Point(0, 1, 1),
    Point(0.5, 3, 1),
    Point(2.5, 4, 1),
    Point(3.5, 1.5, 1),
    Point(2, 0, 1),
    Point(6.75, 5, 1),
    Point(0, 1, 0),
    Point(0.5, 3, 0),
    Point(2.5, 4, 0),
    Point(3.5, 1.5, 0),
    Point(2, 0, 0),
    Point(6.75, 5, 0)
};
static const std::vector<Face> nonOrthogonal_faces = {
    Face(0, {2, 3, 9, 8}),
    Face(1, {0, 4, 3, 2, 1}),
    Face(2, {2, 3, 5}),
    Face(3, {0, 1, 7, 6}),
    Face(4, {1, 2, 8, 7}),
    Face(5, {3, 4, 10, 9}),
    Face(6, {4, 0, 6, 10}),
    Face(7, {5, 3, 9, 11}),
    Face(8, {2, 5, 11, 8}),
    Face(9, {6, 7, 8, 9, 10}),
    Face(10, {11, 9, 8})
};
// Both elements share face 0
static const std::vector<Element> nonOrthogonal_elements = {
    Element(0, {0, 1, 3, 4, 5, 6, 9}),
    Element(1, {0, 2, 7, 8})
};
static const std::vector<idx_t> nonOrthogonal_owners = {
    0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1
};
static const std::vector<idx_t> nonOrthogonal_neighbors = {
    1
};

static bool
print_regex_patterns(std::string file) {
    std::vector<std::string> matches;
    std::string line;

    std::ifstream infile(file);
    
    if (infile.is_open()) {
        while (std::getline(infile, line)) {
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
        TEST_DMSG("Unable to open " << file);
        return false;
    }

    return true;
}

static void
test_regex() {
    const std::string filepath = "inputs/";
    const std::string filename = "regextest.txt";
    bool test;

    TEST_DMSG("Regex pattern: " << FVM::float_pattern);
    test = print_regex_patterns(filepath + filename);
    TEST_DMSG("test_regex:");
    TEST_DMSG(test);
    assert((int) test);
}

static void
test_read_points_file() {
    const std::string polyMesh_dir = "inputs/nonOrthogonal/constant/polyMesh/";
    TEST_DMSG("test_read_points_file:");

    const std::vector<Point> result = read_points_file(polyMesh_dir);
    const std::vector<Point>& ans = nonOrthogonal_points;
    bool test = vectors_close(result, ans);

    TEST_DMSG(test);
    assert((int) test);
}

static void
test_read_faces_file() {
    const std::string polyMesh_dir = "inputs/nonOrthogonal/constant/polyMesh/";
    TEST_DMSG("test_read_faces_file:");

    const std::vector<Face> result = read_faces_file(polyMesh_dir);
    const std::vector<Face>& ans = nonOrthogonal_faces;
    bool test = vectors_equal(result, ans);
    TEST_DMSG(test);
    assert((int) test);
}

static void
test_read_owner_file() {
    const std::string polyMesh_dir = "inputs/nonOrthogonal/constant/polyMesh/";
    TEST_DMSG("test_read_owner_file:");

    const std::vector<idx_t> result = read_owner_file(polyMesh_dir);
    const std::vector<idx_t>& ans = nonOrthogonal_owners;
    bool test = vectors_equal(result, ans);
    TEST_DMSG(test);
    assert((int) test);
}

static void
test_read_neighbor_file() {
    const std::string polyMesh_dir = "inputs/nonOrthogonal/constant/polyMesh/";
    TEST_DMSG("test_read_neighbor_file:");

    const std::vector<idx_t> result = read_neighbor_file(polyMesh_dir);
    const std::vector<idx_t>& ans = nonOrthogonal_neighbors;
    bool test = vectors_equal(result, ans);
    TEST_DMSG(test);
    assert((int) test);
}


int 
main(void) {
    std::cout << "========= test_io =========" << std::endl;
    test_regex();
    test_read_points_file();
    test_read_faces_file();
    test_read_owner_file();
    test_read_neighbor_file();
    std::cout << "===== test_io: PASSED =====" << std::endl;

    return 0;
}