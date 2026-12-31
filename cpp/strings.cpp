#include <atomic>
#include <iostream>
#include <string>

int main() {
  std::cout << "Tell me your favorite color: ";
  std::string color{};

  std::cin >> color; // cuts on first whitespace

  std::cout << "Tell me your full name: ";
  std::string name{};

  std::getline(std::cin >> std::ws, name); // reads a full line

  std::cout << "Your name is " << name << " and your favorite color is "
            << color << '\n';

  // cast length (size_t) to int
  int l{static_cast<int>(name.length())};

  std::cout << "Your name is also " << l << " characters long.\n";
  // or I could pass name.length() directly to std::cout with no problem :)

  // string literals are c-style strings as default
  auto notFunFact{"roses are red."};
  std::cout << "Here is a fact that is not fun: " << notFunFact
            << " The type of this fact is char * (c-style string).\n";

  using namespace std::string_literals;

  // adding s to the end of a string with this namespace makes it a std::string
  auto funFact{"wombats poop cubes."s};
  std::cout << "Here is a fun fact: " << funFact
            << " The type of the fun fact is std::string.\n";

  return 0;
}
