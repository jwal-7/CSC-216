#include <iostream>

#include "src/factorial.hpp"
#include "src/HuffmanCompressor.hpp"

int main() {
  std::cout << "The factorial of 5 is " << factorial(5) << std::endl;

  HuffmanComp comp;
  
  std::string test = comp.compress("dogs do not spot hot pots or cats");

  std::cout << "value at d:" << comp.binaryCodeHashmap['d'];
  std::cout << "\nhashmap size: " << comp.binaryCodeHashmap.size();

  Node<char> temp = comp.queue.top();
  Node<char>* t = &temp;
  std::cout << "\nqueue size:" << comp.queue.size();
  std::cout << "\nqueue node 1 data:" << static_cast<int>(temp.getData());
  std::cout << "\nqueue node 1 prio:" << temp.getPrio();
  std::cout << "\ndo i live? " << static_cast<int>(temp.left()->getData());
  std::cout << "\nprio of o or space: " << static_cast<int>(temp.left()->left()->getPrio());
  std::cout << "\nshould be o or space:" << "[" << temp.left()->left()->getData()<< "]\n";
}
