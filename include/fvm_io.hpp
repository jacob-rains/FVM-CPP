// fvm_io.cpp: Header file defining methods for input/output operations
//
// Copyright (C) 2026  Jacob Rains
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.
#ifndef FVM_IO_HPP_
#define FVM_IO_HPP_

#include <fstream>
#include <boost/regex.hpp>
#include "fvm_mesh.hpp"

namespace FVM {

static const std::string FLOAT_PATTERN = "\\d+\\.?\\d*";

/* TODO: Implement these */
// std::vector<std::string> read_boundary_file(const std::string polyMesh_dir);

}

extern std::vector<FVM::Point>
read_points_file(const std::string polyMesh_dir);

extern std::vector<FVM::Face>
read_faces_file(const std::string polyMesh_dir);

extern std::vector<FVM::idx_t>
read_owner_file(const std::string polyMesh_dir);

extern std::vector<FVM::idx_t>
read_neighbor_file(const std::string polyMesh_dir);

extern FVM::Mesh
read_polyMesh(const std::string polyMesh_dir);

// Take a regular expression "reg", sample text "text", find all matches,
// and return a string vector containing all matches
extern std::vector<std::string>
match_all_regex(const boost::regex& reg, const std::string& text);

#endif // FVM_IO_HPP_
