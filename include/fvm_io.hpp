#ifndef FVM_IO_HPP_
#define FVM_IO_HPP_

#include <fstream>
#include <boost/regex.hpp>
#include "fvm_mesh.hpp"

namespace FVM {

static const std::string float_pattern = "\\d+\\.?\\d*";

// Take a regular expression "reg", sample text "text", find all matches,
// and return a string vector containing all matches

/* TODO: Implement these */
// std::vector<idx_t> read_owner_file(const std::string polyMesh_dir);
// std::vector<sidx_t> read_neighbor_file(const std::string polyMesh_dir);
// std::vector<std::string> read_boundary_file(const std::string polyMesh_dir);

}

extern std::vector<FVM::Point>
read_points_file(const std::string polyMesh_dir);

extern std::vector<FVM::Face>
read_faces_file(const std::string polyMesh_dir);

extern std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text);

#endif // FVM_IO_HPP_