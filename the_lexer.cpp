#include <iostream>
#include <sstream>
#include <fstream>
#include <regex>

std::regex id{R"([a-zA-Z_]\w*\b)"};
std::regex constant{R"([0-9]+\b)"};
std::regex int_k{R"(int\b)"};
std::regex void_k{R"(void\b)"};
std::regex return_k{R"(return\b)"};
std::regex open_par{R"(\()"};
std::regex close_par{R"(\))"};
std::regex open_brace{R"(\{)"};
std::regex close_brace{R"(\})"};
std::regex semicolon{";"};

int main(int charc, char *charv[]) {
  if (charc != 2) { // expects input file
    std::cerr << "Expects input file arg\n";
    return 1;
  }

  std::ifstream inputfile(charv[1]);
  if (!inputfile) {
    std::cerr << "Error opening input file\n";
    return 2;
  }

  std::stringstream inputbuf;
  inputbuf << inputfile.rdbuf();
  std::string source = inputbuf.str();
}
