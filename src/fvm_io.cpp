// fvm_io.cpp: Source file implementing methods for input/output operations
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
#include "fvm_io.hpp"

using namespace FVM; // "fvm_io.hpp"

typedef boost::sregex_token_iterator regex_token_it;

static const boost::regex FLOAT_REGEX(FLOAT_PATTERN);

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
    return (line[0] == '(');
}

static bool
is_end(const std::string line) {
    return (line[0] == ')');
}

// Create a Point object from a list of three float values in string format
static Point
point_from_string_vector(const std::vector<std::string> float_list) {
    Point result((fp_t) std::stod(float_list[0]),
                 (fp_t) std::stod(float_list[1]),
                 (fp_t) std::stod(float_list[2]));
    return result;
}

static Face
face_from_string_vector(const idx_t id, const std::vector<std::string> id_list) {
    std::vector<idx_t> ids;
    // Start from i = 1 because the first match is the face size
    for (idx_t i = 1; i < id_list.size(); i++) {
        ids.push_back((idx_t) std::stoll(id_list[i]));
    }
    return Face(id, ids);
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
                string_vector = match_all_regex(FLOAT_REGEX, line);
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

std::vector<Face>
read_faces_file(const std::string polyMesh_dir) {
    std::string line;
    std::ifstream infile(polyMesh_dir + "faces");
    std::vector<Face> faces;
    std::vector<std::string> string_vector;

    if (infile.is_open()) {
        // Iterate until the start of the data occurs
        while (std::getline(infile, line)) {
            if (is_start(line)) {
                break;
            }
        }
        // Iterate by adding new faces to the output array.  End if the end of
        // data is reached
        idx_t face_id = 0;
        while (std::getline(infile, line)) {
            if (is_end(line)) {
                break;
            } else {
                string_vector = match_all_regex(FLOAT_REGEX, line);
                faces.push_back(face_from_string_vector(face_id, string_vector));
                face_id++;
            }
        }
        infile.close();
    } else {
        std::cerr << "Unable to open faces file." << std::endl;
        throw("Unable to open faces file.");
    }
    return faces;
}

std::vector<idx_t>
read_owner_file(const std::string polyMesh_dir) {
    std::string line;
    std::ifstream infile(polyMesh_dir + "owner");
    std::vector<idx_t> owners;
    std::vector<std::string> string_vector;

    if (infile.is_open()) {
        // Iterate until the start of the data occurs
        while (std::getline(infile, line)) {
            if (is_start(line)) {
                break;
            }
        }
        // Iterate by adding new owners to the output array.  End if the end of
        // data is reached
        while (std::getline(infile, line)) {
            if (is_end(line)) {
                break;
            } else {
                string_vector = match_all_regex(FLOAT_REGEX, line);
                owners.push_back((idx_t) std::stoll(string_vector[0]));
            }
        }
        infile.close();
    } else {
        std::cerr << "Unable to open owner file." << std::endl;
        throw("Unable to open owner file.");
    }
    return owners;
}

std::vector<idx_t>
read_neighbor_file(const std::string polyMesh_dir) {
    std::string line;
    std::ifstream infile(polyMesh_dir + "neighbour");
    std::vector<idx_t> neighbors;
    std::vector<std::string> string_vector;

    if (infile.is_open()) {
        // Iterate until the start of the data occurs
        while (std::getline(infile, line)) {
            if (is_start(line)) {
                break;
            }
        }
        // Iterate by adding new owners to the output array.  End if the end of
        // data is reached
        while (std::getline(infile, line)) {
            if (is_end(line)) {
                break;
            } else {
                string_vector = match_all_regex(FLOAT_REGEX, line);
                neighbors.push_back((idx_t) std::stoll(string_vector[0]));
            }
        }
        infile.close();
    } else {
        std::cerr << "Unable to open neighbour file." << std::endl;
        throw("Unable to open neighbour file.");
    }
    return neighbors;
}

Mesh
read_polyMesh(const std::string polyMesh_dir) {
    // Read points, owner, and neighbors, and faces files
    const std::vector<Point> points = read_points_file(polyMesh_dir);
    const std::vector<idx_t> owners = read_owner_file(polyMesh_dir);
    const std::vector<idx_t> neighbors = read_neighbor_file(polyMesh_dir);
    const std::vector<Face> faces = read_faces_file(polyMesh_dir);
    // Compute number of elements in mesh
    const idx_t num_elements = std::max(
        *(std::max_element(owners.begin(), owners.end())),
        *(std::max_element(neighbors.begin(), neighbors.end()))
    ) + 1;
    // Create element vector
    std::vector<Element> elements(num_elements);
    // Set each element index
    for (idx_t elem_i = 0; elem_i < elements.size(); elem_i++) {
        elements[elem_i].set_idx(elem_i);
    }
    // Assign faces to owner elements
    for (idx_t face_i = 0; face_i < owners.size(); face_i++) {
        elements[owners[face_i]].add_face(face_i);
    }
    // Assign faces to neighbor elements
    for (idx_t face_i = 0; face_i < neighbors.size(); face_i++) {
        elements[neighbors[face_i]].add_face(face_i);
    }
    return Mesh(0, points, faces, elements, owners, neighbors);
}
/* TODO: Implement these */
// std::vector<std::string
// read_boundary_file(const std::string polyMesh_dir) {

// }
