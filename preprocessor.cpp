#include <iostream>
#include <fstream>
#include <sstream>
#include <string>


int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Wrong amount of arguments!\n";
    return 1;
  }
  std::ifstream input(argv[1]);
  std::ofstream output("processed", "w");
  
  std::string line;
  char a, b;
  while (std::getline(input, line)) {
    std::istringstream iss(line);
    // continue from here

  }

  return 0;
}
