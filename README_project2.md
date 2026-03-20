# Σημαντικό
Σας προτρέπουμε να διαβάσετε το readme αρχείο της πρώτης εργασίας, καθώς περιέχει πληροφορίες σχετικά με την δομή του προγράμματος η οποία δεν έχει αλλάξει σε σχέση με την πρώτη εργασία.
## Local Search
Η μέθοδος **local search** έχει υλοποιηθεί στο αρχείο problem.cpp. 
```C++
// Solves the problem using local maximizatation.
 void solveLocalSearch(CDT& cdt, std::map<std::string, double> parameters);
```
Η μέθοδος παίρνει σαν όρισμα την αρχική τριγωνοποίηση και τις παραμέτρους που χρειάζεται.<br><br>
Η υλοποίηση ακολουθά πιστά τον αλγόριθμο που υπάρχει στις διαφάνειες στην eclass.<br><br>
Στην αρχή συλλέγει όλα τα αμβλυγώνια τρίγωνα και διαλέγει ένα αμβλυγώνιο τρίγωνο το οποίο δοκιμάζει να διορθώσει.
```C++
// Gets an obtuse triangle.
geometry::Triangle obtuse_triangle = obtuse_triangles.front();
obtuse_triangles.pop();
```
Στην συνέχεια εξετάζεται κάθε μέθοδος μέσω των ακόλουθων συναρτήσεων.
```C++
// Tries out an option.
if (option == 0) {
   geometry::add_circumcenter_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary());
} else if (option == 1) {
   geometry::add_mid_point_no_flip(cdt_new, obtuse_triangle);
} else if (option == 2) {
   geometry::add_centroid_point_no_flip(cdt_new, obtuse_triangle);
} else if (option == 3) {
   geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
} else if (option == 4) {
   geometry::add_polygon_center_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary());
}
```
Τέλος σε κάθε επανάληψη η μέθοδος κρατάει το σημείο steiner το οποίο μείωσε περισσότερο το πλήθος των αμβλυγώνιων τριγώνων.
```C++
// Checks if the triangulation improved.
if (new_obtuse_count < best_obtuse_count) {
    best_obtuse_count = new_obtuse_count;
    best_cdt = cdt_new;
    improvement = true;
}
```
## Simulated Annealing
Η μέθοδος **simulated annealing** έχει υλοποιηθεί στο αρχείο problem.cpp.
```C++
// Solves the problem using simulated annealing.
void solveSimulatedAnnealing(CDT& cdt, std::map<std::string, double> parameters);
```
Η μέθοδος ακολουθάει πιστά τον αλγόριθμο που υπάρχει στις διαφάνειες.<br><br>
Στην αρχή συλλέγει όλα τα αμβλυγώνια τρίγωνα και διαλέγει ένα αμβλυγώνιο τρίγωνο το οποίο δοκιμάζει να διορθώσει.
```C++
// Gets an obtuse triangle.
geometry::Triangle obtuse_triangle = obtuse_triangles.front();
obtuse_triangles.pop();
```
Στην συνέχεια διαλέγει ένα σημείο steiner για αυτό το τρίγωνο με βάσει τις πέντε μεθόδους που έχουμε υλοποιήσει με πιθανότητα 1/5.<br><br>
```C++
// Calls a method based on the generated value.
if (pick == 0) {
    geometry::add_mid_point_no_flip(cdt_new, obtuse_triangle);
} else if (pick == 1) {
    // If a circumcenter point couldn't be inserted then a centroid point will be inserted instead.
    if (!geometry::add_circumcenter_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary())) {
        geometry::add_centroid_point_no_flip(cdt_new, obtuse_triangle);
    }
} else if (pick == 2) {
    geometry::add_centroid_point_no_flip(cdt_new, obtuse_triangle);
} else if (pick == 3) {
    geometry::add_projection_point_no_flip(cdt_new, obtuse_triangle);
} else if (pick == 4) {
    // If a mean point couldn't be inserted then a centroid point will be inserted instead.
    if (!geometry::add_polygon_center_point_no_flip(cdt_new, obtuse_triangle, this->graph.getPolygonRegionBoundary())) {
        geometry::add_centroid_point_no_flip(cdt_new, obtuse_triangle);
    }
}
```
Αφότου γίνει ο υπολογισμός του ΔΕ, το σημείο steiner γίνεται αποδεχτό αν το ΔΕ είναι αρνητικό, διαφορετικά ο αλγόριθμος αποδέχεται το σημείο αυτό με πιθανότητα 1/e^(ΔΕ/Τ).
```C++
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
```
Έχουμε αποφασίσει ότι όταν αποτυγχάνει κάποια από τις μεθόδους circumcenter και polygon center, να δοκιμάζουμε να βάλουμε ένα σημείο steiner στο centroid του τριγώνου, το οποίο φαίνεται να έχει αρκετά καλά αποτελέσματα.
## Ant Colony
Η μέθοδος **ant colony** έχει υλοποιηθεί στο αρχείο problem.cpp.
```C++
// Solves the problem using ant colony optimization.
void solveAntColonyOptimization(CDT& cdt, std::map<std::string, double> parameters);
```
Η μέθοδος παίρνει σαν όρισμα την αρχική τριγωνοποίηση και τις παραμέτρους που χρειάζεται.<br><br>
Η υλοποίηση ακολουθά πιστά τον αλγόριθμο που υπάρχει στις διαφάνειες στην eclass.
```C++
// For every ant.
for (int i = 0; i < k; i++) {
    // Gets the obtuse triangles.
    std::vector<geometry::Triangle> obtuse_triangles = geometry::get_obtuse_triangles_vector(cdt, this->graph.getPolygonRegionBoundary());
    
    // Creates a distribution for picking an obtuse triangle.
    std::uniform_int_distribution<> obtuse_distribution(0, obtuse_triangles.size()-1);

    // Picks a triangle at random.
    int obtuse_pick = obtuse_distribution(gen);
```
Στην αρχή κάθε μυρμήγκι συλλέγει όλα τα αμβλυγώνια τρίγωνα και διαλέγει ένα αμβλυγώνιο τρίγωνο στην τύχη με πιθανότητα 1/(Πλήθος Αμβλυγώνιων Τριγώνων) το οποίο δοκιμάζει να το διορθώσει.
```C++
// Makes a copy of the triangulation.
CDT cdt_new(cdt);

// Improves the triangulation.
string method_used = improve_triangulation(cdt_new, obtuse_triangles[obtuse_pick], t_values, x, y);
```
Στην συνέχεια κάθε μυρμήγκι προσπαθεί να βελτιώσει την τριγωνοποίηση.


```C++
// Used by ant colony, improves the triangulation.
string Problem::improve_triangulation(CDT& cdt, geometry::Triangle t, std::map<std::string, double> t_values, int x, int y) {
    // Creates a random device and a generator.
    std::random_device rd;
    std::mt19937 gen(rd());

    // Gets the r values.
    double r = geometry::get_r_value(t);

    std::map<std::string, double> h_values = geometry::get_h_values(CDT(cdt), t, this->graph.getPolygonRegionBoundary());

    // Sum of values.
    double sum = std::pow(t_values["midpoint"], x)*std::pow(h_values["midpoint"], y)+std::pow(t_values["projection"], x)*std::pow(h_values["projection"], y)+std::pow(t_values["circumcenter"], x)*std::pow(h_values["circumcenter"], y)+std::pow(t_values["mean"], x)*std::pow(h_values["mean"], y);

    // Creates a distribution for picking a steiner option.
    std::discrete_distribution<> steiner_method_distribution({pow(t_values["midpoint"], x)*std::pow(h_values["midpoint"], y)/sum, pow(t_values["projection"], x)*std::pow(h_values["projection"], y)/sum, pow(t_values["circumcenter"], x)*std::pow(h_values["circumcenter"], y)/sum, std::pow(t_values["circumcenter"], x)*std::pow(h_values["circumcenter"], y)/sum});

    // Does an experiement to pick a method.
    int method_exp = steiner_method_distribution(gen);

    // Checks which method should be used.
    if (method_exp == 0) {
        // Adds the mid point.
        geometry::add_mid_point_no_flip(cdt, t);

        // Returns the method that was used.
        return "midpoint";
    } else if (method_exp == 1) {
        geometry::add_projection_point_no_flip(cdt, t);

        // Returns the method that was used.
        return "projection";
    } else if (method_exp == 2) {
        // Adds a centroid point if the circumcenter didn't work.
        if (!geometry::add_circumcenter_point_no_flip(cdt, t, this->graph.getPolygonRegionBoundary())) {
            geometry::add_centroid_point_no_flip(cdt, t);
        }

        // Returns the method that was used.
        return "circumcenter";
    } else if (method_exp == 3) {
        // Adds a centroid point if the centroid of the polygon didn't work.
        if (!geometry::add_polygon_center_point_no_flip(cdt, t, this->graph.getPolygonRegionBoundary())) {
            geometry::add_centroid_point_no_flip(cdt, t);
        }

        // Returns the method that was used.
        return "mean";
    }
}
```
Κάθε μυρμήγκι επιλέγει μια μέθοδο για να διορθώσει το τρίγωνο που διάλεξε με πιθανότητα η οποία ορίζεται ξεχωριστά για κάθε μέθοδο σύμφωνα με την τιμή του r.
```C++
// Evaluates the triangulation.
double de = evaluate_triangulation(cdt_new, cdt, a, b);

// Stores the triangulation and the evaluation.
evaluations.push_back(std::make_pair(de, std::make_pair(method_used, cdt_new)));
```
Μετά την προσπάθεια βελτίωσης της τριγωνοποίησης, γίνεται μια αποτίμηση της τριγωνοποίησης σύμφωνα με την συνάρτηση ενέργειας του simulated annealing.
```C++
// Sorts the evaluations.
std::stable_sort(evaluations.begin(), evaluations.end(), [](std::pair<double, std::pair<std::string, CDT>> a, std::pair<double, std::pair<std::string, CDT>> b) {return a.first < b.first;});

// Stores the old triangulation.
CDT cdt_old(cdt);

// Stores the best triangulation.
cdt = evaluations[0].second.second;
```
Όταν όλα τα μυρμήγκια έχουν τελειώσει, τότε γίνεται επιλογή της καλύτερης τριγωνοποίησης.
```C++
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
```
Τέλος γίνεται ανανέωση των φερομόνων και μια εξάτμιση τους.
## Επιλογές Steiner
Οι από πάνω αλγόριθμοι τοποθετούν σημεία steiner στα πέντε μέρη που έχουν συζητηθεί στο μάθημα.
```C++
// Tries to add a point at the center of the polygon formed by the triangle and it's neighbor.
bool add_polygon_center_point_no_flip(CDT& cdt_original, Triangle t, Polygon boundary);

// Adds the mid point of the triangle's largest edge.
void add_mid_point_no_flip(CDT& cdt, Triangle t);

// Adds the projection point of the triangle's largest edge.
void add_projection_point_no_flip(CDT& cdt, Triangle t);

// Adds a point at the circumcenter of the triangle.
bool add_circumcenter_point_no_flip(CDT& cdt, Triangle t, Polygon boundary);

// Adds a point at the centroid of the triangle.
void add_centroid_point_no_flip(CDT& cdt, Triangle t); 

// Adds a point at the circumcenter of the triangle.
bool add_circumcenter_point_no_flip(CDT& cdt, Triangle t, Polygon boundary);
```
Η εισαγωγή των σημείων steiner γίνεται χωρίς delaunay flips. Στην περίπτωση του cirumcenter πχ. εισάγουμε το ΚΠ2 του πολυγώνου που σχηματίζεται από το τρίγωνο και τον γείτονα του με constraints, εισάγουμε constraints με το circumcenter του τριγώνου και τις κορυφές του πολυγώνου όπου στην συνέχεια τις αφαιρούμε χωρίς flips έτσι ώστε να παράξουμε την τοπική τριγωνοποίηση που θέλουμε.
## Μέλη Ομάδας
Η ομάδα μας αποτελείται από τα μέλη<br><br>
Ντυμένου Αναστασία, sdi2100123<br>
Παύλου Δημήτριος, sdi2100151<br><br>
Και τα δύο μέλη έχουμε δουλέψει αρκετά επάνω στην εργασία και η υλοποίηση έχει γίνει από κοινού. Τα commits και τα push τα κάναμε από έναν υπολογιστή γιατί είχαμε θέμα με τα merge conflict στην προηγούμενη εργασία.
## Compile, Εκτέλεση
Βρισκόμενος στον κεντρικό φάκελο, μπορείτε να κάνετε compile το πρόγραμμα τρέχοντας το script compile.sh.
```
./compile.sh
```
Στην συνέχεια μπορείτε να εκτελέσετε το εκτελέσιμο πρόγραμμα με την ακόλουθη εντολή
```
./build/cdt -i path/to/test.json -o path/to/results.json --DRAW
./build/cdt -i path/to/test.json -o path/to/results.json
```
Όπου μετά το -i βρίσκεται το path του test και μετά το -o βρίσκεται to path και το όνομα του αρχείου που θα περιέχει τα αποτελέσματα. Επίσης η παράμετρος --DRAW είναι σε περίπτωση που θέλετε να σχεδιάσετε την τριγωνοποίηση. <br><br>
Ακολουθεί μια ενδεικτική εκτέλεση του προγράμματος.
```
./build/cdt -i tests/example/example.json -o output/example_result.json --DRAW
```
## Αναφορά Παραμέτρων
### Local Search
Η μέθοδος local search έχει μια μόνο παράμετρο, τον αριθμό επαναλήψεων L. Είναι προφανές ότι όσες περισσότερες επαναλήψεις επιτρέψουμε τόσο καλύτερη θα είναι η τριγωνοποίηση σε σχέση πάντα με το πλήθος των αμβλυγώνιων τριγώνων.
### Simulated Annealing
Όπως και με το local search, όσο μεγαλύτερη είναι η παράμετρος L, τόσο καλύτερη είναι η τριγωνοποίηση η οποία προκύπτει. Παρατηρήσαμε βέβαια ότι από ένα σημείο και μετά, ο αριθμός L μπορεί να επηρεάσει αρνητικά την τριγωνοποίηση καθώς αν ο αλγόριθμος βρεθεί σε ένα global minimum μπορεί να προσθέσει επιπλέον σημεία steiner τα οποία ενδέχεται να χειροτερέψουν την τριγωνοποίηση. Σε κάθε περίπτωση, για L=1000 φάνηκε να παίρνουμε μια λύση με λίγα αμβλυγώνια τρίγωνα και λίγα steiner points για τα περισσότερα μικρά προβλήματα.<br><br>
Μετά από αρκετά benchmarks στα απλά προβλήματα, παρατηρήσαμε ότι ο συνδυασμός a=4, b=0.25 μας έδινε αρκετά ικανοποιητικά αποτελέσματα στα περισσότερα τεστ. Μερικά από αυτά τα benchmarks υπάρχουν στον φάκελο scripts/benchmarks με μορφή csv.
### Ant Colony
Σε αυτή την μέθοδο το μέγεθος των παραμέτρων L,k επηρεάζει μόνο θετικά την τριγωνοποίηση εφόσον δεν βρεθεί σε κάποιο global minimum.<br><br>
Για τις παραμέτρους a,b κρατήσαμε τον βέλτιστο συνδιασμό που είχαμε παρατηρήσει στο Simulated Annealing, το a=4, b=0.5.<br><br>
Την παράμετρο x, την κρατήσαμε σταθερή και ίση με 1 όπως υπάρχει και στις διαφάνειες. Τρέξαμε test για να βρούμε τις βέλτιστες τιμές για τα y,l και παρατηρήσαμε ότι η επιλογή τους δεν επηρέασε την τριγωνοποίηση. Τουλάχιστον όχι αρκετά για να θεωρηθεί η επιλογή τους κάτι περισσότερο από στατιστικό σφάλμα.
## Github
Εδώ πέρα βρίσκεται ο φάκελος μας στο github https://github.com/Anastasiadi3/Project-in-algorithms-2/tree/main
