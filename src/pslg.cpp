// Dependencies.
#include "../include/pslg.hpp"
#include <algorithm>
#include <vector>
#include <stdexcept>
#include <iostream>

// The code of pslg's methods.

// A default constructor.
PSLG::PSLG() {}

// Constructs the pslg.
PSLG::PSLG(string uid, int num_p, vector<int> x, vector<int> y, vector<int> reg_b, int num_con, vector<vector<int>> additional_con) {
    instance_uid = uid;  // Unique identifier for the istance.
    num_points = num_p;// Number of points in the graph.
    points_x = x; // Vector of x-coordinates of the points.
    points_y = y;// Vector of y-coordinates of the points.
    region_boundary = reg_b; // Vector defining the boundary of the region.
    num_constraints = num_con;// Number of constraints in the graph.
    additional_constraints = additional_con; // Additional constrained (edges) to be considered.

    Polygon temp;

    // Creates the region of boundary.
    for (auto i : region_boundary) {
        temp.push_back(Point(points_x[i], points_y[i]));
    }

    this->boundary = temp;
}   


string PSLG::getInstanceUid(void) const {
    return instance_uid;// Returns the unique instance ID
}
int PSLG::getNumPoints(void) const {
    return num_points;// Returns the number of points
}    
vector<int> PSLG::getPointsX(void) const {
    return points_x;// Returns the x-coordinates of the points
}
vector<int> PSLG::getPointsY(void) const {
    return points_y;// Returns the y-coordinates of the points
}
vector<int> PSLG::getRegionBoundary(void) const{
    return region_boundary;// Returns the region boundary points
}      
int PSLG::getNumConstraints(void) const {
    return num_constraints;// Returns the number of constraints
}                 
vector<vector<int>> PSLG::getAdditionalConstraints(void) const {
    return additional_constraints;// Returns the additional constraints
}

Polygon PSLG::getPolygonRegionBoundary(void) const{
    return this->boundary;
}

// Setters.


void PSLG::setInstanceUid(string uid){
    instance_uid = uid;// Set the unique instance ID
}

void PSLG::setNumPoints(int num_p){
    num_points = num_p;// Set the number of points
}       

void PSLG::setPointsX(vector<int> x){
    points_x = x;// Set the x-coordinates of the points
}        

void PSLG::setPointsY(vector<int> y){
    points_y = y;// Set the y-coordinates of the points
}

void PSLG::setRegionBoundary(vector<int> reg_b){
    region_boundary = reg_b;// Set the region boundary points
    Polygon temp;

    // Creates the region of boundary.
    for (auto i : region_boundary) {
        temp.push_back(Point(points_x[i], points_y[i]));
    }

    this->boundary = temp;
}    

void PSLG::setNumConstraints(int num_con){
    num_constraints = num_con;// Set the number of constraints
}

void PSLG::setAdditionalConstraints(vector<vector<int>> additiolal_con){
    additional_constraints = additiolal_con;// Set the additional constraints
}

// Check if a specific x-coordinate exists in the points.
bool PSLG::findPointX(int value){
    return std::find(points_x.begin(), points_x.end(), value) != points_x.end();
}

// Check if a specific y-coordinate exists in the points.
bool PSLG::findPointY(int value){
    return std::find(points_y.begin(), points_y.end(), value) != points_y.end();
}

// Add an x-coordinate to the list of points.
void PSLG::pushPointX(int value){
    points_x.push_back(value);
}

// Add an y-coordinate to the list of points.
void PSLG::pushPointY(int value){
    points_y.push_back(value);
}

// Remove a specific x-coordinate from the list of points.
void PSLG::removePointX(int value){
    points_x.erase(std::remove(points_x.begin(), points_x.end(), value), points_x.end());
}

// Remove a specific y-coordinate from the list of points.
void PSLG::removePointY(int value){
    points_x.erase(std::remove(points_y.begin(), points_y.end(), value), points_y.end());
}

// Delaunay triangulation.
CDT PSLG::delaunayTriangulation(){
    // Creates a vector of points from the x and y coordinates.
    std::vector<Point> points;
    for(size_t i = 0; i< points_x.size(); ++i){
        points.push_back(Point(points_x[i], points_y[i]));
    }

    // Creates a constrained delaunay triangulation. 
    CDT cdt;
    cdt.insert(points.begin(), points.end());

    // Insert additional constraints (edges) into the triangulation.
    for(auto constraint : additional_constraints){
        this->constraints_ids.emplace(cdt.insert_constraint(points[constraint[0]], points[constraint[1]]));
    }

    // Insert region boundary constraints into the triangulation
    for (int i = 0; i < this->region_boundary.size()-1; i++) {
        this->constraints_ids.emplace(cdt.insert_constraint(Point(this->points_x[this->region_boundary[i]], this->points_y[this->region_boundary[i]]), Point(this->points_x[this->region_boundary[i+1]], this->points_y[this->region_boundary[i+1]])));
    }

    // Closes the boundary by connecting the last point back to the first.
    this->constraints_ids.emplace(cdt.insert_constraint(Point(this->points_x[this->region_boundary[this->region_boundary.size()-1]], this->points_y[this->region_boundary[this->region_boundary.size()-1]]), Point(this->points_x[this->region_boundary[0]], this->points_y[this->region_boundary[0]])));
    
    // Returns the constrained delaunay triangulation.
    return cdt;
}

// Gets the constraint ids.
std::set<CDT::Constraint_id> PSLG::get_constraint_ids() {
    return this->constraints_ids;
}

// Default destructor.
PSLG::~PSLG() {
    return;
}

