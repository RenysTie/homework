#include "line.hpp"
#include <cmath>

const double Math_Error = 1e-9;

Line::Line(const Point& p1, const Point& p2){
  A = p1.y - p2.y;
  B = p2.x - p1.x;
  C = p1.x * p2.y - p2.x * p1.y;
}

Line::Line(double k, double b){
  A = -k;
  B = 1.0;
  C = -b;
}

Line::Line(const Point& point, double k){
  A = -k;
  B = 1.0;
  C = k * point.x - point.y;
}

double Line::GetA() const{
  return A;
}

double Line::GetB() const{
  return B;
}

double Line::GetC() const{
  return C;
}

bool operator==(const Line& lhs, const Line& rhs){
  return std::abs(lhs.GetA() * rhs.GetB() - lhs.GetB() * rhs.GetA()) < Math_Error && std::abs(lhs.GetA() * rhs.GetC() - lhs.GetC() * rhs.GetA()) < Math_Error && std::abs(lhs.GetB() * rhs.GetC() - lhs.GetC() * rhs.GetB()) < Math_Error;
}

bool operator!=(const Line& lhs, const Line& rhs){
  return !(lhs == rhs);
}

double Distance(const Point& point, const Line& line){
  return std::abs(line.GetA() * point.x + line.GetB() * point.y + line.GetC()) / std::sqrt(line.GetA() * line.GetA() + line.GetB() * line.GetB());
}

double Distance(const Line& line, const Point& point){
  return Distance(point, line);
}
