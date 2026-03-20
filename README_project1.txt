# Περίληψη
Στην εργασία αυτή καλούμαστε να τριγωνοποιήσουμε έναν Planar Straight Line Graph με όσο λιγότερα αμβλυγώνια τρίγωνα γίνεται. Ξεκινόντας από μια περιορισμένη τριγωνοποίηση Delaunay πρέπει στην συνέχεια να εφαρμόσουμε διάφορες στρατγηγικές σε μια προσπάθεια να μειώσουμε τον αριθμό των αμβλυγώνιων τριγώνων. 

# Δομή
Το πρόγραμμα το έχουμε μοντελοποίηση με βάση 4 βασικές δομές. Αυτή του προβλήματος `problem.hpp`, την `pslg.hpp` που είναι η υλοποίηση του γράφου PSLG, την `graphwidget.hpp` που είναι υπεύθυνη για την οπτικοποίηση της τριγωνοποίησης και την `geometry.hpp` που είναι ένα namespace το οποίο περιέχει όλες τις γεωμετρικές συναρτήσεις που έχουμε κατασευάσει. <br>

## Problem
Η κλάση problem περιέχει μεθόδους για την μοντελοποίηση του προβλήματος καθώς και για την επίλυση του και την εξαγωγή της λύσης σε ένα '.json' αρχείο. Οι λύσεις αποθηκεύονται στον φάκελο build.
```c++
// A class representing the problem.
class Problem {
    public:
        // The graph to be triangulated.
        PSLG graph;
        
        // Constructs the problem.
        Problem(string json_path);

        // Triangulates the graph and returns the new pslg.
        void solveDelaunay(CDT& cdt);

        // Returns the steiner points.
        vector<Point> getSteinerPoints(CDT cdt);

        // Exports the solution.
        void exportSolution(CDT cdt);
        
        // Destroys the problem.
        ~Problem();
};
```

## GraphWidget
Η κλάση graph widget περιέχει μεθόδους για την οπτικοποίηση του προβλήματος. Η κλάση αυτή κληρονομεί από την κλάση `QWidget` της Qt. Οπότε για να τρέξετε το πρόγραμμα είναι απαραίτητο να έχετε εγκαταστήσει τις σχετικές βιβλιοθήκες της Qt.
```c++
// A class used for graphing the graph.
class GraphWidget: public QWidget {
    private:
        // The graph to be drawn.
        PSLG graph;

        // The triangulation to be drawn.
        CDT triangulation;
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
};
```

## PSLG
Η κλάση pslg υπάρχει για την αναπαράσταση του γράφου, περιέχει μεθόδους για την διαχείριση των δεδομένων του γράφου. Επίσης μέσα σε αυτή μπορεί να γίνει μια αρχική τριγωνοποίηση Delaunay του γράφου.
```c++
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

        // A polygon representing the region of boundary.
        Polygon boundary;
    public:
        // Default constructor of pslg.
        PSLG();

        // Constructor of pslg.
        PSLG(string uid, int num_p, vector<int> x, vector<int> y, vector<int> reg_b, int num_con, vector<vector<int>> additional_con);

        /*
            ... More methods here ...
        */

        // Does a constrained delaunay triangulation of the graph.
        CDT delaunayTriangulation();

        // Default destructor.
        ~PSLG();
};
```

# Στρατηγικές
Για την τριγωνοποίηση του γράφου έχουμε σχεδιάσει αρκετές συναρτήσεις / στρατηγικές για την τοπθέτηση των steiner points. Αυτές υπάρχουν στο αρχείο 'geometry.cpp'. Ο αλγόριθμος που σχεδιάσαμε ακολουθεί μια άπληστη στρατηγική, όπου σε κάθε φάση του αλγορίθμου επιλέγει και κρατάει μόνο steiner points τα οποία μειώνουν τον συνολικό αριθμό των αμβλυγώνιων τριγώνων.

## Midpoint
Η ακόλουθη συνάρτηση τοποθετεί ένα steiner σημείο στην διάμεσο της μεγαλύτερης πλευράς του τριγώνου εφόσον μειώνει τον συνολικό αριθμό των αμβλυγώνιων τριγώνων.
```C++
// Tries to add a midpoint to resolve obtuse triangles..
bool try_mid_point(CDT& cdt, FaceHandle f, Polygon boundary) {
    // Checks if the triangle is unbounded.
    if (!is_bounded(cdt, f, boundary)) return false;

    int edge_id = geometry::largest_edge(f);
    Point mid = CGAL::midpoint(f->vertex(f->cw(edge_id))->point(), f->vertex(f->ccw(edge_id))->point());

    CDT cdt_copy(cdt);
    cdt_copy.insert(mid);

    // Checks if the midpoint resolved any obtuse triangles.
    if (geometry::obtuse_triangle_count(cdt_copy, boundary) < geometry::obtuse_triangle_count(cdt, boundary)) {
        cdt.insert(mid);
        return true;
    }

    // Returns false since the triangulation didn't improve.
    return false;
}
```

## Projection
Η ακόλουθη συνάρτηση τοποθετεί ένα steiner σημείο στην προβολή κάποιας κορυφής του τριγώνου εφόσον μειώνει τον συνολικό αριθμό των αμβλυγώνιων τριγώνων. Ο λόγος που δεν εξετάζουμε απλά την μεγαλύτερη πλευρά του τριγώνου είναι διότι στην πράξη είδαμε ότι μπορούν να προκύψουν βελτιώσεις εισάγωντας τις προβολές και από άλλες πλευρές.
```C++
// Tries to add a projection point to resolve obtuse triangles..
bool try_projection_point(CDT& cdt, FaceHandle f, Polygon boundary) {                
    // Checks if the triangle is unbounded.
    if (!is_bounded(cdt, f, boundary)) return false;

    // Tries to add a projection to any edge.
    for (int i = 0; i < 3; i++) {
        int edge_id = i;
        Point a = f->vertex(f->cw(edge_id))->point();
        Point b = f->vertex(f->ccw(edge_id))->point();
        Point p = f->vertex(edge_id)->point();

        Line l(a, b);
        Point c = l.projection(p);
        CDT cdt_copy(cdt);
        cdt_copy.insert(c);

        // Checks if the projection resolved any obtuse triangles.
        if (geometry::obtuse_triangle_count(cdt_copy, boundary) < geometry::obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(c);
            return true;
        }
    }

    // Returns false since the triangulation didn't improve.
    return false;
}
```

## Centroid
Η ακόλουθη συνάρτηση τοποθετεί ένα steiner σημείο στο κέντρο του τριγώνου εφόσον έτσι μειώνεται ο συνολικός αριθμός των αμβλυγώνιων τριγώνων.
```C++
// Tries to add a point at the centroid.
bool try_centroid_point(CDT& cdt, FaceHandle f, Polygon boundary) {
    // Checks if the triangle is unbounded.
    if (!is_bounded(cdt, f, boundary)) return false;
    Point c(CGAL::centroid(f->vertex(0)->point(), f->vertex(1)->point(), f->vertex(2)->point()));

    CDT cdt_copy(cdt);
    cdt_copy.insert(c);

    // Checks if the point resolved any obtuse triangles.
    if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
        cdt.insert(c);
        return true;
    }

    // Returns false since the triangulation didn't improve.
    return false;
}
```

## Circumcenter
Η ακόλουθη συνάρτηση τοποθετεί ένα steiner σημείο στο κέντρο του εγεγραμμένου κύκλου του τριγώνου εφόσον αυτό μειώνει το συνολικό πλήθος των αμβλυγώνιων τριγώνων.
```C++
// Tries to add a point at the circumcenter.
bool try_circumcenter_point(CDT& cdt, FaceHandle f, Polygon boundary) {
    // Checks if the triangle is unbounded.
    if (!is_bounded(cdt, f, boundary)) return false;
    Point c(cdt.circumcenter(f));
    
    CDT cdt_copy(cdt);
    cdt_copy.insert(c);

    // Checks if the point resolved any obtuse triangles.
    if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
        cdt.insert(c);
        return true;
    }

    // Returns false since the triangulation didn't improve.
    return false;
}
```

## Edgeflip
Η ακόλουθη συνάρτηση κάνει edge flip εφόσον αυτό μειώνει τον συνολικό αριθμο των αμβλυγώνιων τριγώνων.
```C++
// Performs and edge flip.
bool flip(CDT& cdt, EdgeHandle edge, Polygon boundary) {
    // Old triangulation.
    CDT cdt_copy(cdt);

    // Gets the first face.
    FaceHandle f1 = edge.first;

    // The id of the edge.
    int edge_id = edge.second;

    // Gets the other face which shares the edge.
    FaceHandle f2 = f1->neighbor(edge_id);

    // Checks if the face is infinite.
    if (cdt.is_infinite(f2)) return false;
    if (cdt.is_constrained(edge)) return false;

    // Gets the vertices which are present on the edge.
    Point v1 = f1->vertex(cdt.cw(edge_id))->point();
    Point v2 = f1->vertex(cdt.ccw(edge_id))->point();

    // Gets the vertices which are opposite and are not part of the edge.
    Point ov1 = f1->vertex(edge_id)->point();
    Point ov2 = f2->vertex(f2->index(f1))->point(); // This needs some explanation, gets the index of the edge which is the index of f2's vertex that is opposite to the edge.

    // Performs the edge flip on a copy of the triangulation.
    cdt_copy.insert_constraint(ov1, ov2);

    // Checks if the edge flip decreased the number of obtuse triangles.
    if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
        // Adds the constraint.
        cdt.insert_constraint(ov1, ov2);
        return true;
    }

    // Returns false since an edge flip didn't happen.
    return false;
}
```

## Orthocenter
Η ακόλουθη συνάρτηση τοποθετεί ένα steiner σημείο στο ορθόκεντρο του τριγώνου εφόσον αυτό μειώνει το συνολικό πλήθος των αμβλυγώνιων τριγώνων.
```C++
// Trys to add a point at the orthocenter.
    bool try_orthocenter_point(CDT& cdt, FaceHandle f, Polygon boundary){
        // Checks if the triangle is unbounded.
        if (!is_bounded(cdt, f, boundary)) return false;

        Point a = f->vertex(0)->point();
        Point b = f->vertex(1)->point();
        Point c = f->vertex(2)->point();
    
        Line ab(a, b);
        Line bc(b, c);

        Line h1 = ab.perpendicular(c);
        Line h2 = bc.perpendicular(a);

        CGAL::Object res = CGAL::intersection(h1, h2);
        const Point* orthocenter = CGAL::object_cast<Point>(&res);

        // Checks if the intersection was found.
        if(orthocenter == nullptr){
            return false;
        }

        // Tries to insert the point in a copy of the traingulation.
        CDT cdt_copy(cdt);
        cdt_copy.insert(*orthocenter);

        // Checks if the point resolved any obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            cdt.insert(*orthocenter);
            return true;
        }

        // Returns false since the triangulation didn't improve.
        return false;
    }
```

## Polygon center
Η Ακόλουθη συνάρτηση δοκιμάζει να βάλει ένα σημείο steiner στο κέντρο του πολυγώνου που σχηματίζεται από δύο γειτονικά τρίγωνα. Στο φροντιστήριο είχαμε πει να το βάζαμε στο κέντρο του πολυγώνου που σχηματίζεται από δύο αμβλυγώνια τρίγωνα αλλά παρατηρήσαμε ότι υπήρχαν και άλλες περιπτώσεις στις οποίες λόγο του Delaunay το πλήθος των αμβλυγώνιων τριγώνων έπεφτε ακόμη και αν τα τρίγωνα δεν ήταν αμβλυγώνια (λόγο των edge flips).
```C++
// Tries to add a point at the center of the polygon to resolve obtuse triangles.
bool try_polygon_center(CDT& cdt, FaceHandle f, Polygon boundary) {
    // Checks if the triangle is unbounded.
    if (!is_bounded(cdt, f, boundary)) return false;
    // Checks every neighboring polygon.
    for (int i = 0; i < 3; i++) {
        FaceHandle neighbor = f->neighbor(i);
        if (!is_bounded(cdt, neighbor, boundary)) continue;
        Polygon poly;
        poly.push_back(f->vertex(i)->point());
        poly.push_back(f->vertex(f->cw(i))->point());
        for(int j = 0; j < 3; j++){
            if(neighbor->vertex(j)->point() != f->vertex(f->ccw(i))->point() 
                && neighbor->vertex(j)->point() != f->vertex(f->cw(i))->point()){
                poly.push_back(neighbor->vertex(j)->point());
                break;
            }
        }
        poly.push_back(f->vertex(f->ccw(i))->point());

        // Center of the polygon.
        Point center = CGAL::centroid(poly[0], poly[1], poly[2], poly[3]);

        // Tries to insert the point in a copy of the traingulation.
        CDT cdt_copy(cdt);
        cdt_copy.insert(center);

        // Checks if the point resolved any obtuse triangles.
        if (obtuse_triangle_count(cdt_copy, boundary) < obtuse_triangle_count(cdt, boundary)) {
            std::cout << obtuse_triangle_count(cdt_copy, boundary) << std::endl;
            cdt.insert(center);
            return true;
        }
    }

    // Returns false since the triangulation didn't improve.
    return false;           
}
```

## Greedy Approach
Όπως έχουμε γράψει και πιο πάνω στην εργασία αυτή είδαμε ότι το greedy approach δίνει αρκετά καλά αποτελέσματα ειδικά σε συνδιασμό με την ιδιότητα Delaunay. Οπότε αποφασίσαμε να εφαρμόζουμε την ιδιότητα Delaunay σε κάθε εισαγωγή καθώς η μεγιστοποίηση της ελάχιστης γωνίας βοηθάει αρκετά με την ελαχιστοποίηση των αμβλυγώνιων τριγώνων.<br><br>
Γενικά σε όλες αυτές τις στρατηγικές έχουμε αποφασίσει να εξετάζουμε όλες τις περιπτώσεις, πχ. καλούμε τις συναρτήσεις σε όλα τα τρίγωνα και όχι μόνο στα αμβλυγώνια. Αυτό το κάνουμε διότι η ιδιότητα Delaunay μπορεί να προκαλέσει βελτιώσεις ακόμη και αν κάνουμε εισαγωγές στα μη αμβλυγώνια τρίγωνα, οπότε δεν έχουμε πάρει περιορισμούς σε αυτές τις στρατηγικές, αλλά εξατάζουμε το υπερσύνολο των περιπτώσεων καθώς πράγματι αυτή η στρατηγική παράγει πολύ θετικά απολέσματα. Ειδικά σε γράφους με 200+ σημεία όπου την δοκιμάσαμε.
> [!NOTE]
> Έχετε προτείνει να κάνουμε χρήση της δικής σας κλάσης τριγωνοποίησης, αλλά είχαμε αρκετά θέματα με την χρήση της οπότε τελικά μείναμε στο constrained Delaunay το οποίο έτσι και αλλιώς δουλεύει πάρα πολύ καλά και ο μη ντετερμινισμός που υπάρχει σε μικρό βαθμό είναι επιθυμητός.

# Εκτέλεση
Για την εκτέλεση του προγράμματος έχουμε φτιάξει δύο bash scripts `run.sh`, `run_all.sh`. <br><br>
Το `run_all.sh` τρέχει το πρόγραμμα για όλα τα test που μας έχετε κάνει διαθέσιμα και το `run.sh` παίρνει σαν όρισμα το `path/test.json` για το οποίο θέλετε να τρέξετε το πρόγραμμα.<br><br>
Τα bash scripts αυτά φτιάχνουν τον φάκελο `build`, κάνουν compile μέσα σε αυτό το πρόγραμμα και στην συνέχεια τρέχουν το πρόγραμμα για τα test που έχετε ορίσει.
> [!IMPORTANT]
> Το πρόγραμμα προτείνουμε να το τρέξετε με τα scripts που έχουμε φτιάξει, διαφορετικά πρέπει να φτιάξετε manually έναν φάκελο `build`, να κάνετε cmake, να κάνετε make στον φάκελο `build` και μετά να τρέχετε από εκεί το πρόγραμμα με το path του test που θέλετε να το τρέξετε.
<br><br>

> [!IMPORTANT]
> Τα scripts τα τρέχετε από τον φάκελο Project-in-algorithms καθώς έχουμε δώσει συγκεκριμένα paths στα scripts.<br><br>

Παραδείγματα εκτέλεσης.
```
./run_all.sh
./run.sh ../tests/example.json
mkdir build; cd build; cmake ..; make; ./cdt ../tests/example.json
```

# Ομαδική δουλειά
Και τα δύο μέλη της ομάδας έχουμε δουλέψει εξίσου επάνω στην εργασία.<br><br>
Η Ντυμένου Αναστασία (sdi2100123) δούλεψε περισσότερο επάνω στο αλγοριθμικό κομμάτι που περιλαμβάνει φυσικά τις στρατηγικές και επίσης δούλεψε επάνω στην υλοποίηση του pslg.<br><br>
Ο Παύλου Δημήτριος (sdi2100151) δούλεψε περισσότερο επάνω στην υλοποίηση του προβλήματος, στην οπτικοποίηση καθώς και στο import / export κομμάτι των instances.
<br><br>
Για την αποφυγή των merge conflicts, των κώδικα τον κάναμε commit και push κυρίως από ένα υπλογιστή.
# Dependencies
Το πρόγραμμα είναι δομημέμενο επάνω στην Qt η οποία όπως έχετε πει επιτρέπεται. Βέβαια επειδή δεν καλούμε εσωτερικά την `CGAL::DRAW` καθώς δεν μας δούλευε, χρειάστηκε να υλοποιήσουμε μόνοι μας την οπτικοποίηση με την Qt και άρα είναι απαραίτητο να έχετε τις απαραίτητες βιβλιοθήκες στον υπολογιστή σας καθώς το πρόγραμμα δεν θα δουλέψει χωρίς την οπτικοποίηση σε αντίθεση με την `CGAL::DRAW` που είναι optional.<br><br>
> [!IMPORTANT]
> Αυτό είναι περισσότερο για εμάς, αλλά ρίξτε και εσείς μια ματιά αν σας λείπει κάποια βιβλιοθήκη.
```
sudo apt install libboost-all-dev
sudo apt install libcgal-dev
sudo apt-get install qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools
sudo apt install cmake
wget https://boostorg.jfrog.io/artifactory/main/release/1.82.0/source/boost_1_82_0.tar.gz
tar -xvzf boost_1_82_0.tar.gz
cd boost_1_82_0
./bootstrap.sh
sudo ./b2 install --prefix=/usr
```
