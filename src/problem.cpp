// Dependencies.
#include "../include/problem.hpp"
#include <regex>
#include <random>
#include <future>

// Gets the rational values of the coordinate.
string Problem::get_rational(const K::FT& coord) {
    // Gets the exact coord.
    const auto exact_coord = CGAL::exact(coord);

    // Convert the exact coordinate to a GMP rational (mpq_t)
    const mpq_t* gmpq_ptr = reinterpret_cast<const mpq_t*>(&exact_coord);

    // Declare GMP integers to hold the numerator and denominator
    mpz_t num, den;
    mpz_init(num);
    mpz_init(den);

    // Extract the numerator and denominator using GMP functions
    mpq_get_num(num, *gmpq_ptr);  // Get the numerator
    mpq_get_den(den, *gmpq_ptr);  // Get the denominator

    //gmp_printf("%Zd/%Zd\n", num, den);
    
    // Combines the numerator and the denominator.
    string numerator = mpz_get_str(nullptr, 10, num);
    string denominator = mpz_get_str(nullptr, 10, den);
    string rational = numerator+"/"+denominator;

    // Clear GMP integers
    mpz_clear(num);
    mpz_clear(den);

    // Returns the rational value.
    return rational;
} 

// Constructs the problem.
Problem::Problem(std::string const& input_path, std::string const& output_path, bool const& preselect_params, bool const& restrict_run) {
    // Sets the paths.
    this->input_path = input_path;
    this->output_path = output_path;

    // Opens the json file.
    std::ifstream file(input_path);

    // Checks if the file was opened successfully.
    if (!file) {
        std::cerr << "Couldn't open the json file.";
        exit(-1);
    }

    // This string holds the json data.
    std::string json_data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    
    // Parses the json data.
    boost::json::value json_value = boost::json::parse(json_data);

    // Converts it to an object.
    boost::json::object obj = json_value.as_object();

    // Data.
    string uid = obj["instance_uid"].as_string().c_str();
    int num_points = obj["num_points"].as_int64();

    vector<int> points_x;
    vector<int> points_y;
    vector<int> region_boundary;
    int num_contraints = obj["num_constraints"].as_int64();
    vector<vector<int>> additional_constraints;

    // This array holds the x points.
    boost::json::array points_x_arr = obj["points_x"].as_array();
    
    // Gets the x values.
    for (auto value : points_x_arr) {
        points_x.push_back(value.as_int64());
    }

    // This array holds the y points.
    boost::json::array points_y_arr = obj["points_y"].as_array();
    
    // Gets the y values.
    for (auto value : points_y_arr) {
        points_y.push_back(value.as_int64());
    }

    // This array holds the region of boundary.
    boost::json::array region_boundary_arr = obj["region_boundary"].as_array();

    // Gets the points that bound the region.
    for (auto value : region_boundary_arr) {
        region_boundary.push_back(value.as_int64());
    }

    // This array holds the additional constraints.
    boost::json::array constraints_arr = obj["additional_constraints"].as_array();
    
    // Gets the additional constraints.
    for (auto c : constraints_arr) {
        // Holds the constraints.
        vector<int> constraint;

        // Adds the points forming the constraint.
        constraint.push_back(c.as_array()[0].as_int64());
        constraint.push_back(c.as_array()[1].as_int64());

        // Stores the constraint.
        additional_constraints.push_back(constraint);
    }
    

    // Checks if preselected parameters are turned on.
    if (preselect_params) {
        // Sets delaunay to true.
        this->delunay = true;

        // Sets the method to preselect.
        this->method = "preselect";
    } else {
        // Stores the method that will be used on the problem.
        this->method = obj["method"].as_string().c_str();

        // Holds the parameters of the method.
        boost::json::object parameters_obj = obj["parameters"].as_object();

        // Gets the parameters.
        for (auto p : parameters_obj) {
            // Holds the name of the parameter.
            std::string parameter = p.key().data();

            // Holds the value of the parameter.
            double value;

            // Checks if the value is an int or a double and stores it.
            if (p.value().is_double()) {
                value = p.value().as_double();
            } else if (p.value().is_int64()) {
                value = double(p.value().as_int64());
            } else {
                std::cerr << "Parameters have to be doubles or integers." << std::endl;
                exit(-1);
            }

            // Saves the parameter.
            this->parameters[parameter] = value;
        }

        // Gets the value of the delaunay boolean variable.
        this->delunay = obj["delaunay"].as_bool();
    }


    // Initializes the parameter for randomization.
    this->parameters["randomization"] = 0.0;

    // Initializes the pslg.
    this->graph = PSLG(uid, num_points, points_x, points_y, region_boundary, num_contraints, additional_constraints);

    // Finds the input case.
    this->problem_case = preprocess::get_input_case(this->graph);

    // Checks if the runtime of the method should be restricted.
    this->restrict_run = restrict_run;
}   

// Sets the paths for the problem.
void Problem::setPaths(std::string input_path, std::string output_path) {
    this->input_path = input_path;
    this->output_path = output_path;
}

// Solves the problem.
CDT Problem::solve(void) {
    // Creates an initial triangulation.
    CDT cdt = this->graph.delaunayTriangulation();
    
    // Checks if the triangulation should start from just delaunay.
    if (!this->delunay) {
        this->solveDelaunay(cdt); // Triangulation algorithm of part 1 of the project.
    }

    // Prints the original number of obtuse triangles.
    std::cout << "==============[cdt v.3.0]==============" << std::endl;
    std::cout << "Problem instance : " << this->graph.getInstanceUid() << std::endl;
    std::cout << "Initial number of obtuse triangles : " << geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()) << std::endl;
    
    // Checks the case.
    if (this->problem_case == preprocess::CONVEX_BOUNDARY) {
        std::cout << "Problem Case : " << "Convex Boundary, No Constraints" << std::endl << std::endl;
    } else if (this->problem_case == preprocess::CONVEX_BOUNDARY_OPEN_CONSTRAINTS) {
        std::cout << "Problem Case : " << "Convex Boundary, Open Constraints" << std::endl << std::endl;
    } else if (this->problem_case == preprocess::CONVEX_BOUNDARY_CLOSED_CONSTRAINTS) {
        std::cout << "Problem Case : " << "Convex Boundary, Closed Constraints" << std::endl << std::endl;
    } else if (this->problem_case == preprocess::NOT_CONVEX_BOUNDARY_PARALLEL_BOUNDARY_SEGMENTS) {
        std::cout << "Problem Case : " << "Not Convex Boundary, Boundary Segments Parallel To X And Y Axis" << std::endl << std::endl;
    } else {
        std::cout << "Problem Case : " << "Not Convex Boundary, Undefined Constraints Properties" << std::endl << std::endl;
    }
    
    // Checks if the program should preselect a method.
    if (this->method == "preselect") {
        // Creates a random device and a generator.
        std::random_device rd;
        std::mt19937 gen(rd());

        // Creates a distribution.
        std::bernoulli_distribution dis(0.75);

        // Picks a method.
        int pick = dis(gen);

        // Runs with appropriate method.
        if (pick == 0) {
            this->method = "sa";
            this->parameters["L"] = 100000;
            this->parameters["a"] = 4.0;
            this->parameters["b"] = 0.25;
            solveSimulatedAnnealing(cdt, this->parameters);
        } else {
            this->method = "ant";
            this->parameters["L"] = 100000;
            this->parameters["a"] = 4.0;
            this->parameters["b"] = 0.25;
            this->parameters["xi"] = 5.0;
            this->parameters["psi"] = 1.0;
            this->parameters["kappa"] = 10;
            this->parameters["lambda"] = 0.5;
            solveAntColonyOptimization(cdt, this->parameters);
        }
    } else {
        // Checks with which method the problem should be solved.
        if (this->method == "local") {
            solveLocalSearch(cdt, this->parameters);
        } else if (this->method == "sa") {
            solveSimulatedAnnealing(cdt, this->parameters);
        } else if (this->method == "ant") {
            solveAntColonyOptimization(cdt, this->parameters);
        } else if (this->method == "ga") {
            solveGeneticAlgorithm(cdt, parameters);
        } else if (this->method == "sa2") {
            solveSimulatedAnnealing2(cdt, this->parameters);
        }
    }

    // Prints the new number of obtuse triangles.
    std::cout << "\033[F\033[K" << "Number of obtuse triangles, after refinement : " << geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()) << std::endl;
    std::cout << "=======================================" << std::endl;

    // Returns the resulting triangulation.
    return cdt;
}

// Triangulates the graph and returns the new pslg.
void Problem::solveDelaunay(CDT& cdt) {
    // Iteratively tries to reduce the obtuse triangles.
    while (1) {
        // A variable tracking if a change happened to the triangulation.
        bool changed = false;

        // Trys to improve the triangulation.
        for (auto f : cdt.finite_face_handles()) {
            // Adds a point at the mid point of the largest edge of the face.
            if (geometry::try_mid_point(cdt, f, this->graph.getPolygonRegionBoundary())) {
                changed = true;
                break;
            // Adds a point to the the projection of the point which holds the obtuse angle.
            } else if (geometry::try_projection_point(cdt, f, this->graph.getPolygonRegionBoundary())) {
                changed = true;
                break;
            // Adds a point to the circumcenter of the face.
            } else if (geometry::try_circumcenter_point(cdt, f, this->graph.getPolygonRegionBoundary())) {
                changed = true;
                break;
            // Adds a point to the centroid of the face.
            } else if (geometry::try_centroid_point(cdt, f, this->graph.getPolygonRegionBoundary())) {
                changed = true;
                break;
            }   
        }

        // Checks if a changed happened.
        if (!changed) {
            break;
        }

    }
}

// Solves the problem using local maximizatation.
void Problem::solveLocalSearch(CDT& cdt, std::map<std::string, double>& parameters) {
    // Defines the parameters.
    double L = parameters["L"];

    // Current iteration.
    int iteration = 0;

    // Gets the start time.
    TimePoint start = std::chrono::steady_clock::now();

    // Best triangulation achieved.
    CDT best_cdt_achieved = cdt;

    bool improvement = true;
    // Checks if an improvement happened and if the number of iteration is less than L.
    while (iteration < L){
        // Assumes no improvement can be done.
        improvement = false;

        // Gets the obtuse triangles.
        std::vector<FaceHandle> obtuse_triangles = geometry::get_all_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary());

        // Checks if the obtuse triangles became zero.
        if (!geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
            return;
        }

        // Runs until no obtuse triangles are left.
        for (auto const& obtuse_triangle : obtuse_triangles) {
            // Holds the best cdt thus far.
            CDT best_cdt = cdt;
            int current_obtuse_count = geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary());
            int best_obtuse_count = current_obtuse_count;

            // Loops through the options.
            for (int option = 0; option < 5; ++option) {
                // The new triangulation.
                CDT cdt_new = cdt;
                
                // Tries out an option.
                if (option == 0) {
                    geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
                } else if (option == 1) {
                    geometry::add_circumcenter_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary());
                } else if (option == 2) {
                    geometry::add_polygon_center_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary());
                } else if (option == 3) {
                    geometry::add_centroid_point_no_flip(cdt_new, obtuse_triangle);
                } else if (option == 4) {
                   geometry::add_mid_point_no_flip(cdt_new, obtuse_triangle);
                }

                // Gets the new obtuse triangle count.
                int new_obtuse_count = geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary());

                // Checks if the triangulation improved.
                if (new_obtuse_count < best_obtuse_count) {
                    best_obtuse_count = new_obtuse_count;
                    best_cdt = cdt_new;
                    improvement = true;
                }
            }

            // Updates cdt.
            if (best_obtuse_count < current_obtuse_count) {
                if (geometry::obtuse_triangle_count(best_cdt_achieved, this->graph.getPolygonRegionBoundary()) > best_obtuse_count) {
                    best_cdt_achieved = best_cdt;
                }
                cdt = best_cdt;
                break;
            } 
        }

        // Checks if an improvement happened if not, a triangle is selected with random probability to be improved with a randomized method.
        if (!improvement) {
            // Updates the parameter tracking the randomization.
            parameters["randomization"] = 1.0;

            // Creates a random device and a generator.
            std::random_device rd;
            std::mt19937 gen(rd());

            // Creates a uniform distribution for picking a triangle and a method.
            std::uniform_int_distribution<> triangles_dis(0, geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())-1);
            std::uniform_int_distribution<> methods_dis(0, 1);

            // Picks a triangle.
            FaceHandle f = geometry::get_all_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary())[triangles_dis(gen)];

            // Picks a method to resolve the triangle.
            if (methods_dis(gen)) {
                geometry::add_random_point_on_mid_segment(cdt, f);
            } else {
                geometry::add_random_point_on_height(cdt, f);
            }
        }

        // Gets the current time.
        TimePoint end = std::chrono::steady_clock::now();

        // Checks if the program should terminate.
        if (this->shouldTimeout(start, end, 2) && this->restrict_run) break;

        // Updates the iteration counter.
        iteration++;

        // Tracks the progress of the triangulation.
        track_progress(L, iteration);

    }
    // Updates cdt.
    cdt = best_cdt_achieved;
}

// Tracks the progress of the triangulation.
void Problem::track_progress(double target, double current) {
    // Gets the percentage.
    double completion = current/target;

    std::cout << "\033[F\033[K" << "Progress : " << int(100.0*completion) << "% [";

    int completion_int = int(100.0*completion)/5;

    // Prints a progress bar.
    for (int i = 1; i <= 20; i++) {
        if (i <= completion_int) {
            std::cout << "\033[92m*\033[0m";
        } else {
            std::cout << "-";
        }
    }

    std::cout << "]" << std::endl; 
}

// Solves the problem using simulated annealing.
void Problem::solveSimulatedAnnealing(CDT& cdt, std::map<std::string, double>& parameters) {
    // Defines the parameters.
    double a = parameters["a"];
    double b = parameters["b"];
    int L = int(parameters["L"]);

    // Your code here.
    double T = 1;
    
    // This is the old energy.
    double old_energy = a*(geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()))+b*(this->getSteinerPoints(cdt).size());
    
    // Creates a random device.
    std::random_device rd;

    // Creates a generator.
    std::mt19937 gen(rd());

    // Creates a uniform distribution over [0,4]
    std::uniform_int_distribution<> dis(0, 4);

    // Gets the start time.
    TimePoint start = std::chrono::steady_clock::now();

    // This how many iterations have passed since the last improvement.
    int last_improvement_counter = 0;

    // Tracks if randomization is turned on.
    bool randomization_on = false;

    // Runs until the temperature becomes negative.
    while (T >= 0) {
        // Checks if the obtuse triangles became zero.
        if (!geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
            return;
        }

        // If the queue is empty, it will be filled.
        std::vector<FaceHandle> obtuse_triangles = geometry::get_all_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary());

        // Creates a distribution to pick an obtuse triangle.
        std::uniform_int_distribution<> obtuse_dis(0,obtuse_triangles.size()-1);

        // Gets an obtuse triangle.
        FaceHandle obtuse_triangle = obtuse_triangles[obtuse_dis(gen)];

        // This is a copy of the initial triangulation.
        CDT cdt_new = cdt;

        // Draws a number.
        int pick = dis(gen);

        // Calls a method based on the generated value.
        if (pick == 0) {
            geometry::add_mid_point(cdt_new, obtuse_triangle);
        } else if (pick ==1) {
            // If a circumcenter point couldn't be inserted then a centroid point will be inserted instead.
            if (!geometry::add_circumcenter_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary())) {
                geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
            }
        } else if (pick == 2) {
            geometry::add_centroid_point(cdt_new, obtuse_triangle);
        } else if (pick == 3) {
            geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
        } else if (pick == 4) {
            // If a mean point couldn't be inserted then a centroid point will be inserted instead.
            if (!geometry::add_polygon_center_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary())) {
                geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
            }
        // These are only used if randomization is enabled.
        } else if (pick == 5) {
            geometry::add_random_point_on_mid_segment(cdt_new, obtuse_triangle);
        } else if (pick == 6) {
            geometry::add_random_point_on_height(cdt_new, obtuse_triangle);
        }


        // Checks if randomization should be enabled.
        if (!randomization_on && last_improvement_counter >= this->graph.getNumPoints()) {
            // The flag is set to true.
            randomization_on = true;

            // Updates the random generator.
            dis = std::uniform_int_distribution<>(0, 6);
        } else if (!randomization_on) {
            if (geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary()) >= geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
                last_improvement_counter++;
            } else {
                last_improvement_counter = 0;
            }
        }

        // Calculates the new energy.
        double new_energy = a*(geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary()))+b*this->getSteinerPoints(cdt_new).size();

        // Calculates De.
        double DE = new_energy-old_energy;

        
        // Checks if DE is positive.
        if (DE < 0) {
            cdt = cdt_new;
            old_energy = new_energy;
        } else {
            // Creates a bernoulli distribution.
            std::bernoulli_distribution bern_dis(std::exp(-double(DE)/double(T)));

            // Does an experiement, if it's a success we have to accept a worse state.
            if (bern_dis(gen)) {
                cdt = cdt_new;
                old_energy = new_energy;
            }
        }

        // Updates T.
        T = double(T)-double(1)/double(L);

        // Tracks the progress of the triangulation.
        track_progress(1.0, 1.0-T);

        // Gets the current time.
        TimePoint end = std::chrono::steady_clock::now();

        // Checks if the program should terminate.
        if (this->shouldTimeout(start, end, 2)  && this->restrict_run) break;
    }

    // Checks if randomization was enabled.
    if (randomization_on) {
        parameters["randomization"] = 1.0;
    }
    
}

// Solves the problem using simulated annealing 2.
void Problem::solveSimulatedAnnealing2(CDT& cdt, std::map<std::string, double> parameters) {
    // Defines the parameters.
    double a = parameters["a"];
    double b = parameters["b"];
    int L = int(parameters["L"]);

    // Your code here.
    double T = 1;
    
    // This is the old energy.
    double old_energy = a*(geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()));
    
    // Creates a random device.
    std::random_device rd;

    // Creates a generator.
    std::mt19937 gen(rd());

    // Creates a uniform distribution over [0,4]
    std::uniform_int_distribution<> dis(0, 3);

    // Holds obtuse triangles.
    queue<geometry::Triangle> obtuse_triangles = geometry::get_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary());

    // Number of steiner points.
    int steiner_count = 0;

    // Gets the start time.
    TimePoint start = std::chrono::steady_clock::now();

    // Runs until the temperature becomes negative.
    while (T >= 0) {
        // Checks if the obtuse triangles became zero.
        if (!geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
            return;
        }

        // If the queue is empty, it will be filled.
        if (obtuse_triangles.empty()) {
            obtuse_triangles = geometry::get_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary());
        }

        geometry::Triangle obtuse_triangle = obtuse_triangles.front();
        obtuse_triangles.pop();

        // This is a copy of the initial triangulation.
        CDT cdt_new = cdt;

        // Draws a number.
        int pick = dis(gen);

        // Calls a method based on the generated value.
        if (pick == 0) {
            geometry::add_mid_point(cdt_new, obtuse_triangle);
        } else if (pick == 1) {
            if (!geometry::add_circumcenter_point(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary())) continue;
        } else if (pick == 2) {
            geometry::add_centroid_point(cdt_new, obtuse_triangle);
        } else if (pick == 3) {
            geometry::add_projection_point(cdt_new, obtuse_triangle);
        }

        // Calculates the new energy.
        double new_energy = a*(geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary()))+b*steiner_count;

        // Calculates De.
        double DE = new_energy-old_energy;

        
        // Checks if DE is positive.
        if (DE < 0) {
            cdt = cdt_new;
            old_energy = new_energy;
            steiner_count++;
        } else {
            // Creates a bernoulli distribution.
            std::bernoulli_distribution bern_dis(std::exp(-double(DE)/double(T)));

            // Does an experiement, if it's a success we have to accept a worse state.
            if (bern_dis(gen)) {
                cdt = cdt_new;
                old_energy = new_energy;
                steiner_count++;
            }
        }
        // Updates T.
        T = double(T)-double(1)/double(L);

        // Tracks the progress of the triangulation.
        track_progress(1.0, 1.0-T);

        // Gets the current time.
        TimePoint end = std::chrono::steady_clock::now();

        // Checks if the program should terminate.
        if (this->shouldTimeout(start, end, 2) && this->restrict_run) return;
    }
    
}

// Solves the problem using ant colony optimization.
void Problem::solveAntColonyOptimization(CDT& cdt, std::map<std::string, double>& parameters) {
    // Gets the parameters.
    double x = parameters["xi"];
    double y = parameters["psi"];
    double a = parameters["a"];
    double b = parameters["b"];
    double l = parameters["lambda"];
    double L = parameters["L"];
    double k = parameters["kappa"];

    // Holds the pherormone_values.
    std::map<std::string, double> t_values = {std::make_pair("midpoint", 0.1), std::make_pair("circumcenter", 0.1), std::make_pair("projection", 0.1), std::make_pair("mean", 0.1), std::make_pair("random", 0.1)};

    // Creates a random device and a generator.
    std::random_device rd;
    std::mt19937 gen(rd());

    // Gets the start time.
    TimePoint start = std::chrono::steady_clock::now();

    // Tracks if randomization is turned on.
    bool randomization_on = false;

    // Tracks the best cdt achieved.
    CDT best_cdt_achieved = cdt;

    // Tracks how many iterations happened without improving the triangulation.
    int iterations_without_improvement = 0;

    // For every cycle.
    for (int c = 0; c < L; c++) {
        // Holds the triangulations and their evaluations .
        std::vector<std::pair<double, std::pair<std::string, CDT>>> evaluations;

        // For every ant.
        for (int i = 0; i < k; i++) {
            // Checks if the obtuse triangles became zero.
            if (!geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
                return;
            }

            // Gets the obtuse triangles.
            std::vector<FaceHandle> obtuse_triangles = geometry::get_all_obtuse_triangles(cdt, this->graph.getPolygonRegionBoundary());
           
            // Creates a distribution for picking an obtuse triangle.
            std::uniform_int_distribution<> obtuse_distribution(0, obtuse_triangles.size()-1);

            // Picks a triangle at random.
            int obtuse_pick = obtuse_distribution(gen);
            
            // Makes a copy of the triangulation.
            CDT cdt_new = cdt;

            // Improves the triangulation.
            string method_used = improve_triangulation(cdt_new, obtuse_triangles[obtuse_pick], t_values, x, y, randomization_on);

            // Evaluates the triangulation.
            double de = evaluate_triangulation(cdt_new, cdt, a, b);

            // Stores the triangulation and the evaluation.
            evaluations.push_back(std::make_pair(de, std::make_pair(method_used, cdt_new)));
        }

        // Sorts the evaluations.
        std::stable_sort(evaluations.begin(), evaluations.end(), [](std::pair<double, std::pair<std::string, CDT>> a, std::pair<double, std::pair<std::string, CDT>> b) {return a.first < b.first;});

        // Stores the old triangulation.
        CDT cdt_old(cdt);

        // Stores the best triangulation.
        cdt = evaluations[0].second.second;

        // Checks if randomization should be enabled.
        if (!randomization_on && iterations_without_improvement > std::log2(this->graph.getNumPoints())) {
            // The flag is set to true.
            randomization_on = true;
        } else if (!randomization_on) {
            if (geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()) >= geometry::obtuse_triangle_count(cdt_old, this->graph.getPolygonRegionBoundary())) {
                iterations_without_improvement++;
            } else {
                iterations_without_improvement = 0;
            }
        }

        // Checks if a better cdt has been achieved.
        if (geometry::obtuse_triangle_count(best_cdt_achieved, this->graph.getPolygonRegionBoundary()) > geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary())) {
            best_cdt_achieved = cdt;
        }

        // Holds how much pherormone has been collected for every method.
        std::map<std::string, double> pherormones_collected = {std::make_pair("midpoint", 0.0), std::make_pair("projection", 0.0), std::make_pair("circumcenter", 0.0), std::make_pair("mean", 0.1)};
        
        // Updates the pherormones for every option.
        for (auto p : evaluations) {
            // Triangulation.
            CDT cdt_new = p.second.second;

            // Method.
            std::string method = p.second.first;

            // Updates the pherormones for this option.
            collect_pherormone(cdt_new, cdt_old, pherormones_collected, method, a, b);
        }

        // Evaporates the pherormones.
        evaporate_pherormones(t_values, pherormones_collected, l);

        // Tracks the progress of the triangulation.
        track_progress(L, c);

        // Gets the current time.
        TimePoint end = std::chrono::steady_clock::now();

        // Checks if the program should terminate.
        if (this->shouldTimeout(start, end, 2) && this->restrict_run) break;
    }

    // Updates cdt.
    cdt = best_cdt_achieved;

    // Checks if randomization was used.
    if (randomization_on) {
        parameters["randomization"] = 1.0;
    }
}

// Collects the pherormone of the ant.
void Problem::collect_pherormone(CDT const& cdt_new, CDT const& cdt_old, std::map<std::string, double>& pherormones_collected, std::string const& method, double const& a, double const& b) {
    // Calculates the pherormone.
    double pherormone_value = 0.0;

    // Checks if the method reduced the count of obtuse triangles.
    if (geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary()) < geometry::obtuse_triangle_count(cdt_old, this->graph.getPolygonRegionBoundary())) {
        pherormone_value = 1.0/(a*geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary())+b*this->getSteinerPoints(cdt_new).size());
    }

    // Collects the pherormone.
    pherormones_collected[method] += pherormone_value;
}

// Used by ant colony, improves the triangulation.
string Problem::improve_triangulation(CDT& cdt, FaceHandle const& f, std::map<std::string, double>& t_values, int const& x, int const& y, bool& randomization_on) {
    // Creates a random device and a generator.
    std::random_device rd;
    std::mt19937 gen(rd());

    // Gets the r values.
    double r = geometry::get_r_value(f);

    // Holds the h values.
    std::map<std::string, double> h_values = geometry::get_h_values(CDT(cdt), f, this->graph.getPolygonRegionBoundary());

    // Sum of values.
    double sum = pow(t_values["midpoint"], x)*std::pow(h_values["midpoint"], y)+pow(t_values["projection"], x)*std::pow(h_values["projection"], y)+pow(t_values["circumcenter"], x)*std::pow(h_values["circumcenter"], y)+pow(t_values["mean"], x)*std::pow(h_values["mean"], y);

    // Creates a distribution for picking a randomized method.
    std::bernoulli_distribution methods_dis(0.3);

    // Checks if randomization is turned on, in which case with prob 0.3 adds a random steiner.
    if (randomization_on && methods_dis(gen)) {
        // Creates a distribution for picking a randomized method.
        std::uniform_int_distribution<> methods_dis(0,1);

        // Picks a method at random.
        if (methods_dis(gen)) {
            geometry::add_random_point_on_height(cdt, f);
            return "random";
        } else {
            geometry::add_random_point_on_mid_segment(cdt, f);
            return "random";
        }
    }

    // Creates a distribution for picking a steiner option.
    std::discrete_distribution<> steiner_method_distribution({pow(t_values["midpoint"], x)*std::pow(h_values["midpoint"], y)/sum, pow(t_values["projection"], x)*std::pow(h_values["projection"], y)/sum,pow(t_values["circumcenter"], x)*std::pow(h_values["circumcenter"], y)/sum,pow(t_values["mean"], x)*std::pow(h_values["mean"], y)/sum});

    // Does an experiement to pick a method.
    int method_exp = steiner_method_distribution(gen);

    // Checks which method should be used.
    if (method_exp == 0) {
        // Adds the mid point.
        geometry::add_mid_point_no_flip(cdt, f);

        // Returns the method that was used.
        return "midpoint";
    } else if (method_exp == 1) {
        geometry::add_projection_point_no_flip(cdt, f);

        // Returns the method that was used.
        return "projection";
    } else if (method_exp == 2) {
        bool added = geometry::add_circumcenter_point_no_flip(cdt, f, this->graph.getPolygonRegionBoundary());

        // Adds a centroid point if the circumcenter didn't work.
        if (!added) {
            geometry::add_projection_point_no_flip(cdt, f);
        }

        // Returns the method that was used.
        return "circumcenter";
    } else if (method_exp == 3) {
        bool added = geometry::add_polygon_center_point_no_flip(cdt, f, this->graph.getPolygonRegionBoundary());

        // Adds a centroid point if the centroid of the polygon didn't work.
        if (!added) {
            geometry::add_projection_point_no_flip(cdt, f);
        }

        // Returns the method that was used.
        return "mean";
    }
}

// Used by ant colony, improves the triangulation.
double Problem::evaluate_triangulation(CDT const& cdt_new, CDT const& cdt_old, double const& a, double const& b) {
    // Checks if obtuse triangles have been eliminated.
    if (!geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary())) return 0;

    // Calculates the old and new energy.
    double old_energy = a*geometry::obtuse_triangle_count(cdt_old, this->graph.getPolygonRegionBoundary())+b*this->getSteinerPoints(cdt_old).size()*b;
    double new_energy = a*geometry::obtuse_triangle_count(cdt_new, this->graph.getPolygonRegionBoundary())+b*this->getSteinerPoints(cdt_new).size()*b;

    // Returns the difference.
    return new_energy-old_energy;
}


// Evaporates the pherormones.
void Problem::evaporate_pherormones(std::map<std::string, double>& t_values, std::map<std::string, double> pherormones_collected, double lambda) {
    // Updates the t values.
    t_values["midpoint"] = (1.0-lambda)*t_values["midpoint"]+pherormones_collected["midpoint"];
    t_values["projection"] = (1.0-lambda)*t_values["projection"]+pherormones_collected["projection"];
    t_values["circumcenter"] = (1.0-lambda)*t_values["circumcenter"]+pherormones_collected["circumcenter"];
    t_values["mean"] = (1.0-lambda)*t_values["mean"]+pherormones_collected["mean"];
}

// Solves the problem using the genetic algorithm.
void Problem::solveGeneticAlgorithm(CDT& cdt, std::map<std::string, double> parameters) {
    // This represents the individual.
    class GeneticAlgorithm {
        private:
            // A struct representing the individual. 
            class Individual {
                public:
                    // Important.
                    CDT cdt;                                                         // Triangulation.
                    std::vector<std::pair<std::string, geometry::Triangle>> steiner; // Steiner points.
                    Polygon boundary;                                                // Boundary
                public:
                    // Default constructor.
                    Individual(void) {};

                    Individual(CDT const& cdt, Polygon const& boundary) {
                        this->cdt = cdt;
                        this->boundary = boundary;
                    }

                    // Calculates the fitness level of the individual.
                    double getFitnessLevel(void) const {
                        return geometry::obtuse_triangle_count(cdt, this->boundary);
                    }

                    // Adds a steiner point.
                    void addSteinerPoint(std::string const& method, geometry::Triangle const& t) {
                        // Checks which method was used.
                        if (method == "projection") {
                            // Adds the point.
                            geometry::add_projection_point_no_flip(this->cdt, t);

                            // Stores the information.
                            this->steiner.push_back(std::make_pair(method, t));
                        } else if (method == "midpoint") {
                            // Adds the point.
                            geometry::add_mid_point_no_flip(this->cdt, t);

                            // Stores the information.
                            this->steiner.push_back(std::make_pair(method, t));
                        } else if (method == "centroid") {
                            // Adds the point.
                            geometry::add_centroid_point_no_flip(this->cdt, t);

                            // Stores the information.
                            this->steiner.push_back(std::make_pair(method, t));
                        } else if (method == "polygon_center") {
                            // Adds the point.
                            if (geometry::add_polygon_center_point_no_flip(this->cdt, t, this->boundary)) {
                                // Stores the information.
                                this->steiner.push_back(std::make_pair(method, t));
                            } else {
                                // Adds the point.
                                geometry::add_projection_point_no_flip(this->cdt, t);

                                // Stores the information.
                                this->steiner.push_back(std::make_pair("projection", t));
                            }
                        } else if (method == "circumcenter") {
                            // Adds the point.
                            if (geometry::add_circumcenter_point_no_flip(this->cdt, t, this->boundary)) {
                                // Stores the information.
                                this->steiner.push_back(std::make_pair(method, t));
                            } else {
                                // Adds the point.
                                geometry::add_projection_point_no_flip(this->cdt, t);
                                
                                // Stores the information.
                                this->steiner.push_back(std::make_pair("projection", t));
                            }
                        }
                    }
            };

            // Important.
            int population_size;        // Population size.
            double mutation_rate;          // Mutation rate.
            int max_generation;         // Generations.
            Polygon boundary;           // The region in which points can be added.
            CDT cdt;  // The original triangulation before mutations.

            // The population.
            std::vector<Individual> population;

            // Initializes the population.
            void initializePopulation(void) {
                // Creates individuals and mutates them.
                for (int i = 0; i < this->population_size; i++) {
                    Individual ind = Individual(this->cdt, this->boundary);
                    this->mutateIndividual(ind);
                    this->population.push_back(ind);
                }
            }

            // Mutates the individual.
            void mutateIndividual(Individual& ind) {
                // Gets the obtuse triangles.
                vector<geometry::Triangle> obtuse_triangles = geometry::get_obtuse_triangles_vector(ind.cdt, ind.boundary);

                // Creates a random device and a generator.
                std::random_device rd;
                std::mt19937 gen(rd());

                // Creates a uniform distribution.
                std::uniform_int_distribution<int> obtuse(0, obtuse_triangles.size()-1);

                // Picks a random triangle.
                geometry::Triangle t = obtuse_triangles[obtuse(gen)];

                // Resolves the triangle.

                std::uniform_int_distribution<int> methods(0, 4);

                int pick = methods(gen);

                if (pick == 0) {
                    ind.addSteinerPoint("projection", t);
                } else if (pick == 1) {
                    ind.addSteinerPoint("midpoint", t);
                } else if (pick == 2) {
                    ind.addSteinerPoint("centroid", t);
                } else if (pick == 3) {
                    ind.addSteinerPoint("polygon_center", t);
                } else if (pick == 4) {
                    ind.addSteinerPoint("circumcenter", t);
                }

            }

            // Evaluates the fitness of the population.
            void evaluateFitness(void) {
                std::stable_sort(this->population.begin(), this->population.end(), [](Individual const& a, Individual const& b) {return a.getFitnessLevel() < b.getFitnessLevel();});
            }

            // Selects the most fit individuals.
            void selectIndividuals(void) {
                this->population.resize(this->population_size/2);
            }

            // Mates the individuals.
            void mateIndividuals(void) {
                int current_population_size = this->population.size();

                // Runs until the population grows back to max population.
                while(this->population.size() < this->population_size) {
                    // Selects two individuals at random.
                    Individual a = this->population[rand()%current_population_size];
                    Individual b = this->population[rand()%current_population_size];

                    // This will be the child individual.
                    Individual child = a;

                    // Adds the dna of the second individual.
                    for (auto p : b.steiner) {
                        child.addSteinerPoint(p.first, p.second);
                    }

                    population.push_back(child);
                }
            }

            // Mutates the individuals.
            void mutateIndividuals(void) {
                // Creates a random device and a generator.
                std::random_device rd;
                std::mt19937 gen(rd());

                // Creates a bernoulli distribution.
                std::bernoulli_distribution brn(this->mutation_rate);

                // Stores the individuals.
                std::vector<std::future<void>> futures;

                // Tries to mutate the population.
                for (auto & ind : this->population) {
                    if (brn(gen)) {
                        futures.push_back(std::async(std::launch::async, [&]() {mutateIndividual(ind);}));
                    }
                }

                for (auto& fut : futures) {
                    fut.get();
                }
            }

            // Gets the fittest individual from the population.
            Individual getFittestIndividual(void) const {
                return this->population[0];
            }

            // Checks if the algorithm should stop.
            bool isGeneticAlgorithmDone(void) const {
                return this->getFittestIndividual().getFitnessLevel() == 0;
            }

        public:
            // Constructor of the class.
            GeneticAlgorithm(CDT const& cdt, int const& population_size, double const& mutation_rate, int const& max_generation, Polygon const& boundary) {
                this->population_size = population_size;
                this->mutation_rate = mutation_rate;
                this->max_generation = max_generation;
                this->boundary = boundary;
                this->cdt = cdt;
            }

            // Runs the genetic algorithm.
            CDT runGeneticAlgorithm(void) {
                // Initializes the population.
                this->initializePopulation();

                // Gets the start time.
                TimePoint start = std::chrono::steady_clock::now();

                // Runs for generations.
                for (int i = 0; i < this->max_generation; i++) {
                    // Checks if the algorithm should stop.
                    if (this->isGeneticAlgorithmDone()) break;
                    this->evaluateFitness();
                    this->selectIndividuals();
                    this->mateIndividuals();
                    this->mutateIndividuals();

                    // Gets the current time.
                    TimePoint end = std::chrono::steady_clock::now();

                    // Checks if the program should terminate.
                    if (Problem::shouldTimeout(start, end, 10)) break;
                }

                return this->getFittestIndividual().cdt;
            }
    };

    // Creates a genetic algorithm instance.
    GeneticAlgorithm ga(cdt, parameters["population"], parameters["mutation_rate"], parameters["generations"], this->graph.getPolygonRegionBoundary());

    // Runs the ga.
    cdt = ga.runGeneticAlgorithm();
 }

// Returns the steiner points.
vector<Point> Problem::getSteinerPoints(CDT const& cdt) {
    // Gets the points of the pslg.
    vector<int> points_x = this->graph.getPointsX();
    vector<int> points_y = this->graph.getPointsY();

    vector<Point> points;

    for (int i = 0; i < this->graph.getNumPoints(); i++) {
        points.push_back(Point(points_x[i], points_y[i]));
    } 

    // A vector that holds the steiner points.
    vector<Point> steiner;

    for (auto v : cdt.finite_vertex_handles()) {
        // Checks if the point is a steiner points.
        bool found = false;
        for (auto p : points) {
            if (v->point() == p) {
                found = true;
            }
        }

        if (!found && !(this->graph.getPolygonRegionBoundary().bounded_side(v->point()) == CGAL::ON_UNBOUNDED_SIDE)) steiner.push_back(v->point());
    }

    // Returns the steiner points.
    return steiner;
}

// Tracks the convergence.
void Problem::track_convergence(CDT const& cdt_old, CDT const& cdt_new, double& convergence_sum) {
    // Calculates the obtuse triangles of the solutions.
    double old_obtuse_count = geometry::obtuse_triangle_count(cdt_old, this->graph.getPolygonRegionBoundary());
    double new_obtuse_count = geometry::obtuse_triangle_count(cdt_old, this->graph.getPolygonRegionBoundary());

    // Calculates the number of steiner points of the old and new solutions.
    double old_steiner_count = this->getSteinerPoints(cdt_old).size();
    double new_steiner_count = this->getSteinerPoints(cdt_new).size();
    
    // Checks if the old obtuse count or the old steiner count is 0.
    // Calculates the convergence.
    double v = std::log2(new_obtuse_count/old_obtuse_count)/std::log2(new_steiner_count/old_steiner_count);

    // Adds the value to the convergence.
    convergence_sum += v;
}

// Exports the solution.
void Problem::exportSolution(CDT const& cdt, std::map<std::string, double>& parameters) {
    // Gets the steiner points.
    vector<Point> steiner_points = this->getSteinerPoints(cdt);
    vector<string> steiner_x;
    vector<string> steiner_y;

    // Gets the rational coordinates of the steiner points.
    for (auto p : steiner_points) {
        string x  = get_rational(p.x());
        string y  = get_rational(p.y());

        steiner_x.push_back(x);
        steiner_y.push_back(y);
    }

    // Creates the property tree used for creating the json.
    boost::json::object obj;
    
    // Adds the mandatory content type attribute.
    obj["content_type"] = "CG_SHOP_2025_Solution";

    // Adds the instance uid.
    obj["instance_uid"] = this->graph.getInstanceUid();
    
    // Holds the x ,y steiner points.
    boost::json::array steiner_x_arr;
    boost::json::array steiner_y_arr;

    // Fills the json arrays.
    for (auto x : steiner_x) {
        steiner_x_arr.push_back(boost::json::value(x));
    }

    for (auto y : steiner_y) {
        steiner_y_arr.push_back(boost::json::value(y));
    }
    // Adds the steiner points.
    obj["steiner_points_x"] = steiner_x_arr;
    obj["steiner_points_y"] = steiner_y_arr;
    

    // Holds the points of the triangulation in order.
    vector<Point> points;

    // These vectors hold the x,y values of the points in order.
    vector<int> points_x = this->graph.getPointsX();
    vector<int> points_y = this->graph.getPointsY();

    // Fills the vector with the original points of the triangulation.
    for (int i = 0; i < points_x.size(); i++) {
        points.push_back(Point(points_x[i], points_y[i]));
    }

    // Fills the vector with the steiner points.
    points.insert(points.end(), steiner_points.begin(), steiner_points.end());

    // A json array holding the edges.
    boost::json::array edges_arr;

    // Adds the edges as points.
    for (auto e : cdt.finite_edges()) {
        FaceHandle f = e.first;
        int i = e.second;
        
        if (geometry::is_bounded(cdt, e, this->graph.getPolygonRegionBoundary())) {

            // An array holding the edge.
            boost::json::array edge_arr;

            // The points forming the edge.
            Point pa = f->vertex(f->cw(i))->point();
            Point pb = f->vertex(f->ccw(i))->point();

            // Indexes of the points.
            int index_a, index_b;

            // Finds the index of the points.
            for (int i = 0; i < points.size(); i++) {
                if (points[i].x() == pa.x() && points[i].y() == pa.y()) {
                    index_a = i;
                } else if (points[i].x() == pb.x() && points[i].y() == pb.y()) {
                    index_b = i;
                }
            }

            // Adds the points that form the edge to the edge array..
            edge_arr.push_back(boost::json::value(index_a));
            edge_arr.push_back(boost::json::value(index_b));

            // Adds the edge to the array of edges.
            edges_arr.push_back(edge_arr);
        }
    } 

    // Adds the edges to the json.
    obj["edges"] = edges_arr;

    // Adds the numbers of obtuse triangles to the json.
    obj["obtuse_count"] = boost::json::value(geometry::obtuse_triangle_count(cdt, this->graph.getPolygonRegionBoundary()));
    
    // Adds the name of the method.
    obj["method"] = this->method;

    // Creates an object for the parameters.
    boost::json::object parameters_obj;


    // Fills the object with the parameters.
    for (auto p : this->parameters) {
        // Checks if the parameter is L or k.
        if (p.first == "L" || p.first == "k") {
            parameters_obj[p.first] = boost::json::value(int(p.second));
        } else if (p.first != "randomization") {
            parameters_obj[p.first] = boost::json::value(float(p.second));
        }
    }

    // Stores the parameters.
    obj["parameters"] = parameters_obj;

    // Stores the case of the problem.
    obj["instance_case"] = this->problem_case;

    // Checks if randomization was used.
    if (int(parameters["randomization"])) {
        obj["randomization"] = true;
    } else {
        obj["randomization"] = false;
    }
    // Creates a json file.
    std::ofstream out(this->output_path);

    // Holds the contents of the json.
    std::string out_string = boost::json::serialize(obj);

    // Writes the results to the json file.
    if (out.is_open()) {
        out << out_string;
        out.close();
    } else {
        std::cerr << "Couldn't create the json file for the output." << std::endl;
        exit(-1);
    }
}

// Tracks if the program should terminate.
bool Problem::shouldTimeout(TimePoint const& start, TimePoint const& end, int const& total_time_budget) {
    // Gets the duration.
    auto duration = std::chrono::duration_cast<std::chrono::minutes>(end-start);

    // Checks if the method is out of budget.
    if (duration.count() >= total_time_budget) {
        return true;
    } else {
        return false;
    }
}

// Destructor of problem.
Problem::~Problem() {}