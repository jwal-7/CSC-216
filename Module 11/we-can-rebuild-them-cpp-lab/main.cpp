#include <iostream>
#include <sstream>

#include "src/avl.hpp"

int main() {
  AVL t;
    
  t.insert(t.root(), 4);
    
  t.insert(t.root(), 0);
  
  t.insert(t.root(), -1);
  
  t.insert(6);

  t.insert(8);

  t.seralize(std::cout);
  std::cout << "\n";

  t.remove(6);
  
  t.seralize(std::cout);
  std::cout << "\n";
  
  t.remove(0);

  t.seralize(std::cout);
  std::cout << "\n";

  std::ostringstream out;
  t.seralize(out);
  
}
