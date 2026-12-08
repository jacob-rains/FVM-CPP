// test_common.hpp: Header file defining test points, faces, and elements used 
// for multiple unit tests.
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
// I'm aware that it isn't all randomized, but perfection is the enemy of progress
#ifndef TEST_COMMON_HPP_
#define TEST_COMMON_HPP_

#include "fvm.hpp"
#include "testing.hpp"

static FVM::Point P1(-0.6169611, 0.24421754, -0.12454452); // Point 0
static FVM::Point P2(0.57071717, 0.55995162, -0.45481479); // Point 1
static FVM::Point P3(-0.44707149, 0.60374436, 0.91627871); // Point 2
static FVM::Point P4(-0.88436546, 0.50199025, 1.08805746); // Point 3

// Construct face from point indices
static std::vector<FVM::idx_t> F1_vec = {0, 1, 2, 3};
static FVM::Face tmp_F1(0, F1_vec);
// Construct element from face index
static std::vector<FVM::idx_t> E1_vec = {0};
static FVM::Element tmp_E1(0, E1_vec);
// Construct object arrays for mesh (note that this copies the existing objects)
// so any changes done to these or the mesh that uses them won't be propagated
static std::vector<FVM::Point> points = {P1, P2, P3, P4};
static std::vector<FVM::Face> faces = {tmp_F1};
static std::vector<FVM::Element> elements = {tmp_E1};
static std::vector<FVM::idx_t> owners = {0};
static std::vector<FVM::idx_t> neighbors = {1};

// Construct mesh
static FVM::Mesh M1(0, points, faces, elements, owners, neighbors);
static const FVM::Face& F1 = M1.faces()[0];
static const FVM::Element& E1 = M1.elements()[0];
static const FVM::fp_t S1 = 0.7518652694841894;

#ifndef INPUT_DIR_DEFINED
#define INPUT_DIR_DEFINED
static const std::string INPUT_DIR = "inputs/";
#endif // INPUT_DIR

// Location of polymesh
static const std::string POLYMESH_DIR = INPUT_DIR + "nonOrthogonal/constant/polyMesh/";

#endif // TEST_COMMON_HPP_
