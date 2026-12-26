#include "vector.hpp"
#include <cmath>

namespace{
  const double pi = std::acos(-1.0);
}

Vector::Vector(double x, double y) : x(x), y(y){}

double Vector::Length() const{
  return std::sqrt(x * x + y * y);
}

Vector Vector::Normalized() const{
  double length = Length();
  if(length == 0.0){
    return Vector(0.0, 0.0);
  }
  return Vector(x / length, y / length);
}

Vector Vector::Perpendicular() const{
  return Vector(-y, x);
}

Vector Vector::Rotated(double angle) const{
  double radians = angle * pi / 180.0;
  double cosine = std::cos(radians);
  double sine = std::sin(radians);
  return Vector(x * cosine - y * sine, x * sine + y * cosine);
}

double Vector::Dot(const Vector& other) const{
  return x * other.x + y * other.y;
}

double Vector::Cross(const Vector& other) const{
  return x * other.y - y * other.x;
}

Vector Vector::operator+(const Vector& other) const{
  return Vector(x + other.x, y + other.y);
}

Vector Vector::operator-(const Vector& other) const{
  return Vector(x - other.x, y - other.y);
}

Vector Vector::operator*(double multiplier) const{
  return Vector(x * multiplier, y * multiplier);
}

Vector Vector::operator-() const{
  return Vector(-x, -y);
}

Vector operator*(double multiplier, const Vector& vector){
  return Vector(multiplier * vector.x, multiplier * vector.y);
}

Point operator+(const Point& point, const Vector& shift){
  return Point(point.x + shift.x, point.y + shift.y);
}

Point operator-(const Point& point, const Vector& shift){
  return Point(point.x - shift.x, point.y - shift.y);
}

Vector operator-(const Point& first, const Point& second){
  return Vector(first.x - second.x, first.y - second.y);
}
