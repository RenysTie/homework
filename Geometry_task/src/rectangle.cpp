#include "rectangle.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>

Rectangle::Rectangle(const Point& first, const Point& second, double ratio){
  Vector diagonal = second - first;
  double length = diagonal.Length();
  Vector along = diagonal.Normalized();
  Vector left = along.Perpendicular();
  double firstSide = length * ratio / std::sqrt(ratio * ratio + 1.0);
  double secondSide = length / std::sqrt(ratio * ratio + 1.0);
  double shorter = std::min(firstSide, secondSide);
  double longer = std::max(firstSide, secondSide);
  Vector shorterVector = (shorter * shorter / length) * along + (shorter * longer / length) * left;
  Vector longerVector = (longer * longer / length) * along - (shorter * longer / length) * left;
  Point shortCorner = first + shorterVector;
  Point longCorner = first + longerVector;
  vertices = {first, shortCorner, second, longCorner};
}

Point Rectangle::Center() const{
  return Point((vertices[0].x + vertices[2].x) / 2.0, (vertices[0].y + vertices[2].y) / 2.0);
}

std::pair<Line, Line> Rectangle::Diagonals() const{
  return {Line(vertices[0], vertices[2]), Line(vertices[1], vertices[3])};
}
