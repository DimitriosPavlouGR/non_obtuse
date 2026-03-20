// Include once.
#pragma once

// Dependencies.
#include "common.hpp"
#include "pslg.hpp"
#include "geometry.hpp"
#include "problem.hpp"

// A class used for graphing the graph.
class GraphWidget: public QWidget {
    private:
        // The graph to be drawn.
        PSLG graph;

        // The triangulation to be drawn.
        CDT triangulation;

        // Holds the steiner points.
        std::vector<Point> steiner_points;
    protected:
        // Paints the event.
        void paintEvent(QPaintEvent *event) override;
    public:
        // Constructs the graph widget.
        GraphWidget(QWidget *parent=NULL):QWidget(parent){}

        // Sets the PSLG.
        void setPSLG(PSLG graph);

        // Sets the triangulation.
        void setTriangulation(CDT triangulation);

        // Sets the steiner points.
        void setSteinerPoints(std::vector<Point> const& steiner_points);
};