#include "fvm_io.hpp"

using namespace FVM;

typedef boost::sregex_token_iterator regex_token_it;

static const boost::regex float_regex(float_pattern);

std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text) {
    regex_token_it match_iterator(text.begin(), text.end(), reg, 0);
    regex_token_it end;
    std::vector<std::string> matches;
    for (; match_iterator != end; ++match_iterator) {
        matches.push_back(*match_iterator);
    }
    return matches;
}

// Static helper functions
static bool
is_start(const std::string line) {
    return (line[0] == '(') && (line[line.length()-1] == '\n');
}

static bool
is_end(const std::string line) {
    return (line[0] == ')') && (line[line.length()-1] == '\n');
}

static Point
point_from_string_vector(const std::vector<std::string> float_list) {
    Point result((fp_t) std::stod(float_list[0]),
                 (fp_t) std::stod(float_list[1]),
                 (fp_t) std::stod(float_list[2]));
    return result;
}

// polyMesh_dir should have trailing /
std::vector<Point>
read_points_file(const std::string polyMesh_dir) {
    std::string line;
    std::ifstream infile(polyMesh_dir + "points");
    std::vector<Point> points;
    std::vector<std::string> string_vector;
    if (infile.is_open()) {
        // Iterate until the start of the data occurs
        while (std::getline(infile, line)) {
            if (is_start(line)) {
                break;
            }
        }
        // Iterate by adding new points to the output array.  End if the end of
        // data is reached
        while (std::getline(infile, line)) {
            if (is_end(line)) {
                break;
            } else {
                string_vector = match_all_regex(float_regex, line);
                points.push_back(point_from_string_vector(string_vector));
            }
        }
        infile.close();
    } else {
        std::cerr << "Unable to open points file." << std::endl;
        throw("Unable to open points file.");
    }
    return points;
}
/* TODO: Implement these */
// std::vector<Face>
// read_faces_file(const std::string polyMesh_dir) {

// }
// std::vector<idx_t>
// read_owner_file(const std::string polyMesh_dir) {

// }
// std::vector<sidx_t>
// read_neighbor_file(const std::string polyMesh_dir) {

// }
// std::vector<std::string
// read_boundary_file(const std::string polyMesh_dir) {

// }