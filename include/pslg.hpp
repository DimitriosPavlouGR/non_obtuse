// Include once.
#pragma once

// Dependencies.
#include "common.hpp"

// A class representing the PSLG.
class PSLG {
    private:
        // A unique identifier for the problem.
        string instance_uid;

        // Number of points in PSLG.
        int num_points;

        // Vector holding the x coordinates.                     
        vector<int> points_x;

        // List holding y coordinates.
        vector<int> points_y;

        // Holds the points that are at the boundary.
        vector<int> region_boundary;

        // Number of constrained edges.
        int num_constraints;

        // A vector holding the additional constrains in the form of [a,b], where a,b are indexes of points.
        vector<vector<int>> additional_constraints;

        // Holds the constraints.
        std::set<CDT::Constraint_id> constraints_ids;

        // A polygon representing the region of boundary.
        Polygon boundary;
    public:
        // Default constructor of pslg.
        PSLG();

        // Constructor of pslg.
        PSLG(string uid, int num_p, vector<int> x, vector<int> y, vector<int> reg_b, int num_con, vector<vector<int>> additional_con);

        ///////////////////////
        // Getter functions. //
        ///////////////////////

        // Returns the instance uid.
        string getInstanceUid(void) const;

        // Returns the number of points.
        int getNumPoints(void) const;

        // Returns the x coordinates.
        vector<int> getPointsX(void) const;

        // Returns the y coordinates.                 
        vector<int> getPointsY(void) const;

        // Returns the region of boundary.                  
        vector<int> getRegionBoundary(void) const;

        Polygon getPolygonRegionBoundary(void) const;

        // Returns the number of constrains.           
        int getNumConstraints(void) const;

        // Gets the additional constrains.           
        vector<vector<int>> getAdditionalConstraints(void) const;

        /////////////
        // Setters //
        /////////////

        // Sets the instance uid of the problem.
        void setInstanceUid(string uid);

        // Sets the number of points.
        void setNumPoints(int num_p);

        // Sets the x coordinates.                      
        void setPointsX(vector<int> x);

        // Sets the y coordinates.              
        void setPointsY(vector<int> y);

        // Sets the region of boundary.             
        void setRegionBoundary(vector<int> reg_b);

        // Sets the number of constrains.           
        void setNumConstraints(int num_con);

        // Sets the additional constrains.            
        void setAdditionalConstraints(vector<vector<int>> additiolal_con);

        // Looks for an x coordinate.
        bool findPointX(int value);

        // Looks for a y coordinate.
        bool findPointY(int value);

        // Adds an x coordinate.
        void pushPointX(int value);

        // Adds a y coordinate.
        void pushPointY(int value);

        // Removes a specific x coordinate.
        void removePointX(int value);

        // Removes a specific y coordinate.
        void removePointY(int value);

        // Gets the constraint ids.
        std::set<CDT::Constraint_id> get_constraint_ids();
        
        // Does a constrained delaunay triangulation of the graph.
        CDT delaunayTriangulation();

        // Default destructor.
        ~PSLG();
};