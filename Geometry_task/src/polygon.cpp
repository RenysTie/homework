#include "polygon.hpp"
#include "vector.hpp"
#include <algorithm>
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

  std::vector<Point> ReversedVertices(const std::vector<Point>& vertices){
    return std::vector<Point>(vertices.rbegin(), vertices.rend());
  }

  std::vector<Point> StartingFromSmallest(const std::vector<Point>& vertices){
    if(vertices.empty()){
      return vertices;
    }
    std::size_t smallest = 0;
    for(std::size_t i = 1; i < vertices.size(); ++i){
      bool smaller = vertices[i].x < vertices[smallest].x - Math_Error
          || (std::abs(vertices[i].x - vertices[smallest].x) <= Math_Error
          && vertices[i].y < vertices[smallest].y - Math_Error);
      if(smaller){
        smallest = i;
      }
    }
    std::vector<Point> result = vertices;
    std::rotate(result.begin(), result.begin() + smallest, result.end());
    return result;
  }

  bool SameVertices(const std::vector<Point>& first, const std::vector<Point>& second){
    if(first.size() != second.size()){
      return false;
    }
    std::vector<Point> firstFromSmallest = StartingFromSmallest(first);
    std::vector<Point> secondFromSmallest = StartingFromSmallest(second);
    std::vector<Point> secondReversed = StartingFromSmallest(ReversedVertices(second));
    return firstFromSmallest == secondFromSmallest || firstFromSmallest == secondReversed;
  }

  void CanonicalSides(const std::vector<Point>& vertices, bool scaled,
      std::vector<double>& sides, std::vector<double>& turns){
    std::size_t count = vertices.size();
    sides.clear();
    turns.clear();
    if(count == 0){
      return;
    }
    std::vector<double> allSides(count);
    std::vector<double> allTurns(count);
    for(std::size_t i = 0; i < count; ++i){
      Vector previousEdge = vertices[i] - vertices[(count + i - 1) % count];
      Vector nextEdge = vertices[(i + 1) % count] - vertices[i];
      allSides[i] = nextEdge.Length();
      allTurns[i] = std::atan2(previousEdge.Cross(nextEdge), previousEdge.Dot(nextEdge));
    }
    std::size_t start = 0;
    for(std::size_t i = 1; i < count; ++i){
      if(allSides[i] > allSides[start]){
        start = i;
      }
    }
    double divisor = scaled ? allSides[start] : 1.0;
    for(std::size_t k = 0; k < count; ++k){
      std::size_t index = (start + k) % count;
      sides.push_back(allSides[index] / divisor);
      turns.push_back(allTurns[index]);
    }
  }

  bool SequencesClose(const std::vector<double>& firstSides,
      const std::vector<double>& firstTurns,
      const std::vector<double>& secondSides,
      const std::vector<double>& secondTurns){
    if(firstSides.size() != secondSides.size()){
      return false;
    }
    for(std::size_t i = 0; i < firstSides.size(); ++i){
      if(!DoublesClose(firstSides[i], secondSides[i])){
        return false;
      }
      if(!DoublesClose(firstTurns[i], secondTurns[i])){
        return false;
      }
    }
    return true;
  }

  bool CanonicalFormsMatch(const std::vector<Point>& first,
      const std::vector<Point>& second, bool scaled){
    std::vector<double> firstSides;
    std::vector<double> firstTurns;
    std::vector<double> secondSides;
    std::vector<double> secondTurns;
    CanonicalSides(first, scaled, firstSides, firstTurns);
    std::vector<std::vector<Point>> orders{second, ReversedVertices(second)};
    for(const std::vector<Point>& order : orders){
      CanonicalSides(order, scaled, secondSides, secondTurns);
      for(int sign = 0; sign < 2; ++sign){
        if(SequencesClose(firstSides, firstTurns, secondSides, secondTurns)){
          return true;
        }
        for(double& turn : secondTurns){
          turn = -turn;
        }
      }
    }
    return false;
  }
}

Polygon::Polygon(const std::vector<Point>& vertices) : vertices(vertices){}

Polygon::Polygon(std::initializer_list<Point> vertices) : vertices(vertices){}

std::size_t Polygon::VerticesCount() const{
  return vertices.size();
}

const std::vector<Point>& Polygon::GetVertices() const{
  return vertices;
}

bool Polygon::IsConvex() const{
  std::size_t count = vertices.size();
  if(count < 3){
    return false;
  }
  int sign = 0;
  for(std::size_t i = 0; i < count; ++i){
    Point first = vertices[i];
    Point second = vertices[(i + 1) % count];
    Point third = vertices[(i + 2) % count];
    Vector edge1 = second - first;
    Vector edge2 = third - second;
    double cross = edge1.Cross(edge2);
    double scale = edge1.Length() * edge2.Length();
    if(scale < Math_Error || std::abs(cross) <= Math_Error * scale){
      continue;
    }
    int current = cross > 0 ? 1 : -1;
    if(sign == 0){
      sign = current;
    }else if(current != sign){
      return false;
    }
  }
  return true;
}

double Polygon::Perimeter() const{
  double total = 0.0;
  std::size_t count = vertices.size();
  for(std::size_t i = 0; i < count; ++i){
    total += Distance(vertices[i], vertices[(i + 1) % count]);
  }
  return total;
}

double Polygon::Area() const{
  double total = 0.0;
  std::size_t count = vertices.size();
  for(std::size_t i = 0; i < count; ++i){
    Point first = vertices[i];
    Point second = vertices[(i + 1) % count];
    total += first.x * second.y - second.x * first.y;
  }
  return std::abs(total) / 2.0;
}

bool Polygon::operator==(const Shape& another) const{
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if(!other){
    return false;
  }
  return SameVertices(vertices, other->vertices);
}

bool Polygon::IsCongruentTo(const Shape& another) const{
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if(!other || other->vertices.size() != vertices.size()){
    return false;
  }
  return CanonicalFormsMatch(vertices, other->vertices, false);
}

bool Polygon::IsSimilarTo(const Shape& another) const{
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if(!other || other->vertices.size() != vertices.size()){
    return false;
  }
  return CanonicalFormsMatch(vertices, other->vertices, true);
}

bool Polygon::ContainsPoint(const Point& point) const{
  std::size_t count = vertices.size();
  if(count < 3){
    return false;
  }
  int crossings = 0;
  for(std::size_t i = 0; i < count; ++i){
    Point first = vertices[i];
    Point second = vertices[(i + 1) % count];
    Vector edge = second - first;
    Vector toPoint = point - first;
    double length = edge.Length();
    double projection = toPoint.Dot(edge) / length;
    double distance = std::abs(edge.Cross(toPoint)) / length;
    if(projection >= -Math_Error && projection <= length + Math_Error
        && distance <= Math_Error){
      return true;
    }
    if((first.y > point.y) == (second.y > point.y)){
      continue;
    }
    double xIntersection = first.x + (point.y - first.y) * (second.x - first.x)
        / (second.y - first.y);
    if(xIntersection >= point.x - Math_Error){
      ++crossings;
    }
  }
  return (crossings % 2) == 1;
}

void Polygon::Rotate(const Point& center, double angle){
  for(Point& vertex : vertices){
    vertex = RotatePoint(vertex, center, angle);
  }
}

void Polygon::Reflect(const Point& center){
  for(Point& vertex : vertices){
    vertex = ReflectPoint(vertex, center);
  }
}

void Polygon::Reflect(const Line& axis){
  for(Point& vertex : vertices){
    vertex = ReflectPoint(vertex, axis);
  }
}

void Polygon::Scale(const Point& center, double coefficient){
  for(Point& vertex : vertices){
    vertex = ScalePoint(vertex, center, coefficient);
  }
}
