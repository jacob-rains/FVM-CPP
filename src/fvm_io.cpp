#include "fvm_io.hpp"

using namespace FVM;

typedef boost::sregex_token_iterator regex_token_it;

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

/* TODO: Implement these */
// std::vector<Point>
// read_points_file(const std::string polyMesh_dir) {

// }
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