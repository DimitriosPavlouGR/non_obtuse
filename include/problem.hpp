// Include once.
#pragma once

// Dependencies.
#include "common.hpp"
#include "pslg.hpp"
#include "geometry.hpp"
#include "../include/preprocess.hpp"

// A class representing the problem.
class Problem {
    private:
        // Used by ant colony, improves the triangulation.
        string improve_triangulation(CDT& cdt, FaceHandle const& f, std::map<std::string, double>& t_values, int const& x, int const& y, bool& randomization_on);
        
        // Used by ant colony, improves the triangulation.
        double evaluate_triangulation(CDT const& cdt_new, CDT const& cdt_old, double const& a, double const& b);

        // Collects the pherormone of the ant.
        void collect_pherormone(CDT const& cdt_new, CDT const& cdt_old, std::map<std::string, double>& pherormones_collected, std::string const& method, double const& a, double const& b);
        
        // Evaporates the pherormones.
        void evaporate_pherormones(std::map<std::string, double>& t_values, std::map<std::string, double> pherormones_collected, double lambda);

        // Solves the problem using local maximizatation.
        void solveLocalSearch(CDT& cdt, std::map<std::string, double>& parameters);

        // Solves the problem using simulated annealing.
        void solveSimulatedAnnealing(CDT& cdt, std::map<std::string, double>& parameters);

        // Solves the problem using simulated annealing.
        void solveSimulatedAnnealing2(CDT& cdt, std::map<std::string, double> parameters);

        // Solves the problem using ant colony optimization.
        void solveAntColonyOptimization(CDT& cdt, std::map<std::string, double>& parameters);

        // Solves the problem using the genetic algorithm.
        void solveGeneticAlgorithm(CDT& cdt, std::map<std::string, double> parameters);
        
        // Tracks the progress of the triangulation.
        void track_progress(double target, double current);

        // Tracks the convergence.
        void track_convergence(CDT const& cdt_old, CDT const& cdt_new, double& convergence_sum);

        // Tracks if the program should terminate.
        static bool shouldTimeout(TimePoint const& start, TimePoint const& end, int const& total_time_budget);

        // Tracks if the run should be restricted.
        bool restrict_run;
    public:
        // The graph to be triangulated.
        PSLG graph;

        // Holds the parameters of the problem and the method.
        std::string method;
        std::map<std::string, double> parameters;
        bool delunay;
        preprocess::INPUT_CASE problem_case;

        // Holds the input output paths.
        string input_path, output_path;

        // Constructs the problem.
        Problem(std::string const& input_path, std::string const& output_path, bool const& preselect_params, bool const& restrict_run);

        // Solves the problem.
        CDT solve(void);

        // Triangulates the graph and returns the new pslg.
        void solveDelaunay(CDT& cdt);

        // Returns the steiner points.
        vector<Point> getSteinerPoints(CDT const& cdt);

        // Exports the solution.
        void exportSolution(CDT const& cdt, std::map<std::string, double>& parameters);
        
        // Gets the rational values of the coordinate.
        static string get_rational(const K::FT& coord);
        
        // Sets the paths for the problem.
        void setPaths(std::string input_path, std::string output_path);

        // Destroys the problem.
        ~Problem();
};