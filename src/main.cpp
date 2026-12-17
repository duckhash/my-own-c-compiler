#include <iostream>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <string>
#include <unistd.h>
#include "../include/lexer.hpp"
#include "../include/preprocessor.hpp"
// std::regex id{R"([a-zA-Z_]\w*\b)"};
// std::regex constant{R"([0-9]+\b)"};
// std::regex int_k{R"(int\b)"};
// std::regex void_k{R"(void\b)"};
// std::regex return_k{R"(return\b)"};
// std::regex open_par{R"(\()"};
// std::regex close_par{R"(\))"};
// std::regex open_brace{R"(\{)"};
// std::regex close_brace{R"(\})"};
// std::regex semicolon{";"};

// void compilerDrive(char *inp) {
//
// }


// #define PREPROCESSOR_ON 

int main(int charc, char *charv[]) {
  // if (charc != 2) { // expects input file
  //   std::cerr << "Expects input file arg\n";
  //   return 1;
  // }

  if (charc == 1) {
    std::string source;
    std::getline(std::cin, source);
#ifdef PREPROCESSOR_ON
source = preprocess(source);
#endif
    try {
      for (const Token &tok : lex(source)) {
      std::cout << token_name(tok.type) << " '" << tok.text << "'\n";
      }
    } catch (const std::runtime_error &e) {
      std::cerr << e.what() << '\n';
      return 3;
    }

  } else if (charc > 1) {

    std::ifstream inputfile(charv[charc-1]);
    if (!inputfile) {
      std::cerr << "Error opening input file\n";
      return 2;
    }

    std::stringstream inputbuf;
    inputbuf << inputfile.rdbuf();
    std::string source = inputbuf.str();
#ifdef PREPROCESSOR_ON
source = preprocess(source);
#endif
    try {
      for (const Token &tok : lex(source)) {
      if (charc == 2) std::cout << token_name(tok.type) << " '" << tok.text << "'\n";
      }
    } catch (const std::runtime_error &e) {
      std::cerr << e.what() << '\n';
      return 3;
    }

  } else {

    std::cerr << "Wrong amount of args!\n";
    return 1;
  }

  return 0;
}
