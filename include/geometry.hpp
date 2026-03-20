// Include once.
#pragma once

// Dependencies
#include "common.hpp"

// Contains important geometric functions.
namespace geometry {
    // Contains a class representing a triangle.
    class Triangle {
        public:
            Point a, b, c;
        
        Triangle(Point a, Point b, Point c) {
            this->a = a;
            this->b = b;
            this->c = c;
        }
    };

    // Tries to add a point at the center of the polygon to resolve obtuse triangles.
    bool try_polygon_center(CDT& cdt, FaceHandle const& f, Polygon const& boundary);
    
    // Checks if an edge is bounded.
    bool is_bounded(CDT const& cdt, EdgeHandle const& e, Polygon const& boundary);
    
    // Finds if a triangle is obtuse.
    bool is_obtuse(FaceHandle const& handle);

    // Flips the adjacent edge of f1, f2.
    bool flip(CDT& cdt, EdgeHandle const& edge, Polygon const& boundary);

    // Finds the number of obtuse triangles.
    int obtuse_triangle_count(CDT const& cdt, Polygon const& boundary);

    // Checks if the face is bounded.
    bool is_bounded(CDT const& cdt, FaceHandle const& f, Polygon const& boundary);

    // Finds the largest edge of the triangle.
    int largest_edge(FaceHandle const& handle);

    // Tries to add a midpoint to resolve obtuse triangles..
    bool try_mid_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary);

    // Tries to add a projection point to resolve obtuse triangles..
    bool try_projection_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary);

    // Tries to add a point at the circumcenter.
    bool try_circumcenter_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary);

    // Tries to add a point at the centroid.
    bool try_centroid_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary);
    
    // Trys to add a point at the orthocenter.
    bool try_orthocenter_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary);

    // Tries to do an edge flip.
    bool try_edge_flip(CDT& cdt, FaceHandle const& f, Polygon const& boundary);

    // Adds the mid point of the triangle to the triangulation.
    void add_mid_point(CDT& cdt, FaceHandle const& f);

    // Adds a point at the projection of the largest edge.
    void add_projection_point(CDT& cdt, FaceHandle const& f);

    // Adds a point at the circumcenter of the triangle.
    void add_circumcenter_point(CDT& cdt, FaceHandle const& f);

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point(CDT& cdt, Triangle const& t, Polygon const& boundary);

    // Finds all the obtuse triangles.
    queue<Triangle> get_obtuse_triangles(CDT const& cdt, Polygon const& boundary);
    
    // Finds all the obtuse triangles.
    vector<Triangle> get_obtuse_triangles_vector(CDT const& cdt, Polygon const& boundary);

    // Adds a point at the centroid of the triangle.
    void add_centroid_point(CDT& cdt, FaceHandle const& f);

    // Adds a point at the centroid of the triangle.
    void add_centroid_point(CDT& cdt, Triangle const& t);

    // Adds the mid point of the triangle to the triangulation.
    void add_mid_point(CDT& cdt, Triangle const& t);

    // Adds a point at the projection of the largest edge.
    void add_projection_point(CDT& cdt, Triangle const& t);

    // Finds the point that is opposite to the largest edge.
    Point largest_edge_point(Triangle const& t);

    // Gets the r value.
    double get_r_value(FaceHandle const& f);

    // Returns a hashtable with the heuristic values.
    std::map<std::string, double> get_h_values(CDT cdt, FaceHandle const& f, Polygon const& boundary);
    
    // Tries to add a point at the center of the polygon formed by the triangle and it's neighbor.
    bool add_polygon_center_point_no_flip(CDT& cdt_original, Triangle const& t, Polygon const& boundary);

    // Adds the mid point of the triangle's largest edge.
    void add_mid_point_no_flip(CDT& cdt, Triangle const& t);

    // Adds the projection point of the triangle's largest edge.
    bool add_projection_point_no_flip(CDT& cdt, Triangle const& t);

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, Triangle const& t, Polygon const& boundary);

    // Adds a point at the centroid of the triangle.
    void add_centroid_point_no_flip(CDT& cdt, Triangle const& t); 

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, Triangle const& t, Polygon const& boundary);

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, FaceHandle const& f, Polygon const& boundary, std::vector<Point>& steiner_points);

    // Finds a face containing a constraint.
    bool find_and_remove_constraint(CDT& cdt, Point const& p1, Point const& p2);

    // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, Triangle const& t, std::vector<Point>& steiner_points);

    // Finds all the obtuse triangles.
    vector<FaceHandle> get_all_obtuse_triangles(CDT const& cdt, Polygon const& boundary);

     // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, std::vector<Point>& steiner_points);

    // Adds the mid point of the triangle to the triangulation with no flips.
    void add_mid_point_no_flip(CDT& cdt, FaceHandle const& f);

    // Adds a point at the polygon center of two obtuse triangles.
    bool add_polygon_center_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, Polygon const& boundary);

     // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle);

    // Adds a point at the centroid of the triangle.
    void add_centroid_point_no_flip(CDT& cdt, FaceHandle const& f);

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, Polygon const& boundary);

    // Adds a random point on the heigh of the triangle.
    void add_random_point_on_height(CDT& cdt, FaceHandle const& f);

    void add_random_point_on_mid_segment(CDT& cdt, FaceHandle const& f);
}