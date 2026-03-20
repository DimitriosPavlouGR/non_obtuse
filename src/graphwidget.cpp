// Dependencies.
#include "../include/graphwidget.hpp"

// Implementation of GraphWidget's methods.

// Paints the PSLG.
void GraphWidget::paintEvent(QPaintEvent *event) {
    // X and Y points.
    vector<int> x_points = graph.getPointsX();
    vector<int> y_points = graph.getPointsY();

    // Defines the painter.
    QPainter painter(this);

    int max_x = *std::max_element(x_points.begin(), x_points.end());
    int min_x = *std::min_element(x_points.begin(), x_points.end());
    int max_y = *std::max_element(y_points.begin(), y_points.end());
    int min_y = *std::min_element(y_points.begin(), y_points.end());

    // Makes the graph fit in the screen.
    QRect logicalWindow(min_x, min_y, abs(max_x-min_x), abs(max_y-min_y));
    painter.setWindow(logicalWindow);
   
    // Sets the view port.
    QRect viewport(0, 0, width(), height());
    painter.setViewport(viewport);

    // This is the scale of edges / vertices based on max / min point values.
    int scale = std::max(abs(max_x-min_x), abs(max_y-min_y))/200;
    
    // Colors the edges black.
    QPen edge_pen(Qt::black);
    edge_pen.setWidth(scale);
    painter.setPen(edge_pen);


    // (X,Y) Points.
    vector<Point> points;

    // Converts the points into 2D points.
    for (int i = 0; i < graph.getNumPoints(); i++) {
        points.push_back(Point(x_points[i], y_points[i]));
    }
    
    // Colors the additional edges green.
    QPen tri_edge_pen(Qt::green);
    tri_edge_pen.setWidth(scale);
    painter.setPen(tri_edge_pen);
    
    // This pen is used for coloring obtuse triangles.
    QPen obtuse(Qt::cyan);
    obtuse.setWidth(scale);
    painter.setPen(obtuse);

    // Creates the bounded region.
    vector<int> points_x = graph.getPointsX();
    vector<int> points_y = graph.getPointsY();
    vector<int> region_boundary = graph.getRegionBoundary();

    Polygon boundary;
    for (auto i : region_boundary) {
        boundary.push_back(Point(points_x[i], points_y[i]));
    }

    // Sets the pen for painting green edges.
    painter.setPen(tri_edge_pen);

    // Goes through the edges.
    for (auto f : this->triangulation.finite_face_handles()) {
        // Checks if the face is outside the region of boundary.
        if (geometry::is_bounded(this->triangulation, f, boundary)) {
            for (int i = 0; i < 3; i++) {
                Point a = f->vertex(i)->point();
                Point b = f->vertex((i+1) % 3)->point();

                painter.drawLine(QPointF(CGAL::to_double(a.x()), CGAL::to_double(a.y())), QPointF(CGAL::to_double(b.x()), CGAL::to_double(b.y())));
            }
        }    
    }   

    // Sets the pen for obtuse triangles.
    painter.setPen(obtuse);

    // Paints the obtuse triangles.
    for (auto f : this->triangulation.finite_face_handles()) {
        // Checks if the face is outside the region of boundary.
        if (geometry::is_bounded(this->triangulation, f, boundary) && geometry::is_obtuse(f)) {
            for (int i = 0; i < 3; i++) {
                Point a = f->vertex(i)->point();
                Point b = f->vertex((i+1) % 3)->point();

                painter.drawLine(QPointF(CGAL::to_double(a.x()), CGAL::to_double(a.y())), QPointF(CGAL::to_double(b.x()), CGAL::to_double(b.y())));
            }
        }    
    }  

    // This pen is used for the constrained edges.
    QPen c_pen(Qt::black);
    c_pen.setWidth(scale);
    painter.setPen(c_pen);

    // Draws the constrained edges.
    for (auto e : this->triangulation.constrained_edges()) {
        FaceHandle f = e.first;
        int edge = e.second;

        Segment s(f->vertex(f->cw(edge))->point(), f->vertex(f->ccw(edge))->point());

        painter.drawLine(QPointF(CGAL::to_double(s.source().x()), CGAL::to_double(s.source().y())), QPointF(CGAL::to_double(s.target().x()), CGAL::to_double(s.target().y())));
    }

    // This is a red pen used for coloring the edges.
    QPen edge_pen_red(Qt::red);
    edge_pen_red.setStyle(Qt::DashLine);
    edge_pen_red.setWidth(scale);
    painter.setPen(edge_pen_red);

    // Draws the region of boundary.
    for (int i = 1; i < region_boundary.size(); i++) {
        // Draws an edge of the region of boundary.
        painter.drawLine(QPointF(CGAL::to_double(points[region_boundary[i-1]].x()), CGAL::to_double(points[region_boundary[i-1]].y())), QPointF(CGAL::to_double(points[region_boundary[i]].x()), CGAL::to_double(points[region_boundary[i]].y())));
    }

    // Draws the last edge of the region of boundary.
    painter.drawLine(QPointF(CGAL::to_double(points[region_boundary[region_boundary.size()-1]].x()), CGAL::to_double(points[region_boundary[region_boundary.size()-1]].y())), QPointF(CGAL::to_double(points[region_boundary[0]].x()), CGAL::to_double(points[region_boundary[0]].y())));

    // This is pen used for coloring the vertices of the graph;
    QPen vertex_pen(Qt::blue);
    vertex_pen.setWidth(scale*2);

    QPen steiner_pen(Qt::red);
    steiner_pen.setWidth(scale*2);

    // Draws the points.
    for (auto p = this->triangulation.points_begin(); p != this->triangulation.points_end(); p++) {
        painter.setPen(vertex_pen);
        for (auto s_p : this->steiner_points) {
            if (s_p.x() == p->x() && s_p.y() == p->y()) {
                painter.setPen(steiner_pen);
            }
        }

        painter.drawPoint(QPointF(CGAL::to_double(p->x()), CGAL::to_double(p->y())));
    }
}

// Sets the PSLG.
void GraphWidget::setPSLG(PSLG graph) {
    this->graph = graph;
}

// Sets the triangulation.
void GraphWidget::setTriangulation(CDT triangulation) {
    this->triangulation = CDT(triangulation);
}

// Sets the problem.
void GraphWidget::setSteinerPoints(std::vector<Point> const& steiner_points) {
    this->steiner_points = steiner_points;
}