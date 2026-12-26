#pragma once

#include "point.hpp"

class Vector {
public:
  double x = 0.0;
  double y = 0.0;

  Vector() = default;
  Vector(double x, double y);

  double Length() const;
  Vector Normalized() const;
  Vector Perpendicular() const;
  Vector Rotated(double angle) const;

  double Dot(const Vector& other) const;
  double Cross(const Vector& other) const;

  Vector operator+(const Vector& other) const;
  Vector operator-(const Vector& other) const;
  Vector operator*(double multiplier) const;
  Vector operator-() const;
};

Vector operator*(double multiplier, const Vector& vector);
Point operator+(const Point& point, const Vector& shift);
Point operator-(const Point& point, const Vector& shift);
Vector operator-(const Point& first, const Point& second);
