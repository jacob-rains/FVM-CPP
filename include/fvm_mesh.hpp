#ifndef FVM_MESH_HPP_
#define FVM_MESH_HPP_

#include "fvm_point.hpp"

namespace FVM {

// Forward declaration of Mesh
class Mesh;

class Face {
public:
    /* Constructors */
    // Default
    Face() : mesh_(0), idx_(0), points_(0), owner_(0), neighbor_(-1) {}
    // Standard
    Face(const idx_t id, const std::vector<idx_t> pts)
    : mesh_(0), idx_(id), points_(pts), owner_(0), neighbor_(-1) {}

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get Point by local index
    const Point& get(const idx_t id) const;
    // Get global index of face
    FVM_INLINE idx_t idx() const { return this->idx_; }
    // Get list of global indices that define face
    FVM_INLINE const std::vector<idx_t>&
    point_ids() const { return this->points_; }
    // Get size of face (number of points)
    FVM_INLINE idx_t size() const { return this->points_.size(); }
    // Get centroid of face (must be processed first)
    const Point& centroid() const;
    // Get surface area vector of face (must be processed first)
    Point Sf() const;
    // Get area of face (must be processed first)
    fp_t area() const;
    // Get geometric diffusion coefficient
    FVM_INLINE fp_t
    geometric_diffusion() const { return this->geometric_diffusion_; }
    // Get face weighting factor
    FVM_INLINE fp_t face_weight() const { return this->face_weight_; }
    // Get owner id
    FVM_INLINE idx_t owner_id() const { return this->owner_; }
    // Get neighbor id
    FVM_INLINE sidx_t neighbor_id() const { return this->neighbor_; }
    // Check if face is a boundary face
    FVM_INLINE bool is_boundary() const { return this->neighbor_ == -1; }

    /* Setters */
    // Set pointer to parent mesh
    void set_mesh(Mesh* msh);
    // Set index
    void set_idx(const idx_t id) { this->idx_ = id; }
    // Set owner index
    void set_owner(const idx_t id) { this->owner_ = id; }
    // Set neighbor index
    void set_neighbor(const sidx_t id) { this->neighbor_ = id; }

    /* Operator overloads */
    // Get Point by local index.  Alias of get().
    FVM_INLINE const Point&
    operator[](const idx_t id) const { return this->get(id); }
    // Equality overloads
    bool operator==(const Face& other) const;
    FVM_INLINE bool
    operator!=(const Face& other) const { return !(*this == other); }

    /* Processor */
    // Process face by computing centroid and surface area
    void process() { this->process_owners_neighbors_();
                     this->compute_centroid_and_surface_area_(); }

private:
    /* Member variables */
    // Pointer to parent mesh, set by set_mesh()
    Mesh* mesh_;
    // Index of self in parent mesh's list of faces
    idx_t idx_;
    // List of indices that reference which points define the face
    std::vector<idx_t> points_;
    // Index of owner element
    idx_t owner_;
    // Index of neighbor element (-1 if a boundary face)
    sidx_t neighbor_;

    /* Member variables not normally initialized by constructor */
    // Centroid of face, computed in compute_centroid_and_surface_area_()
    Point centroid_;
    // Area of face, computed in compute_centroid_and_surface_area_()
    fp_t area_;
    /* TODO: Set these */
    // Geometric diffusion coefficient
    fp_t geometric_diffusion_ = 0;
    // Face weighting factor (contribution of owner element)
    fp_t face_weight_ = 0;
    
    /* Private processors */
    void compute_centroid_and_surface_area_();
    void process_owners_neighbors_();

    /* TODO: Implement these */
    // Compute geometric diffusion coefficient 
    // (must have owner_ and neighbor_ assigned)
    void compute_geometric_diffusion_();
    // Compute face weighting factor (must have owner_ and neighbor_ assigned)
    void compute_face_weight_();
};

class Element {
public:
    /* Constructors */
    // Default
    Element() : mesh_(0), idx_(0), faces_(0) {}
    // Standard
    Element(const idx_t id, const std::vector<idx_t> fcs)
    : mesh_(0), idx_(id), faces_(fcs), face_signs_(fcs.size(), -1) {}

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get Face by local index
    const Face& get(const idx_t id) const;
    // Get Point by local index (not in any particular order)
    const Point& get_point(const idx_t id) const;
    // Get global index of element
    FVM_INLINE idx_t idx() const { return this->idx_; }
    // Get list of global indices of faces in element
    FVM_INLINE const std::vector<idx_t>&
    face_ids() const { return this->faces_; }
    // Get list of global indices of points in element
    FVM_INLINE const std::vector<idx_t>&
    point_ids() const { return this->points_; }
    // Get size of element (number of faces)
    FVM_INLINE idx_t size() const { return this->faces_.size(); }
    // Get vector of face signs
    FVM_INLINE const std::vector<int>&
    face_signs() const { return this->face_signs_; }

    /* Setters */
    // Set pointer to parent mesh
    void set_mesh(Mesh* msh) { this->mesh_ = msh; }
    // Set index
    void set_idx(const idx_t id) { this->idx_ = id; }
    // Append face to element's face list
    void add_face(const idx_t id);

    /* Operator overloads */
    // Get Face by local index.  Alias of get().
    FVM_INLINE const Face&
    operator[](const idx_t id) const { return this->get(id); }
    // Equality overloads
    bool operator==(const Element& other) const;
    FVM_INLINE bool
    operator!=(const Element& other) const { return !(*this == other); }

    /* Processor */
    // Process element by collecting all defining points, and then
    // computing centroid and volume
    void 
    process() { this->collect_points_and_assign_face_signs_(); 
                this->compute_centroid_and_volume_(); }

private:
    /* Member variables */
    // Pointer to parent mesh, set by set_mesh()
    Mesh* mesh_;
    // Index of self in parent mesh's list of elements
    idx_t idx_;
    // List of indices that reference which faces define the element
    std::vector<idx_t> faces_;
    // Signs of each face.  1 if owner, -1 if neighbor
    std::vector<int> face_signs_;

    /* Member variables not normally initialized by constructor */
    // List of indices that reference which unique points define the element.
    // Computed by collect_points_()
    std::vector<idx_t> points_;
    // Centroid of element, computed in compute_centroid_and_volume_()
    Point centroid_;
    // Volume of element, computed in compute_centroid_and_volume_()
    fp_t volume_;

    /* Private processors */
    // Collect all points that define element without duplicates.
    void collect_points_and_assign_face_signs_();
    // Compute centroid and volume of element
    void compute_centroid_and_volume_();
};

class Mesh {
public:
    /* Constructors */
    // Default
    Mesh() : idx_(0), points_(0), faces_(0), elements_(0) {}
    // Standard
    Mesh(const idx_t idx, const std::vector<Point>& pts,
         const std::vector<Face>& fcs, const std::vector<Element>& elems,
         const std::vector<idx_t>& owner_ids, 
         const std::vector<idx_t>& neighbor_ids) 
    : idx_(idx), points_(pts), 
      faces_(fcs), elements_(elems), owner_ids_(owner_ids), 
      neighbor_ids_(neighbor_ids) { this->process(); }

    /* I/O */
    std::string to_string() const;

    /* Getters */
    // Get global index of mesh
    FVM_INLINE idx_t idx() const { return this->idx_; }
    FVM_INLINE idx_t num_points() const { return this->points_.size(); }
    FVM_INLINE idx_t num_faces() const { return this->faces_.size(); }
    FVM_INLINE idx_t num_elements() const { return this->elements_.size(); }
    // Get array of points
    FVM_INLINE const std::vector<Point>&
    points() const { return this->points_; }
    // Get array of faces
    FVM_INLINE const std::vector<Face>&
    faces() const { return this->faces_; }
    // Get array of elements
    FVM_INLINE const std::vector<Element>&
    elements() const { return this->elements_; }
    // Get array of elements
    FVM_INLINE const std::vector<idx_t>&
    owner_ids() const { return this->owner_ids_; }
    // Get array of elements
    FVM_INLINE const std::vector<idx_t>&
    neighbor_ids() const { return this->neighbor_ids_; }

    /* Setters */
    // Set array of points
    void set_points(const std::vector<Point>& points);
    // Set array of faces
    void set_faces(const std::vector<Face>& faces);
    // Set array of elements
    void set_elements(const std::vector<Element>& elements);
    // Set array of owners
    void set_owner_ids(const std::vector<idx_t>& owner_ids);
    // Set array of neighbors
    void set_neighbor_ids(const std::vector<idx_t>& neighbor_ids);

    /* Operator overloads */
    // Equality overloads
    bool operator==(const Mesh& other) const;
    FVM_INLINE bool
    operator!=(const Mesh& other) const { return !(*this == other); }

    /* Processor */
    // Process mesh by processing each face followed by processing each element
    void process() { this->process_faces_(); this->process_elements_(); };

private:
    /* Member variables */
    // Index of self in case multiple meshes are implemented in the future
    idx_t idx_;
    // Array of points that define the mesh
    std::vector<Point> points_;
    // Array of faces that define the mesh
    std::vector<Face> faces_;
    // Array of elements that define the mesh
    std::vector<Element> elements_;
    // Array of indices for owners and neighbors (just in case for now)
    std::vector<idx_t> owner_ids_;
    std::vector<idx_t> neighbor_ids_;

    /* Private processors */
    // Processes each child face
    void process_faces_();
    // Processes each child element
    void process_elements_();
};

}

extern std::ostream& operator<<(std::ostream& stream, const FVM::Face p);
extern std::ostream& operator<<(std::ostream& stream, const FVM::Element e);
extern std::ostream& operator<<(std::ostream& stream, const FVM::Mesh e);

#endif // FVM_MESH_HPP_