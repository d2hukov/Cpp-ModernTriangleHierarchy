#include "Triangle.h"
#include <algorithm>
#include <vector>

using namespace std;

namespace Geometry {

    void ITriangle::validateTriangle(double a, double b, double c) {
        if (a <= 0 || b <= 0 || c <= 0)
            throw invalid_argument("Сторони мають бути > 0");
        // Використовуємо <= для строгої перевірки (вироджені трикутники теж відкидаємо тут)
        if (a + b <= c || a + c <= b || b + c <= a)
            throw invalid_argument("Порушена нерівність трикутника");
    }

    double ITriangle::getMedianLength(SideIndex side) const {
        double a = getSideA(), b = getSideB(), c = getSideC();
        double target, o1, o2;

        switch (side) {
        case SideIndex::A: target = a; o1 = b; o2 = c; break;
        case SideIndex::B: target = b; o1 = a; o2 = c; break;
        case SideIndex::C: target = c; o1 = a; o2 = b; break;
        }

        double val = 2 * o1 * o1 + 2 * o2 * o2 - target * target;
        return val < 0 ? 0.0 : 0.5 * sqrt(val);
    }

    double ITriangle::getMidlineLength(SideIndex side) const {
        switch (side) {
        case SideIndex::A: return getSideA() / 2.0;
        case SideIndex::B: return getSideB() / 2.0;
        case SideIndex::C: return getSideC() / 2.0;
        }
        return 0.0;
    }

    void ITriangle::printInfo(ostream& os) const {
        os << "Sides: " << getSideA() << ", " << getSideB() << ", " << getSideC()
            << " | Area: " << getArea() << "\n";
    }


    TriangleBySides::TriangleBySides(double a, double b, double c) : a_(a), b_(b), c_(c) {
        validateTriangle(a, b, c);
    }

    TriangleBySides::TriangleBySides(const MediansTag& m) {
        validateTriangle(m.ma, m.mb, m.mc);

        auto calcSide = [](double ma, double mb, double mc) {
            double val = 2 * mb * mb + 2 * mc * mc - ma * ma;
            if (val < 0) throw invalid_argument("Неможливо побудувати трикутник (медіани)");
            return (2.0 / 3.0) * sqrt(val);
            };

        a_ = calcSide(m.ma, m.mb, m.mc);
        b_ = calcSide(m.mb, m.ma, m.mc);
        c_ = calcSide(m.mc, m.ma, m.mb);

        validateTriangle(a_, b_, c_);
    }

    double TriangleBySides::getArea() const {
        double p = (a_ + b_ + c_) / 2.0;
        return sqrt(p * (p - a_) * (p - b_) * (p - c_));
    }

    double TriangleByVertices::distance(const Point& p1, const Point& p2) {
        return hypot(p1.x - p2.x, p1.y - p2.y);
    }

    TriangleByVertices::TriangleByVertices(Point p1, Point p2, Point p3)
        : p1_(p1), p2_(p2), p3_(p3) {

        double cross = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
        if (abs(cross) < EPSILON) throw invalid_argument("Точки на одній прямій");

        validateTriangle(distance(p1, p2), distance(p2, p3), distance(p3, p1));
    }

    double TriangleByVertices::getSideA() const { return distance(p1_, p2_); }
    double TriangleByVertices::getSideB() const { return distance(p2_, p3_); }
    double TriangleByVertices::getSideC() const { return distance(p3_, p1_); }

    double TriangleByVertices::getArea() const {
        return 0.5 * abs(p1_.x * (p2_.y - p3_.y) +
            p2_.x * (p3_.y - p1_.y) +
            p3_.x * (p1_.y - p2_.y));
    }


    RightTriangle::RightTriangle(double leg1, double leg2, double hyp)
        : TriangleBySides(leg1, leg2, hyp) {

        vector<double> s = { leg1, leg2, hyp };
        sort(s.begin(), s.end());

        if (abs((s[0] * s[0] + s[1] * s[1]) - (s[2] * s[2])) > EPSILON) {
            throw invalid_argument("Це не прямокутний трикутник");
        }
    }

    double RightTriangle::getInradius() const {
        // Для r нам треба гіпотенуза (c) і периметр.
        // Формула r = (cathet1 + cathet2 - hypotenuse) / 2
        double h = max({ getSideA(), getSideB(), getSideC() });
        double perimeter = getSideA() + getSideB() + getSideC();

        // сума катетів = периметр - гіпотенуза
        return (perimeter - 2 * h) / 2.0;
    }

    double RightTriangle::getCircumradius() const {
        return max({ getSideA(), getSideB(), getSideC() }) / 2.0;
    }

    void RightTriangle::printInfo(ostream& os) const {
        TriangleBySides::printInfo(os);
        os << "Type: Right Triangle | r: " << getInradius() << " | R: " << getCircumradius() << "\n";
    }

}