#include "ellipse.hpp"
#include <cassert>
#include <cmath>

namespace{
  const double Math_Error = 1e-9;
  const double pi = std::acos(-1.0);

  bool DoublesClose(double first, double second){
    double difference = std::abs(first - second);
    double scale = std::abs(first) > std::abs(second) ? std::abs(first) : std::abs(second);
    return difference <= Math_Error * (1.0 + scale);
  }

  Point RotatePoint(const Point& point, const Point& center, double angle){
    double radians = angle * pi / 180.0;
    double cosine = std::cos(radians);
    double sine = std::sin(radians);
    double dx = point.x - center.x;
    double dy = point.y - center.y;
    return Point(center.x + dx * cosine - dy * sine, center.y + dx * sine + dy * cosine);
  }

  Point ReflectPoint(const Point& point, const Point& center){
    return Point(2.0 * center.x - point.x, 2.0 * center.y - point.y);
  }

  Point ReflectPoint(const Point& point, const Line& axis){
    double a = axis.GetA();
    double b = axis.GetB();
    double c = axis.GetC();
    double factor = (a * point.x + b * point.y + c) / (a * a + b * b);
    return Point(point.x - 2.0 * a * factor, point.y - 2.0 * b * factor);
  }

  Point ScalePoint(const Point& point, const Point& center, double coefficient){
    return Point(center.x + coefficient * (point.x - center.x),
        center.y + coefficient * (point.y - center.y));
  }
}

Ellipse::Ellipse(const Point& firstFocus, const Point& secondFocus, double distanceSum)
    : firstFocus(firstFocus), secondFocus(secondFocus), distanceSum(distanceSum){}

double Ellipse::SemiMajor() const{
  return distanceSum / 2.0;
}

double Ellipse::FocalDistance() const{
  return Distance(firstFocus, secondFocus) / 2.0;
}

double Ellipse::SemiMinor() const{
  double major = SemiMajor();
  double focal = FocalDistance();
  double squared = major * major - focal * focal;
  return std::sqrt(squared > 0.0 ? squared : 0.0);
}

Point Ellipse::Center() const{
  return Point((firstFocus.x + secondFocus.x) / 2.0, (firstFocus.y + secondFocus.y) / 2.0);
}

Vector Ellipse::MajorAxis() const{
  return (secondFocus - firstFocus).Normalized();
}

double Ellipse::Eccentricity() const{
  return FocalDistance() / SemiMajor();
}

std::pair<Point, Point> Ellipse::Focuses() const{
  return {firstFocus, secondFocus};
}

std::pair<Line, Line> Ellipse::Directrices() const{
  Point center = Center();
  Vector axis = MajorAxis();
  double major = SemiMajor();
  double focal = FocalDistance();
  assert(focal > Math_Error);
  double offset = major * major / focal;
  Point firstPoint = center + axis * offset;
  Point secondPoint = center - axis * offset;
  Vector perpendicular = axis.Perpendicular();
  Line firstDirectrix(firstPoint, firstPoint + perpendicular);
  Line secondDirectrix(secondPoint, secondPoint + perpendicular);
  return {firstDirectrix, secondDirectrix};
}

double Ellipse::Perimeter() const{
  return 4.0 * SemiMajor() * std::comp_ellint_2(Eccentricity());
}

double Ellipse::Area() const{
  return pi * SemiMajor() * SemiMinor();
}

bool Ellipse::operator==(const Shape& another) const{
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if(!other){
    return false;
  }
  if(!DoublesClose(distanceSum, other->distanceSum)){
    return false;
  }
  bool sameOrder = firstFocus == other->firstFocus && secondFocus == other->secondFocus;
  bool swappedOrder = firstFocus == other->secondFocus && secondFocus == other->firstFocus;
  return sameOrder || swappedOrder;
}

bool Ellipse::IsCongruentTo(const Shape& another) const{
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if(!other){
    return false;
  }
  return DoublesClose(SemiMajor(), other->SemiMajor())
      && DoublesClose(SemiMinor(), other->SemiMinor());
}

bool Ellipse::IsSimilarTo(const Shape& another) const{
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if(!other){
    return false;
  }
  return DoublesClose(Eccentricity(), other->Eccentricity());
}

bool Ellipse::ContainsPoint(const Point& point) const{
  Point center = Center();
  Vector axis = MajorAxis();
  Vector radial = point - center;
  double major = SemiMajor();
  double minor = SemiMinor();
  if(minor < Math_Error){
    return false;
  }
  if(FocalDistance() < Math_Error){
    return radial.Length() <= major + Math_Error;
  }
  double along = radial.Dot(axis) / major;
  double across = radial.Dot(axis.Perpendicular()) / minor;
  return along * along + across * across <= 1.0 + Math_Error;
}

void Ellipse::Rotate(const Point& center, double angle){
  firstFocus = RotatePoint(firstFocus, center, angle);
  secondFocus = RotatePoint(secondFocus, center, angle);
}

void Ellipse::Reflect(const Point& center){
  firstFocus = ReflectPoint(firstFocus, center);
  secondFocus = ReflectPoint(secondFocus, center);
}

void Ellipse::Reflect(const Line& axis){
  firstFocus = ReflectPoint(firstFocus, axis);
  secondFocus = ReflectPoint(secondFocus, axis);
}

void Ellipse::Scale(const Point& center, double coefficient){
  firstFocus = ScalePoint(firstFocus, center, coefficient);
  secondFocus = ScalePoint(secondFocus, center, coefficient);
  distanceSum *= std::abs(coefficient);
}
