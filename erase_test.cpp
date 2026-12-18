#include <iostream>
#include <string>

int main(void) {
  std::string source("quick r//fire");
  for (std::size_t i = 0; i < source.length()-2; ++i) {
    if (source[i] == '/' && source[i+1] == '/') {
      source.erase(i, source.length() - 5);
    }
  }
  std::cout << source << std::endl;
  return 0;
}
