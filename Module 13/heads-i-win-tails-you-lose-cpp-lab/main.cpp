#include <iostream>

#include "src/flipper.hpp"

int main() {
  // flip(n, m, p, filename)

  flip(10, 10, 50, "dataA1.csv");
  flip(10, 10, 75, "dataA2.csv");
  flip(10, 10, 25, "dataA3.csv");

  flip(50, 10, 50, "dataB1.csv");
  flip(50, 10, 75, "dataB2.csv");
  flip(50, 10, 25, "dataB3.csv");

  flip(100, 10, 50, "dataC1.csv");
  flip(100, 10, 75, "dataC2.csv");
  flip(100, 10, 25, "dataC3.csv");
}
