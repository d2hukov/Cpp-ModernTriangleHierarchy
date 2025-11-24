#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>
#include "Triangle.h"

using namespace std;

using namespace Geometry;

void process(const ITriangle& t, const string& desc) {
    cout << ">>> " << desc << "\n";
    t.printInfo(cout);
    cout << "Median to A: " << t.getMedianLength(SideIndex::A) << "\n";
    cout << "Midline parallel to B: " << t.getMidlineLength(SideIndex::B) << "\n\n";
}

int main() {
    try {
        // 1. Сторони
        auto t1 = make_unique<TriangleBySides>(3.0, 4.0, 5.0);
        process(*t1, "Sides (3, 4, 5)");

        // 2. Вершини
        auto t2 = make_unique<TriangleByVertices>(Point{ 0, 0 }, Point{ 3, 0 }, Point{ 0, 4 });
        process(*t2, "Vertices ((0,0), (3,0), (0,4))");

        // 3. Медіани (рівносторонній, сторона ~10, медіана ~8.66)
        double m = 5.0 * sqrt(3.0);
        auto t3 = make_unique<TriangleBySides>(MediansTag{ m, m, m });
        process(*t3, "From Medians");

        // 4. Прямокутний
        auto t4 = make_unique<RightTriangle>(6.0, 8.0, 10.0);
        process(*t4, "Right Triangle (6, 8, 10)");

        // 5. Перевірка помилки (uncomment to test)
        // RightTriangle bad(5, 5, 5); 

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}