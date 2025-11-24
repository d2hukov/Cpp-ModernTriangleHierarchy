/**
 * ЗАВДАННЯ:
 * 1. Абстрактний клас трикутників, реалізації за вершинами та сторонами.
 * 2. Конструктор за медіанами, обчислення медіани.
 * 3. Середня лінія.
 * 4. Прямокутний трикутник: вписане/описане коло.
 */

#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <array>
#include <numeric>
#include <optional>

namespace Geometry {

    constexpr double EPSILON = 1e-5;

    struct Point { double x, y; };

    enum class SideIndex { A, B, C };

    // Тег для розрізнення конструктора за сторонами від конструктора за медіанами
    struct MediansTag {
        double ma, mb, mc;
    };

    class ITriangle {
    public:
        virtual ~ITriangle() = default;

        [[nodiscard]] virtual double getSideA() const = 0;
        [[nodiscard]] virtual double getSideB() const = 0;
        [[nodiscard]] virtual double getSideC() const = 0;
        [[nodiscard]] virtual double getArea() const = 0; // Формула Герона або шнурівки

        // m_a = 0.5 * sqrt(2b^2 + 2c^2 - a^2)
        [[nodiscard]] double getMedianLength(SideIndex side) const;

        // Середня лінія = половина паралельної сторони
        [[nodiscard]] double getMidlineLength(SideIndex side) const;

        virtual void printInfo(std::ostream& os) const;

    protected:
        // Перевірка a + b > c для всіх комбінацій
        static void validateTriangle(double a, double b, double c);
    };

    class TriangleBySides : public ITriangle {
    protected:
        double a_, b_, c_;

    public:
        TriangleBySides(double a, double b, double c);

        // Відновлення сторін за медіанами: a = 2/3 * sqrt(2mb^2 + 2mc^2 - ma^2)
        explicit TriangleBySides(const MediansTag& medians);

        [[nodiscard]] double getSideA() const override { return a_; }
        [[nodiscard]] double getSideB() const override { return b_; }
        [[nodiscard]] double getSideC() const override { return c_; }
        [[nodiscard]] double getArea() const override;
    };

    class TriangleByVertices : public ITriangle {
    private:
        Point p1_, p2_, p3_;
        [[nodiscard]] static double distance(const Point& p1, const Point& p2);

    public:
        // Перевіряє, чи точки не лежать на одній прямій (колінеарність)
        TriangleByVertices(Point p1, Point p2, Point p3);

        [[nodiscard]] double getSideA() const override;
        [[nodiscard]] double getSideB() const override;
        [[nodiscard]] double getSideC() const override;
        [[nodiscard]] double getArea() const override;
    };

    class RightTriangle : public TriangleBySides {
    public:
        // Перевіряє теорему Піфагора перед створенням
        RightTriangle(double leg1, double leg2, double hypotenuse);

        // r = (a + b - c) / 2
        [[nodiscard]] double getInradius() const;

        // R = c / 2
        [[nodiscard]] double getCircumradius() const;

        void printInfo(std::ostream& os) const override;
    };

}

#endif // TRIANGLE_H