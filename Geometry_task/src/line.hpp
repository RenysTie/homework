#pragma once
#include "point.hpp"

class Line{
    public:
    Line(const Point& p1, const Point& p2);
    Line(double k, double b);
    Line(const Point& point, double k);

    double GetA() const;
    double GetB() const;
    double GetC() const;

    private:
    double A = 0.0;
    double B = 0.0;
    double C = 0.0;
};

bool operator==(const Line& lhs, const Line& rhs);
bool operator!=(const Line& lhs, const Line& rhs);

double Distance(const Point& point, const Line& line);
double Distance(const Line& line, const Point& point);
