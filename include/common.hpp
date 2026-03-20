// Include once.
#pragma once

// Dependencies.
#include <string>
#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <queue>
#include <utility>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/json_parser.hpp>
#include <boost/json.hpp>
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Exact_predicates_exact_constructions_kernel.h>
#include <CGAL/Constrained_Delaunay_triangulation_2.h>
#include <CGAL/Constrained_triangulation_plus_2.h>
#include <CGAL/Constrained_triangulation_2.h>
#include <CGAL/Delaunay_triangulation_2.h>
#include <CGAL/point_generators_2.h>
#include <CGAL/algorithm.h>
#include <CGAL/Segment_2.h>
#include <CGAL/centroid.h>
#include <QApplication>
#include <QPainter>
#include <QWidget>
#include <QRect>
#include <CGAL/Triangulation_conformer_2.h>
#include <CGAL/Polygon_2.h>
#include <CGAL/Quotient.h>
#include <CGAL/Gmpq.h>
#include <CGAL/Lazy_exact_nt.h>
#include <fstream>
#include <random>
#include <map>
#include <set>
#include "custom_delaunay.hpp"
#include <chrono>

// Important type definitions.
typedef CGAL::Exact_predicates_exact_constructions_kernel K;
typedef CGAL::Exact_predicates_tag Itag;
typedef K::Point_2 Point;
typedef CGAL::Polygon_2<K> Polygon;
typedef CGAL::Segment_2<K> Segment;
typedef CGAL::Constrained_triangulation_plus_2<Custom_Constrained_Delaunay_triangulation_2<K, CGAL::Default, CGAL::Exact_intersections_tag>> CDT;
//typedef Custom_Constrained_Delaunay_triangulation_2<K,CGAL::Default, Itag> CDT;
typedef CDT::Face_handle FaceHandle;
typedef CDT::Vertex_handle VertexHandle;
typedef CDT::Edge EdgeHandle;
typedef K::Vector_2 Vector;
typedef K::Line_2 Line;
typedef CDT::Locate_type LocateType;
typedef K::Circle_2 Circle;
typedef CGAL::Quotient<CGAL::Gmpq> Rational;
typedef std::chrono::time_point<std::chrono::steady_clock> TimePoint;

// Shortcuts.
using std::string;
using std::vector;
using std::queue;


