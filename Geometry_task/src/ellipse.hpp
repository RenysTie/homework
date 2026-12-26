#pragma once

#include "shape.hpp"
#include "vector.hpp"
#include <utility>

class Ellipse : public Shape {
public:
  Ellipse(const Point& firstFocus, const Point& secondFocus, double distanceSum);

  std::pair<Point, Point> Focuses() const;
  std::pair<Line, Line> Directrices() const;
  double Eccentricity() const;
  Point Center() const;

  double Perimeter() const override;
  double Area() const override;

  bool operator==(const Shape& another) const override;
  bool IsCongruentTo(const Shape& another) const override;
  bool IsSimilarTo(const Shape& another) const override;
  bool ContainsPoint(const Point& point) const override;

  void Rotate(const Point& center, double angle) override;
  void Reflect(const Point& center) override;
  void Reflect(const Line& axis) override;
  void Scale(const Point& center, double coefficient) override;

protected:
  Point firstFocus;
  Point secondFocus;
  double distanceSum = 0.0;

  double SemiMajor() const;
  double SemiMinor() const;
  double FocalDistance() const;
  Vector MajorAxis() const;
};
