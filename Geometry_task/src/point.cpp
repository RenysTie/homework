#include "point.hpp"
#include <cmath>


const double Math_Error = 1e-9;
Point::Point(double x, double y) : x(x), y(y){}

bool operator==(const Point& lhs, const Point& rhs){
  return std::abs(lhs.x - rhs.x) < Math_Error && std::abs(lhs.y - rhs.y) < Math_Error;
}

bool operator!=(const Point& lhs, const Point& rhs){
  return !(lhs == rhs);
}

double Distance(const Point& lhs, const Point& rhs){
   return std::sqrt((lhs.x - rhs.x) * (lhs.x - rhs.x) + (lhs.y - rhs.y) * (lhs.y - rhs.y));
}
