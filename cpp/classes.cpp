#include <array>
#include <iostream>

class Vector2 {
private:
  int *data{};

public:
  Vector2(int x, int y) {
    data = new int[2]{x, y};
    std::cout << "Vector2(" << data[0] << ", " << data[1] << ") constructed.\n";
  }

  ~Vector2() { delete[] data; }

  void print() const {
    std::cout << "Vector2(" << data[0] << ", " << data[1] << ")\n";
  }

  int getX() const { return data[0]; }

  int getY() const { return data[1]; }
};

int main() {
  const Vector2 v{1, 3};
  v.print();
  std::cout << "X: " << v.getX() << " - Y: " << v.getY() << '\n';
  return 0;
}
