// Include once.
#pragma once

// Dependencies.
#include "pslg.hpp"
#include "graph.hpp"

// This is responsible for determenining the properties of the pslg.
namespace preprocess {
    // An enum holding the different cases.
    typedef enum{CONVEX_BOUNDARY, CONVEX_BOUNDARY_OPEN_CONSTRAINTS, CONVEX_BOUNDARY_CLOSED_CONSTRAINTS, NOT_CONVEX_BOUNDARY_PARALLEL_BOUNDARY_SEGMENTS, NOT_CONVEX_BOUNDARY} INPUT_CASE;
    
    // Creates a graph from a pslg.
    Graph<Point> get_constraints_as_graph(PSLG const& pslg);

    // Checks if the boundary is convex.
    bool is_boundary_convex(PSLG const& pslg);

    // Identifies the case in which the instance of the problem falls.
    INPUT_CASE get_input_case(PSLG const& pslg);
};
