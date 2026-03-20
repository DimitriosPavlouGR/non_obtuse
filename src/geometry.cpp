// Dependencies.
#include "../include/geometry.hpp"

// Implementation of geometry's functions.
namespace geometry {
    // Finds if a triangle is obtuse.
    bool is_obtuse(FaceHandle const& handle) {
        //
        // A triangle is obtuse if and only if a^2 > b^2+c^2, for some combination of it's vertices.
        //

        // The vertices of the triangle.
        VertexHandle v1 = handle->vertex(0);
        VertexHandle v2 = handle->vertex(1);
        VertexHandle v3 = handle->vertex(2);

        // Calculates the squared lengthes of the edges.
        if (CGAL::angle(v1->point(), v2->point(), v3->point()) == CGAL::OBTUSE) return true;
        if (CGAL::angle(v2->point(), v1->point(), v3->point()) == CGAL::OBTUSE) return true;
        if (CGAL::angle(v1->point(), v3->point(), v2->point()) == CGAL::OBTUSE) return true;
        return false;

    }

    // Checks if a face is outside the region of boundary.
    bool is_bounded(CDT const& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the face is infinite.
        if (cdt.is_infinite(f)) {
            return false;
        }

        // Checks if the mid point of every edge is outside the region of boundary.
        for (int i = 0; i < 3; i++) {
            // Finds the mid point of the edge.
            Point mid = CGAL::midpoint(f->vertex(i)->point(), f->vertex((i+1)%3)->point());

            // Checks if the mid point lies outside the region of boundary.
            if (boundary.bounded_side(mid) == CGAL::ON_UNBOUNDED_SIDE) return false;
        }

        // Accepts the face.
        return true;
    }

    // Checks if an edge is bounded.
    bool is_bounded(CDT const& cdt, EdgeHandle const& e, Polygon const& boundary) {
        // Gets the face and the edge.
        FaceHandle f = e.first;
        int i = e.second;

        // Finds the mid point of the edge.
        Point mid = CGAL::midpoint(f->vertex(f->cw(i))->point(), f->vertex(f->ccw(i))->point());

        // Checks if the mid point lies outside the region of boundary.
        if (boundary.bounded_side(mid) == CGAL::ON_UNBOUNDED_SIDE) return false;

        // Accepts the face.
        return true;
    }
    
    // Finds the largest edge of the face / triangle.
    int largest_edge(FaceHandle const& handle) {
        // The vertices of the triangle.
        VertexHandle v1 = handle->vertex(0);
        VertexHandle v2 = handle->vertex(1);
        VertexHandle v3 = handle->vertex(2);
        
        // Calculates the squared lengthes of the edges.
        auto c = CGAL::squared_distance(v1->point(), v2->point());
        auto a = CGAL::squared_distance(v2->point(), v3->point());
        auto b = CGAL::squared_distance(v3->point(), v1->point());
        
        if (a >= b && a >= c) return 0;
        if (b >= a && b >= c) return 1;
        if (c >= a && c >= b) return 2;
    }

    // Finds the largest edge of the face / triangle.
    int largest_edge(Triangle const& t) { 
        // Calculates the squared lengthes of the edges.
        auto c = CGAL::squared_distance(t.a, t.b);
        auto a = CGAL::squared_distance(t.b, t.c);
        auto b = CGAL::squared_distance(t.c, t.a);
        
        if (a >= b && a >= c) return 0;
        if (b >= a && b >= c) return 1;
        if (c >= a && c >= b) return 2;
    }

    // Finds the point that is opposite to the largest edge.
    Point largest_edge_point(Triangle const& t) { 
        // Calculates the squared lengthes of the edges.
        auto c = CGAL::squared_distance(t.a, t.b);
        auto a = CGAL::squared_distance(t.b, t.c);
        auto b = CGAL::squared_distance(t.c, t.a);
        
        if (a >= b && a >= c) return t.a;
        if (b >= a && b >= c) return t.b;
        if (c >= a && c >= b) return t.c;
    }

    // Tries to do an edge flip.
    bool try_edge_flip(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) false;

        // It performs an edge flip if the triangle is bounded.
        for (int i = 0; i < 3; i++) {
            bool flip_happened = geometry::flip(cdt, EdgeHandle(f, i), boundary);

            // If an edge flip happened, the iterators are not up to date.
            if (flip_happened) return true;
        }

        // Returns if this strategy worked.
        return false;
    }

    // Tries to add a midpoint to resolve obtuse triangles..
    bool try_mid_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;

        int edge_id = geometry::largest_edge(f);
        Point mid = CGAL::midpoint(f->vertex(f->cw(edge_id))->point(), f->vertex(f->ccw(edge_id))->point());

        CDT cdt_copy(cdt);
        cdt_copy.insert(mid);

        // Checks if the midpoint resolved any obtuse triangles.
        if (geometry::obtuse_triangle_count(cdt_copy, boundary) < geometry::obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(mid);
            return true;
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }

    // Adds the mid point of the triangle to the triangulation.
    void add_mid_point(CDT& cdt, FaceHandle const& f) {
        // The largest edge.
        int edge_id = geometry::largest_edge(f);

        // Calculates the mid point
        Point mid = CGAL::midpoint(f->vertex(f->cw(edge_id))->point(), f->vertex(f->ccw(edge_id))->point());

        // Adds the point to the triangulation.
        cdt.insert_no_flip(mid);
    }

    // Adds the mid point of the triangle to the triangulation.
    void add_mid_point(CDT& cdt, Triangle const& t) {
        // The largest edge.
        int edge_id = geometry::largest_edge(t);

        Point c;

        // Finds and inserts the mid point to the triangulation.
        if (edge_id == 0) {
            cdt.insert(CGAL::midpoint(t.b, t.c));
        } else if (edge_id == 1) {
            cdt.insert(CGAL::midpoint(t.a, t.c));
        } else {
            cdt.insert(CGAL::midpoint(t.a, t.b));
        }
    }

    // Adds the mid point of the triangle to the triangulation with no flips.
    void add_mid_point_no_flip(CDT& cdt, Triangle const& t) {
        // The largest edge.
        int edge_id = geometry::largest_edge(t);

        // This is going to be the mid point.
        Point c;

        // Finds and inserts the mid point to the triangulation.
        if (edge_id == 0) {
            c = CGAL::midpoint(t.b, t.c);
            cdt.insert_no_flip(CGAL::midpoint(t.b, t.c));
        } else if (edge_id == 1) {
            c = CGAL::midpoint(t.a, t.c);
            cdt.insert_no_flip(CGAL::midpoint(t.a, t.c));
        } else {
            c = CGAL::midpoint(t.a, t.b);
            cdt.insert_no_flip(CGAL::midpoint(t.a, t.b));
        }
    }

    // Adds the mid point of the triangle to the triangulation with no flips.
    void add_mid_point_no_flip(CDT& cdt, FaceHandle const& f) {
        // The largest edge.
        int edge_id = geometry::largest_edge(f);

        // This is going to be the mid point.
        Point c = CGAL::midpoint(f->vertex(f->ccw(edge_id))->point(), f->vertex(f->cw(edge_id))->point());

        // Inserts the mid point to the triangulation.
        cdt.insert_no_flip(c);
    }

    // Tries to add a projection point to resolve obtuse triangles..
    bool try_projection_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {                
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;

        // Tries to add a projection to any edge.
        for (int i = 0; i < 3; i++) {
            int edge_id = i;
            Point a = f->vertex(f->cw(edge_id))->point();
            Point b = f->vertex(f->ccw(edge_id))->point();
            Point p = f->vertex(edge_id)->point();

            Line l(a, b);
            Point c = l.projection(p);
            CDT cdt_copy(cdt);
            cdt_copy.insert(c);

            // Checks if the projection resolved any obtuse triangles.
            if (geometry::obtuse_triangle_count(cdt_copy, boundary) < geometry::obtuse_triangle_count(cdt, boundary)) {
                cdt.insert(c);
                return true;
            }
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }

    // Adds a point at the projection of the largest edge.
    void add_projection_point(CDT& cdt, FaceHandle const& f) {  
        // Id of largest edge.              
        int edge_id = geometry::largest_edge(f);

        // Points that form the triangle.
        Point a = f->vertex(f->cw(edge_id))->point();
        Point b = f->vertex(f->ccw(edge_id))->point();
        Point p = f->vertex(edge_id)->point();

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);
            
        // Adds a steiner there.
        cdt.insert_no_flip(c);
    }

    // Adds a point at the projection of the largest edge.
    void add_projection_point(CDT& cdt, Triangle const& t) {  
        // Id of largest edge.              
        int edge_id = geometry::largest_edge(t);

        // The points of the triangle.
        Point a;
        Point b;
        Point p;

        // Finds which point is which.
        if (edge_id == 0) {
            p = t.a;
            a = t.b;
            b = t.c;
        } else if (edge_id == 1) {
            p = t.b;
            a = t.c;
            b = t.a;
        } else if (edge_id == 2) {
            p = t.c;
            a = t.b;
            b = t.a;
        }

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);
            
        // Adds a steiner there.
        cdt.insert(c);
    }

    // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, Triangle const& t) {  
        // Looks for the triangle that has these specific vertices.
        FaceHandle obtuse_triangle;
        bool found = false;
        
        // Goes through all the faces.
        for (auto f = cdt.finite_faces_begin(); f != cdt.finite_faces_end(); f++) {
            // Assumes that the face handle wasn't found.
            bool found_a = false, found_b = false, found_c = false;

            // Goes through different congurations.
            for (int i = 0; i < 3; i++) {
                // Checks if the points are part of the face.
                if (f->vertex(i)->point() == t.a) found_a = true;
                if (f->vertex(i)->point() == t.b) found_b = true;
                if (f->vertex(i)->point() == t.c) found_c = true;

                // Checks if the face was found.
                if (found_a && found_b && found_c) {
                    found = true;
                    obtuse_triangle = f;
                }
            }
        }

        // Checks if the face was found.
        if (!found) return false;

        // Id of largest edge.              
        int largest = geometry::largest_edge(obtuse_triangle);

        // The points of the triangle.
        Point a = obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point();
        Point b = obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point();
        Point p = obtuse_triangle->vertex(largest)->point();

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);

        // Holds the constraints added.
        std::vector<std::pair<Point, Point>> constraints;

        // Checks if the largest edge is constrained.
        if (!obtuse_triangle->is_constrained(largest)) {
            cdt.insert_constraint_no_flip(a, b);
            constraints.push_back(std::make_pair(a, c));
            constraints.push_back(std::make_pair(b, c));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->ccw(largest))) {
            cdt.insert_constraint_no_flip(a, p);
            constraints.push_back(std::make_pair(a, p));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->cw(largest))) {
            cdt.insert_constraint_no_flip(b, p);
            constraints.push_back(std::make_pair(b, p));
        }

        // Adds the projection segment as a constraint.
        cdt.insert_constraint_no_flip(p, c);
        constraints.push_back(std::make_pair(p, c));

        // Removes the constraints one by one.
        for (auto constraint : constraints) {
            find_and_remove_constraint(cdt, constraint.first, constraint.second);
        }

        // Returns true since the point was added.
        return true;
    }

    // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, Triangle const& t, std::vector<Point>& steiner_points) {  
        // Looks for the triangle that has these specific vertices.
        FaceHandle obtuse_triangle;
        bool found = false;
        
        // Goes through all the faces.
        for (auto f = cdt.finite_faces_begin(); f != cdt.finite_faces_end(); f++) {
            // Assumes that the face handle wasn't found.
            bool found_a = false, found_b = false, found_c = false;

            // Goes through different congurations.
            for (int i = 0; i < 3; i++) {
                // Checks if the points are part of the face.
                if (f->vertex(i)->point() == t.a) found_a = true;
                if (f->vertex(i)->point() == t.b) found_b = true;
                if (f->vertex(i)->point() == t.c) found_c = true;

                // Checks if the face was found.
                if (found_a && found_b && found_c) {
                    found = true;
                    obtuse_triangle = f;
                }
            }
        }

        // Checks if the face was found.
        if (!found) return false;

        // Id of largest edge.              
        int largest = geometry::largest_edge(obtuse_triangle);

        // The points of the triangle.
        Point a = obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point();
        Point b = obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point();
        Point p = obtuse_triangle->vertex(largest)->point();

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);

        // Holds the constraints added.
        std::vector<std::pair<Point, Point>> constraints;

        // Checks if the largest edge is constrained.
        if (!obtuse_triangle->is_constrained(largest)) {
            cdt.insert_constraint_no_flip(a, b);
            constraints.push_back(std::make_pair(a, c));
            constraints.push_back(std::make_pair(b, c));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->ccw(largest))) {
            cdt.insert_constraint_no_flip(a, p);
            constraints.push_back(std::make_pair(a, p));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->cw(largest))) {
            cdt.insert_constraint_no_flip(b, p);
            constraints.push_back(std::make_pair(b, p));
        }

        // Adds the projection segment as a constraint.
        cdt.insert_constraint_no_flip(p, c);
        constraints.push_back(std::make_pair(p, c));

        // Removes the constraints one by one.
        for (auto constraint : constraints) {
            find_and_remove_constraint(cdt, constraint.first, constraint.second);
        }

        // Adds the steiner to the list of steiner points.
        steiner_points.push_back(p);

        // Returns true since the point was added.
        return true;
    }

    // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, std::vector<Point>& steiner_points) {  
        // Id of largest edge.              
        int largest = geometry::largest_edge(obtuse_triangle);

        // The points of the triangle.
        Point a = obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point();
        Point b = obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point();
        Point p = obtuse_triangle->vertex(largest)->point();

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);

        // Holds the constraints added.
        std::vector<std::pair<Point, Point>> constraints;

        // Checks if the largest edge is constrained.
        if (!obtuse_triangle->is_constrained(largest)) {
            cdt.insert_constraint_no_flip(a, b);
            constraints.push_back(std::make_pair(a, c));
            constraints.push_back(std::make_pair(b, c));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->ccw(largest))) {
            cdt.insert_constraint_no_flip(a, p);
            constraints.push_back(std::make_pair(a, p));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->cw(largest))) {
            cdt.insert_constraint_no_flip(b, p);
            constraints.push_back(std::make_pair(b, p));
        }

        // Adds the projection segment as a constraint.
        cdt.insert_constraint_no_flip(p, c);
        constraints.push_back(std::make_pair(p, c));

        // Removes the constraints one by one.
        for (auto constraint : constraints) {
            find_and_remove_constraint(cdt, constraint.first, constraint.second);
        }

        // Adds the steiner to the list of steiner points.
        steiner_points.push_back(p);

        // Returns true since the point was added.
        return true;
    }

     // Adds a point at the projection of the largest edge.
    bool add_projection_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle) {  
        // Id of largest edge.              
        int largest = geometry::largest_edge(obtuse_triangle);

        // The points of the triangle.
        Point a = obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point();
        Point b = obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point();
        Point p = obtuse_triangle->vertex(largest)->point();

        // Line that contains a,b.
        Line l(a, b);

        // Calculates the projection point.
        Point c = l.projection(p);

        // Holds the constraints added.
        std::vector<std::pair<Point, Point>> constraints;

        // Checks if the largest edge is constrained.
        if (!obtuse_triangle->is_constrained(largest)) {
            cdt.insert_constraint_no_flip(a, b);
            constraints.push_back(std::make_pair(a, c));
            constraints.push_back(std::make_pair(b, c));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->ccw(largest))) {
            cdt.insert_constraint_no_flip(a, p);
            constraints.push_back(std::make_pair(a, p));
        }

        // Checks if the other side is constrained.
        if (!obtuse_triangle->is_constrained(obtuse_triangle->cw(largest))) {
            cdt.insert_constraint_no_flip(b, p);
            constraints.push_back(std::make_pair(b, p));
        }

        // Adds the projection segment as a constraint.
        cdt.insert_constraint_no_flip(p, c);
        constraints.push_back(std::make_pair(p, c));

        // Removes the constraints one by one.
        for (auto const& constraint : constraints) {
            find_and_remove_constraint(cdt, constraint.first, constraint.second);
        }

        // Returns true since the point was added.
        return true;
    }

    // Finds all the obtuse triangles.
    queue<Triangle> get_obtuse_triangles(CDT const& cdt, Polygon const& boundary) {
        // This queue will hold all the obtuse triangles.
        queue<Triangle> obtuse_triangles;

        // Goes all through the finite faces.
        for (auto f : cdt.finite_face_handles()) {
            // Checks if the face is bounded and obtuse.
            if (is_bounded(cdt, f, boundary) && is_obtuse(f)) {
                // Adds it to the queue.
                obtuse_triangles.push(Triangle(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));
            }
        }

        // Returns the obtuse triangles.
        return obtuse_triangles;
    }

    // Finds all the obtuse triangles.
    vector<Triangle> get_obtuse_triangles_vector(CDT const& cdt, Polygon const& boundary) {
        // This queue will hold all the obtuse triangles.
        vector<Triangle> obtuse_triangles;

        // Goes all through the finite faces.
        for (auto f : cdt.finite_face_handles()) {
            // Checks if the face is bounded and obtuse.
            if (is_bounded(cdt, f, boundary) && is_obtuse(f)) {
                // Adds it to the queue.
                obtuse_triangles.push_back(Triangle(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));
            }
        }

        // Returns the obtuse triangles.
        return obtuse_triangles;
    }
    
    // Finds all the obtuse triangles.
    vector<FaceHandle> get_all_obtuse_triangles(CDT const& cdt, Polygon const& boundary) {
        // This queue will hold all the obtuse triangles.
        vector<FaceHandle> obtuse_triangles;

        // Goes all through the finite faces.
        for (auto& f : cdt.finite_face_handles()) {
            // Checks if the face is bounded and obtuse.
            if (is_bounded(cdt, f, boundary) && is_obtuse(f)) {
                // Adds it to the queue.
                obtuse_triangles.push_back(f);
            }
        }

        // Returns the obtuse triangles.
        return obtuse_triangles;
    }

    // Tries to add a point at the center of the polygon to resolve obtuse triangles.
    bool try_polygon_center(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;
        // Checks every neighboring polygon.
        for (int i = 0; i < 3; i++) {
            FaceHandle neighbor = f->neighbor(i);
            if (!is_bounded(cdt, neighbor, boundary)) continue;
            Polygon poly;
            poly.push_back(f->vertex(i)->point());
            poly.push_back(f->vertex(f->cw(i))->point());
            for(int j = 0; j < 3; j++){
                if(neighbor->vertex(j)->point() != f->vertex(f->ccw(i))->point() 
                    && neighbor->vertex(j)->point() != f->vertex(f->cw(i))->point()){
                    poly.push_back(neighbor->vertex(j)->point());
                    break;
                }
            }
            poly.push_back(f->vertex(f->ccw(i))->point());

            // Center of the polygon.
            Point center = CGAL::centroid(poly[0], poly[1], poly[2], poly[3]);

            // Tries to insert the point in a copy of the traingulation.
            CDT cdt_copy(cdt);
            cdt_copy.insert(center);

            // Checks if the point resolved any obtuse triangles.
            if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
                std::cout << obtuse_triangle_count(cdt_copy, boundary) << std::endl;
                cdt.insert(center);
                return true;
            }
        }

        // Returns false since the triangulation didn't improve.
        return false;           
    }

    // Adds a point at the polygon center of two obtuse triangles.
    bool add_polygon_center_point_no_flip(CDT& cdt, Triangle const& t, Polygon const& boundary) {
        // Looks for the triangle that has these specific vertices.
        FaceHandle obtuse_triangle;
        bool found = false;
        // Goes through all the faces.
        for (auto f = cdt.finite_faces_begin(); f != cdt.finite_faces_end(); f++) {
            // Assumes that the face handle wasn't found.
            bool found_a = false, found_b = false, found_c = false;

            // Goes through different congurations.
            for (int i = 0; i < 3; i++) {
                // Checks if the points are part of the face.
                if (f->vertex(i)->point() == t.a) found_a = true;
                if (f->vertex(i)->point() == t.b) found_b = true;
                if (f->vertex(i)->point() == t.c) found_c = true;

                // Checks if the face was found.
                if (found_a && found_b && found_c) {
                    found = true;
                    obtuse_triangle = f;
                }
            }


        }

        // Checks if the face was found.
        if (!found) {
            return false;
        }

        // Gets the neighboring triangle.
        FaceHandle neighbor = obtuse_triangle->neighbor(largest_edge(obtuse_triangle));

        // Checks that the triangles are not constrained.
        for (int i = 0; i < 3; i++) {
            if (obtuse_triangle->is_constrained(i) || neighbor->is_constrained(i)) {
                return false;
            }
        }

        // Checks that the neighbor is bounded and obtuse.
        if (!is_bounded(cdt, neighbor, boundary) || !is_obtuse(neighbor)) return false;

        // Largest edge of obtuse triangle.
        int largest = largest_edge(obtuse_triangle);

        // The id of the vertex opposite to the obtuse triangle.
        int j = 0;

        // Looks for the vertex of the neighboring face opposite to the the largest edge of the obtuse triangle.
        for (int i = 0; i < 3; i++) {
            if (neighbor->vertex(i)->point() != obtuse_triangle->vertex(0)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(1)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(2)->point()) {
                j = i;
            }
        }

        // Creates a polygon that will represent the polygon formed by the two triangles.
        Polygon poly;
        poly.push_back(obtuse_triangle->vertex(largest)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point());
        poly.push_back(neighbor->vertex(j)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point());

        // Checks that the polygon is convex.
        if (!CGAL::is_convex_2(poly.begin(), poly.end())) return false;

        // Calculates the center of the polygon.
        Point c = CGAL::centroid(poly.begin(), poly.end());

        // Holds the constraints that will be added.
        std::vector<std::pair<Point, Point>> constraint_ids;

        // Adds constraints so that the triangulation can be improved.
        cdt.insert_constraint_no_flip(poly[0], poly[1]);
        cdt.insert_constraint_no_flip(poly[1], poly[2]);
        cdt.insert_constraint_no_flip(poly[2], poly[3]);
        cdt.insert_constraint_no_flip(poly[3], poly[0]);

        // Adds the points to the triangulation.
        cdt.insert_no_flip(c);

        // Adds constraints, connecting c with the vertices forming the polygon.
        cdt.insert_constraint_no_flip(c, poly[0]);
        cdt.insert_constraint_no_flip(c, poly[1]);
        cdt.insert_constraint_no_flip(c, poly[2]);
        cdt.insert_constraint_no_flip(c, poly[3]);
        
        // Starts removing the constraints one by one.
        for (int i = 0; i < 4; i++) {
            find_and_remove_constraint(cdt, c, poly[i]);
            find_and_remove_constraint(cdt, poly[i], poly[(i+1)%4]);
        }

        // The point was successfully added.
        return true;
    }

    // Adds a point at the polygon center of two obtuse triangles.
    bool add_polygon_center_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, Polygon const& boundary) {
        // Gets the neighboring triangle.
        FaceHandle neighbor = obtuse_triangle->neighbor(largest_edge(obtuse_triangle));

        // Checks that the triangles are not constrained.
        for (int i = 0; i < 3; i++) {
            if (obtuse_triangle->is_constrained(i) || neighbor->is_constrained(i)) {
                return false;
            }
        }

        // Checks that the neighbor is bounded and obtuse.
        if (!is_bounded(cdt, neighbor, boundary) || !is_obtuse(neighbor)) return false;

        // Largest edge of obtuse triangle.
        int largest = largest_edge(obtuse_triangle);

        // The id of the vertex opposite to the obtuse triangle.
        int j = 0;

        // Looks for the vertex of the neighboring face opposite to the the largest edge of the obtuse triangle.
        for (int i = 0; i < 3; i++) {
            if (neighbor->vertex(i)->point() != obtuse_triangle->vertex(0)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(1)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(2)->point()) {
                j = i;
            }
        }

        // Creates a polygon that will represent the polygon formed by the two triangles.
        Polygon poly;
        poly.push_back(obtuse_triangle->vertex(largest)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point());
        poly.push_back(neighbor->vertex(j)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point());

        // Checks that the polygon is convex.
        if (!CGAL::is_convex_2(poly.begin(), poly.end())) return false;

        // Calculates the center of the polygon.
        Point c = CGAL::centroid(poly.begin(), poly.end());

        // Holds the constraints that will be added.
        std::vector<std::pair<Point, Point>> constraint_ids;

        // Adds constraints so that the triangulation can be improved.
        cdt.insert_constraint_no_flip(poly[0], poly[1]);
        cdt.insert_constraint_no_flip(poly[1], poly[2]);
        cdt.insert_constraint_no_flip(poly[2], poly[3]);
        cdt.insert_constraint_no_flip(poly[3], poly[0]);

        // Adds the points to the triangulation.
        cdt.insert_no_flip(c);

        // Adds constraints, connecting c with the vertices forming the polygon.
        cdt.insert_constraint_no_flip(c, poly[0]);
        cdt.insert_constraint_no_flip(c, poly[1]);
        cdt.insert_constraint_no_flip(c, poly[2]);
        cdt.insert_constraint_no_flip(c, poly[3]);
        
        // Starts removing the constraints one by one.
        for (int i = 0; i < 4; i++) {
            find_and_remove_constraint(cdt, c, poly[i]);
            find_and_remove_constraint(cdt, poly[i], poly[(i+1)%4]);
        }

        // The point was successfully added.
        return true;
    }

    // Finds the number of obtuse triangles.
    int obtuse_triangle_count(CDT const& cdt, Polygon const& boundary) {
        // The number of obtuse triangles.
        int obtuse_count = 0;

        // Finds the number of obtuse triangles present in the triangulation.
        for (auto t = cdt.finite_faces_begin(); t != cdt.finite_faces_end(); t++) {
            // Checks if the face is outside the region of boundary.
            if (!is_bounded(cdt, t, boundary)) continue;
            // Checks if the triangle is obtuse.
            obtuse_count += is_obtuse(t);
        }

        // Returns the number of obtuse triangles.
        return obtuse_count;
    }

    // Performs and edge flip.
    bool flip(CDT& cdt, EdgeHandle const& edge, Polygon const& boundary) {
        // Old triangulation.
        CDT cdt_copy(cdt);

        // Gets the first face.
        FaceHandle f1 = edge.first;

        // The id of the edge.
        int edge_id = edge.second;

        // Gets the other face which shares the edge.
        FaceHandle f2 = f1->neighbor(edge_id);

        // Checks if the face is infinite.
        if (cdt.is_infinite(f2)) return false;
        if (cdt.is_constrained(edge)) return false;

        // Gets the vertices which are present on the edge.
        Point v1 = f1->vertex(cdt.cw(edge_id))->point();
        Point v2 = f1->vertex(cdt.ccw(edge_id))->point();

        // Gets the vertices which are opposite and are not part of the edge.
        Point ov1 = f1->vertex(edge_id)->point();
        Point ov2 = f2->vertex(f2->index(f1))->point(); // This needs some explanation, gets the index of the edge which is the index of f2's vertex that is opposite to the edge.

        // Performs the edge flip on a copy of the triangulation.
        cdt_copy.insert_constraint(ov1, ov2);

        // Checks if the edge flip decreased the number of obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            // Adds the constraint.
            cdt.insert_constraint(ov1, ov2);
            return true;
        }

        // Returns false since an edge flip didn't happen.
        return false;
    }

    // Tries to add a point at the circumcenter.
    bool try_circumcenter_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;
        Point c(cdt.circumcenter(f));

        CDT cdt_copy(cdt);
        cdt_copy.insert(c);

        // Checks if the point resolved any obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(c);
            return true;
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }

    // Adds a point at the circumcenter of the triangle.
    void add_circumcenter_point(CDT& cdt, FaceHandle const& f) {
        // Calculates the circumcenter of the triangle.
        Point c(cdt.circumcenter(f));

        // Adds the point to the triangulation
        cdt.insert_no_flip(c);
    }

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point(CDT& cdt, Triangle const& t, Polygon const& boundary) {
        // Calculates the circumcenter of the triangle.
        Point c(cdt.circumcenter(t.a, t.b, t.c));

        // Checks if the point is outside the region of boundary.
        if (boundary.bounded_side(c) == CGAL::ON_UNBOUNDED_SIDE) return false;

        // Adds the point to the triangulation
        cdt.insert(c);

        // Returns true since a point was added.
        return true;
    }

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, Triangle const& t, Polygon const& boundary) {
        // Calculates the circumcenter of the triangle.
        Point c = CGAL::circumcenter(t.a, t.b, t.c);

        // Checks if the point is outside the region of boundary.
        if (boundary.bounded_side(c) == CGAL::ON_UNBOUNDED_SIDE) return false;

        // Looks for the triangle that has these specific vertices.
        FaceHandle obtuse_triangle;
        bool found = false;

        // Goes through all the faces.
        for (auto f = cdt.finite_faces_begin(); f != cdt.finite_faces_end(); f++) {
            // Assumes that the face handle wasn't found.
            bool found_a = false, found_b = false, found_c = false;

            // Goes through different congurations.
            for (int i = 0; i < 3; i++) {
                // Checks if the points are part of the face.
                if (f->vertex(i)->point() == t.a) found_a = true;
                if (f->vertex(i)->point() == t.b) found_b = true;
                if (f->vertex(i)->point() == t.c) found_c = true;

                // Checks if the face was found.
                if (found_a && found_b && found_c) {
                    found = true;
                    obtuse_triangle = f;
                }
            }


        }

        // Checks if the face was found.
        if (!found) {
            return false;
        }

        // Largest edge of obtuse triangle.
        int largest = largest_edge(obtuse_triangle);

        // Gets the neighboring triangle.
        FaceHandle neighbor = obtuse_triangle->neighbor(largest);
        
        // Checks that the triangles are not constrained.
        for (int i = 0; i < 3; i++) {
            if (obtuse_triangle->is_constrained(i) || neighbor->is_constrained(i)) {
                return false;
            }
        }

        // Creates a polygon that will represent the neighboring face.
        Polygon neighbor_poly;
        neighbor_poly.push_back(neighbor->vertex(0)->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(0))->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(neighbor->ccw(0)))->point());

        // Checks that the point lies inside the triangle.
        if (neighbor_poly.bounded_side(c) != CGAL::ON_BOUNDED_SIDE) return false;

        // The id of the vertex opposite to the obtuse triangle.
        int j = 0;

        // Looks for the vertex of the neighboring face opposite to the the largest edge of the obtuse triangle.
        for (int i = 0; i < 3; i++) {
            if (neighbor->vertex(i)->point() != obtuse_triangle->vertex(0)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(1)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(2)->point()) {
                j = i;
            }
        }

        // Creates a polygon that will represent the polygon formed by the two triangles.
        Polygon poly;
        poly.push_back(obtuse_triangle->vertex(largest)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point());
        poly.push_back(neighbor->vertex(j)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point());

        // Checks that the polygon is convex.
        if (!CGAL::is_convex_2(poly.begin(), poly.end())) return false;

        // Holds the constraints that will be added.
        std::vector<CDT::Constraint_id> constraint_ids;

        // Adds constraints so that the triangulation can be improved.
        cdt.insert_constraint_no_flip(poly[0], poly[1]);
        cdt.insert_constraint_no_flip(poly[1], poly[2]);
        cdt.insert_constraint_no_flip(poly[2], poly[3]);
        cdt.insert_constraint_no_flip(poly[3], poly[0]);

        // Adds the points to the triangulation.
        cdt.insert_no_flip(c);

        // Adds constraints, connecting c with the vertices forming the polygon.
        cdt.insert_constraint_no_flip(c, poly[0]);
        cdt.insert_constraint_no_flip(c, poly[1]);
        cdt.insert_constraint_no_flip(c, poly[2]);
        cdt.insert_constraint_no_flip(c, poly[3]);

        // Starts removing the constraints one by one.
        for (int i = 0; i < 4; i++) {
            find_and_remove_constraint(cdt, c, poly[i]);
            find_and_remove_constraint(cdt, poly[i], poly[(i+1)%4]);
        }

        // Returns true since a steiner point was added.
        return true;
    }

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, Polygon const& boundary, std::vector<Point>& steiner_points) {
        // Calculates the circumcenter of the triangle.
        Point c = CGAL::circumcenter(obtuse_triangle->vertex(0)->point(), obtuse_triangle->vertex(1)->point(), obtuse_triangle->vertex(2)->point());

        // Checks if the point is outside the region of boundary.
        if (boundary.bounded_side(c) == CGAL::ON_UNBOUNDED_SIDE) return false;

        // Largest edge of obtuse triangle.
        int largest = largest_edge(obtuse_triangle);

        // Gets the neighboring triangle.
        FaceHandle neighbor = obtuse_triangle->neighbor(largest);
        
        // Checks that the triangles are not constrained.
        for (int i = 0; i < 3; i++) {
            if (obtuse_triangle->is_constrained(i) || neighbor->is_constrained(i)) {
                return false;
            }
        }

        // Creates a polygon that will represent the neighboring face.
        Polygon neighbor_poly;
        neighbor_poly.push_back(neighbor->vertex(0)->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(0))->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(neighbor->ccw(0)))->point());

        // Checks that the point lies inside the triangle.
        if (neighbor_poly.bounded_side(c) != CGAL::ON_BOUNDED_SIDE) return false;

        // The id of the vertex opposite to the obtuse triangle.
        int j = 0;

        // Looks for the vertex of the neighboring face opposite to the the largest edge of the obtuse triangle.
        for (int i = 0; i < 3; i++) {
            if (neighbor->vertex(i)->point() != obtuse_triangle->vertex(0)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(1)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(2)->point()) {
                j = i;
            }
        }

        // Creates a polygon that will represent the polygon formed by the two triangles.
        Polygon poly;
        poly.push_back(obtuse_triangle->vertex(largest)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point());
        poly.push_back(neighbor->vertex(j)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point());

        // Checks that the polygon is convex.
        if (!CGAL::is_convex_2(poly.begin(), poly.end())) return false;

        // Holds the constraints that will be added.
        std::vector<CDT::Constraint_id> constraint_ids;

        // Adds constraints so that the triangulation can be improved.
        cdt.insert_constraint_no_flip(poly[0], poly[1]);
        cdt.insert_constraint_no_flip(poly[1], poly[2]);
        cdt.insert_constraint_no_flip(poly[2], poly[3]);
        cdt.insert_constraint_no_flip(poly[3], poly[0]);

        // Adds the points to the triangulation.
        cdt.insert_no_flip(c);

        // Adds constraints, connecting c with the vertices forming the polygon.
        cdt.insert_constraint_no_flip(c, poly[0]);
        cdt.insert_constraint_no_flip(c, poly[1]);
        cdt.insert_constraint_no_flip(c, poly[2]);
        cdt.insert_constraint_no_flip(c, poly[3]);

        // Starts removing the constraints one by one.
        for (int i = 0; i < 4; i++) {
            find_and_remove_constraint(cdt, c, poly[i]);
            find_and_remove_constraint(cdt, poly[i], poly[(i+1)%4]);
        }

        steiner_points.push_back(c);
        
        // Returns true since a steiner point was added.
        return true;
    }

    // Adds a point at the circumcenter of the triangle.
    bool add_circumcenter_point_no_flip(CDT& cdt, FaceHandle const& obtuse_triangle, Polygon const& boundary) {
        // Calculates the circumcenter of the triangle.
        Point c = CGAL::circumcenter(obtuse_triangle->vertex(0)->point(), obtuse_triangle->vertex(1)->point(), obtuse_triangle->vertex(2)->point());

        // Checks if the point is outside the region of boundary.
        if (boundary.bounded_side(c) == CGAL::ON_UNBOUNDED_SIDE) return false;

        // Largest edge of obtuse triangle.
        int largest = largest_edge(obtuse_triangle);

        // Gets the neighboring triangle.
        FaceHandle neighbor = obtuse_triangle->neighbor(largest);
        
        // Checks that the triangles are not constrained.
        for (int i = 0; i < 3; i++) {
            if (obtuse_triangle->is_constrained(i) || neighbor->is_constrained(i)) {
                return false;
            }
        }

        // Creates a polygon that will represent the neighboring face.
        Polygon neighbor_poly;
        neighbor_poly.push_back(neighbor->vertex(0)->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(0))->point());
        neighbor_poly.push_back(neighbor->vertex(neighbor->ccw(neighbor->ccw(0)))->point());

        // Checks that the point lies inside the triangle.
        if (neighbor_poly.bounded_side(c) != CGAL::ON_BOUNDED_SIDE) return false;

        // The id of the vertex opposite to the obtuse triangle.
        int j = 0;

        // Looks for the vertex of the neighboring face opposite to the the largest edge of the obtuse triangle.
        for (int i = 0; i < 3; i++) {
            if (neighbor->vertex(i)->point() != obtuse_triangle->vertex(0)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(1)->point() && neighbor->vertex(i)->point() != obtuse_triangle->vertex(2)->point()) {
                j = i;
            }
        }

        // Creates a polygon that will represent the polygon formed by the two triangles.
        Polygon poly;
        poly.push_back(obtuse_triangle->vertex(largest)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->ccw(largest))->point());
        poly.push_back(neighbor->vertex(j)->point());
        poly.push_back(obtuse_triangle->vertex(obtuse_triangle->cw(largest))->point());

        // Checks that the polygon is convex.
        if (!CGAL::is_convex_2(poly.begin(), poly.end())) return false;

        // Holds the constraints that will be added.
        std::vector<CDT::Constraint_id> constraint_ids;

        // Adds constraints so that the triangulation can be improved.
        cdt.insert_constraint_no_flip(poly[0], poly[1]);
        cdt.insert_constraint_no_flip(poly[1], poly[2]);
        cdt.insert_constraint_no_flip(poly[2], poly[3]);
        cdt.insert_constraint_no_flip(poly[3], poly[0]);

        // Adds the points to the triangulation.
        cdt.insert_no_flip(c);

        // Adds constraints, connecting c with the vertices forming the polygon.
        cdt.insert_constraint_no_flip(c, poly[0]);
        cdt.insert_constraint_no_flip(c, poly[1]);
        cdt.insert_constraint_no_flip(c, poly[2]);
        cdt.insert_constraint_no_flip(c, poly[3]);

        // Starts removing the constraints one by one.
        for (int i = 0; i < 4; i++) {
            find_and_remove_constraint(cdt, c, poly[i]);
            find_and_remove_constraint(cdt, poly[i], poly[(i+1)%4]);
        }
        
        // Returns true since a steiner point was added.
        return true;
    }

    // Tries to add a point at the centroid.
    bool try_centroid_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary) {
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;
        Point c(CGAL::centroid(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));

        CDT cdt_copy(cdt);
        cdt_copy.insert(c);

        // Checks if the point resolved any obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(c);
            return true;
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }

    // Adds a point at the centroid of the triangle.
    void add_centroid_point(CDT& cdt, FaceHandle const& f) {
        // Finds the centroid of the triangle.
        Point c(CGAL::centroid(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));
        
        // Adds it to the triangulation.
        cdt.insert_no_flip(c);
    }

    // Adds a point at the centroid of the triangle.
    void add_centroid_point(CDT& cdt, Triangle const& t) {
        // Finds the centroid of the triangle.
        Point c(CGAL::centroid(t.a, t.b, t.c));

        // Adds it to the triangulation.
        cdt.insert(c);
    }

    // Adds a point at the centroid of the triangle.
    void add_centroid_point_no_flip(CDT& cdt, Triangle const& t) {
        // Finds the centroid of the triangle.
        Point c(CGAL::centroid(t.a, t.b, t.c));

        // Adds it to the triangulation.
        cdt.insert_no_flip(c);
    }

    // Adds a point at the centroid of the triangle.
    void add_centroid_point_no_flip(CDT& cdt, FaceHandle const& f) {
        // Finds the centroid of the triangle.
        Point c(CGAL::centroid(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));

        // Adds it to the triangulation.
        cdt.insert_no_flip(c);
    }

    // Adds a random point on the heigh of the triangle.
    void add_random_point_on_height(CDT& cdt, FaceHandle const& f) {
        // Finds the largest edge.
        int largest = largest_edge(f);

        // Gets the 3 points forming the triangle.
        Point a = f->vertex(largest)->point();
        Point b = f->vertex(f->ccw(largest))->point();
        Point c = f->vertex(f->cw(largest))->point();

        // Line that contains a,b (the base).
        Line l(b, c);

        // Calculates the projection point.
        Point p = l.projection(a);

        // Creates a list of constraints to remove later.
        std::vector<std::pair<Point, Point>> constraints;

        // Creates a random device and a generator.
        std::random_device rd;
        std::mt19937 gen(rd());

        // Creates a distribution used for picking a point.
        std::uniform_real_distribution<> real_dis(0.3,0.6);

        // Picks a random scalar.
        double scalar = real_dis(gen);

        // Creates a segment.
        Segment s(a, p);

        // Scales the coordinates of the point.
        double x = CGAL::to_double(s.source().x())*(1-scalar)+CGAL::to_double(s.target().x()*scalar);
        double y = CGAL::to_double(s.source().y())*(1-scalar)+CGAL::to_double(s.target().y()*scalar);

        // Creates the random point.
        Point k = Point(x,y);

        // Inserts the point.
        cdt.insert_no_flip(k);
    }

    // Adds a random point on the height of the triangle.
    void add_random_point_on_mid_segment(CDT& cdt, FaceHandle const& f) {
        // Finds the largest edge.
        int largest = largest_edge(f);

        // Gets the 3 points forming the triangle.
        Point a = f->vertex(largest)->point();
        Point b = f->vertex(f->ccw(largest))->point();
        Point c = f->vertex(f->cw(largest))->point();

        // Finds the mid point on the largest edge.
        Point p = CGAL::midpoint(b, c);

        // Creates a random device and a generator.
        std::random_device rd;
        std::mt19937 gen(rd());

        // Creates a distribution used for picking a point.
        std::uniform_real_distribution<> real_dis(0.3,0.6);

        // Picks a random scalar.
        double scalar = real_dis(gen);

        // Creates a segment.
        Segment s(a, p);

        // Scales the coordinates of the point.
        double x = CGAL::to_double(s.source().x())*(1-scalar)+CGAL::to_double(s.target().x()*scalar);
        double y = CGAL::to_double(s.source().y())*(1-scalar)+CGAL::to_double(s.target().y()*scalar);

        // Creates the random point.
        Point k = Point(x,y);

        // Inserts the point.
        cdt.insert_no_flip(k);
    }
    
    // Trys to add a point at the orthocenter.
    bool try_orthocenter_point(CDT& cdt, FaceHandle const& f, Polygon const& boundary){
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;

        Point a = f->vertex(0)->point();
        Point b = f->vertex(1)->point();
        Point c = f->vertex(2)->point();
    
        Line ab(a, b);
        Line bc(b, c);

        Line h1 = ab.perpendicular(c);
        Line h2 = bc.perpendicular(a);

        CGAL::Object res = CGAL::intersection(h1, h2);
        const Point* orthocenter = CGAL::object_cast<Point>(&res);

        // Checks if the intersection was found.
        if(orthocenter == nullptr){
            return false;
        }

        // Tries to insert the point in a copy of the traingulation.
        CDT cdt_copy(cdt);
        cdt_copy.insert(*orthocenter);

        // Checks if the point resolved any obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(*orthocenter);
            return true;
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }

    // Gets the r value.
    double get_r_value(FaceHandle const& f) {
        // Calculates the circumcenter.
        Point c = CGAL::circumcenter(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point());

        // Calculates the circumradius.
        double circumradius = CGAL::sqrt(CGAL::to_double(CGAL::squared_distance(f->vertex(0)->point(), c)));

        // Gets the vertex opposite to the largest edge.
        int k = largest_edge(f);

        // Base of triangle.
        double base;

        // Calculates the base based on the vertex opposite to the largest edge.
        base = CGAL::sqrt(CGAL::to_double(CGAL::squared_distance(f->vertex(f->ccw(k))->point(), f->vertex(f->cw(k))->point())));

        // Area of triangle.
        double area = CGAL::to_double(CGAL::abs(CGAL::area(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point())));

        // Calculates the height from the longest edge.
        double height = (2.0*area)/base;

        // Returns r.
        return circumradius/height;
    }

    // Returns a hashtable with the heuristic values.
    std::map<std::string, double> get_h_values(CDT cdt, FaceHandle const& f, Polygon const& boundary) {
        // Gets the re value.
        double r = get_r_value(f);

        // Initializes the hashtable.
        std::map <std::string, double> h_values = {
            {"circumcenter", r/(2.0+r)},
            {"projection", std::max(0.0, (r-1.0)/r)},
            {"midpoint", std::max(0.0, (3.0-2.0*r)/3.0)},
            {"mean", geometry::add_polygon_center_point_no_flip(cdt, f, boundary)}
        };

        // Returns the h values.
        return h_values;
    }

    // Finds a face containing a constraint.
    bool find_and_remove_constraint(CDT& cdt, Point const& p1, Point const& p2) {
        // Goes through all edges until it finds one that holds p1 and p2.
        for (auto f = cdt.finite_faces_begin(); f != cdt.finite_faces_end(); f++) {
            // Checks that the face is finite.
            if (!cdt.is_infinite(f)) {
                // Now for every edge look if the points match.
                for (int i = 0; i < 3; i++) {
                    // The two points forming the edge.
                    Point a = f->vertex(f->ccw(i))->point();
                    Point b = f->vertex(f->cw(i))->point();

                    // Checks that the points match.
                    if ((p1 == a && p2 == b) || (p1 == b && p2 == a)) {
                        cdt.remove_constrained_edge_no_flip(f, i);
                        return true;
                    }
                }
            }
        }
        
        // Returns false if the constraint wasn't found.
        return false;
    }
}