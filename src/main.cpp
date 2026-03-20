// Dependencies.
#include "../include/problem.hpp"
#include "../include/graphwidget.hpp"

// The code of Problem's methods.
#include <gmp.h>

// Main function.
int main(int argc, char** argv) {
    // Checks the number of arguments.
    if (argc < 5) {
        std::cerr << "[Error] : No -i or -o path specified." << std::endl;
        exit(-1);
    }

    // These are the input and output paths.
    string input_path, output_path;

    // Finds the input output paths.
    if (std::string(argv[1]) == "-i" && std::string(argv[3]) == "-o") {
        input_path = argv[2];
        output_path = argv[4];
    } else if (string(argv[3]) == "-i" && string(argv[1]) == "-o") {
        input_path = argv[4];
        output_path = argv[2];
    } else {
        std::cerr << "\033[91m[Error] : You have to call the program with parameters -i,-o followed by the source and destination paths.\033[0m" << std::endl;
        exit(-1);
    }

    // Tracks if preselected parameters should be used.
    bool use_preselected_params = false;
    
    // Tracks if the result should be drawn.
    bool draw_result = false;

    // Tracks if the execution of the programs should be restricted to two minutes.
    bool restrict_run = false;

    // Checks if preselected parameters should be used.
    for (int i = 0; i < argc; i++) {
        if (std::string(argv[i]) == "-preselected_params") {
            use_preselected_params = true;
        } else if (std::string(argv[i]) == "-draw") {
            draw_result = true;
        } else if (std::string(argv[i]) == "-2min_run") {
            restrict_run = true;
        }
    }

    // Creates an instance of the problem.
    Problem p = Problem(input_path, output_path, use_preselected_params, restrict_run);

    // Triangulates the graph.
    CDT solution = p.solve();

    // Exports the solution to a .json.
    p.exportSolution(solution, p.parameters);

    // Checks if the triangulation should be drawn.
    if (draw_result) {
        // Creates a qapplication.
        QApplication qapp(argc, argv);

        // This widget is used for displaying the triangulation.
        GraphWidget w;

        // Resizes the window to 720p.
        w.resize(1200, 720);

        // Shows the triangulation.
        w.setPSLG(p.graph);
        w.setTriangulation(solution);
        w.setSteinerPoints(p.getSteinerPoints(solution));
        w.show();

        // Runs the qapp.
        return qapp.exec();
    } else {
        // Success.
        return 0;
    }
}