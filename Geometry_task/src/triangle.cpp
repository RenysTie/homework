#include "triangle.hpp"

Triangle::Triangle(const Point& first, const Point& second, const Point& third)
    : Polygon(std::vector<Point>{first, second, third}){}

Point Triangle::Circumcenter() const{
  const Point& a = vertices[0];
  const Point& b = vertices[1];
  const Point& c = vertices[2];
  double denominator = 2.0 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
  double aSquared = a.x * a.x + a.y * a.y;
  double bSquared = b.x * b.x + b.y * b.y;
  double cSquared = c.x * c.x + c.y * c.y;
  double centerX = (aSquared * (b.y - c.y) + bSquared * (c.y - a.y) + cSquared * (a.y - b.y))
      / denominator;
  double centerY = (aSquared * (c.x - b.x) + bSquared * (a.x - c.x) + cSquared * (b.x - a.x))
      / denominator;
  return Point(centerX, centerY);
}

Circle Triangle::CircumscribedCircle() const{
  Point center = Circumcenter();
  return Circle(center, Distance(center, vertices[0]));
}

Circle Triangle::InscribedCircle() const{
  const Point& a = vertices[0];
  const Point& b = vertices[1];
  const Point& c = vertices[2];
  double sideA = Distance(b, c);
  double sideB = Distance(a, c);
  double sideC = Distance(a, b);
  double perimeter = sideA + sideB + sideC;
  Point center((sideA * a.x + sideB * b.x + sideC * c.x) / perimeter,
      (sideA * a.y + sideB * b.y + sideC * c.y) / perimeter);
  double radius = 2.0 * Area() / perimeter;
  return Circle(center, radius);
}

Point Triangle::Centroid() const{
  return Point((vertices[0].x + vertices[1].x + vertices[2].x) / 3.0,
      (vertices[0].y + vertices[1].y + vertices[2].y) / 3.0);
}

Point Triangle::Orthocenter() const{
  Point circumcenter = Circumcenter();
  Point centroid = Centroid();
  return Point(3.0 * centroid.x - 2.0 * circumcenter.x, 3.0 * centroid.y - 2.0 * circumcenter.y);
}

Line Triangle::EulerLine() const{
  Point circumcenter = Circumcenter();
  Point orthocenter = Orthocenter();
  if(circumcenter == orthocenter){
    return Line(circumcenter, vertices[0]);
  }
  return Line(circumcenter, orthocenter);
}

Circle Triangle::NinePointsCircle() const{
  Point circumcenter = Circumcenter();
  Point orthocenter = Orthocenter();
  Point center((circumcenter.x + orthocenter.x) / 2.0, (circumcenter.y + orthocenter.y) / 2.0);
  return Circle(center, Distance(circumcenter, vertices[0]) / 2.0);
}
