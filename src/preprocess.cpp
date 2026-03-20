// Dependencies.
#include "../include/preprocess.hpp"

// This is responsible for determenining the properties of the pslg.
namespace preprocess {
    // Creates a graph from a pslg.
    Graph<Point> get_constraints_as_graph(PSLG const& pslg) {

    }

    // Checks if the boundary is convex.
    bool is_boundary_convex(PSLG const& pslg) {
        // Creates a polygon for the constraints.
        Polygon boundary = pslg.getPolygonRegionBoundary();

        // Checks if the boundary is convex.
        return boundary.is_convex();
    }

    // Checks if the constraints form a polygon.
    bool has_constraints_forming_polygon(PSLG const& pslg) {
        // Creates a graph that will represent the inner constraints.
        Graph<int> constraints_graph;

        // Adds vertices to the graph.
        for (int i = 0; i < pslg.getNumPoints(); i++) {
            constraints_graph.addNode(i);
        }

        // Adds the constraints as edges.
        for (auto c : pslg.getAdditionalConstraints()) {
            constraints_graph.addEdge(c[0], c[1]);
        }

        // Returns if the constraints form a polygon / cycle.
        return constraints_graph.hasCycle(-1);
    }

    // Checks if the pslg has constraints.
    bool has_constraints(PSLG const& pslg) {
        return pslg.getNumConstraints() > 0;
    }

    // Checks if the boundary has rectangular properties.
    bool does_boundary_have_rectangular_properties(PSLG const& pslg) {
        // Holds the boundary.
        Polygon boundary = pslg.getPolygonRegionBoundary();

        // Checks that every constraint is either parallel to x or y axis.
        for (int i = 1; i <= boundary.size(); i++) {
            // The two points forming an edge of the boundary.
            Point a = boundary[i-1];
            Point b = boundary[i%boundary.size()];

            // Checks that the constraint is parallel to x or y axis.
            if (a.x() != b.x() && a.y() != b.y()) {
                return false;
            }
        }

        // Returns true since there wasn't a constraint not prallel to x or y axis.
        return true;
    }

    // Identifies the case in which the instance of the problem falls.
    INPUT_CASE get_input_case(PSLG const& pslg) {
        // Case A.
        if (is_boundary_convex(pslg) && !has_constraints(pslg)) {
            return CONVEX_BOUNDARY;
        // Case B.
        } else if (is_boundary_convex(pslg) && has_constraints(pslg) && !has_constraints_forming_polygon(pslg)) {
            return CONVEX_BOUNDARY_OPEN_CONSTRAINTS;
        // Case C.
        } else if (is_boundary_convex(pslg) && has_constraints(pslg) && has_constraints_forming_polygon(pslg)) {
            return CONVEX_BOUNDARY_CLOSED_CONSTRAINTS;
        // Case D.
        } else if (!is_boundary_convex(pslg) && does_boundary_have_rectangular_properties(pslg)) {
            return NOT_CONVEX_BOUNDARY_PARALLEL_BOUNDARY_SEGMENTS;
        // Case E.
        } else {
            return NOT_CONVEX_BOUNDARY;
        }
    }
};
