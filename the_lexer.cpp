#include <iostream>
#include <sstream>
#include <fstream>
#include <regex>
#include <stdexcept>
#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

enum class TokenType {
  Identifier,
  Constant,
  IntKeyword,
  VoidKeyword,
  ReturnKeyword,
  OpenParen,
  CloseParen,
  OpenBrace,
  CloseBrace,
  Semicolon,
};

struct Token {
  TokenType type;
  std::string text;
};

struct Rule {
  std::regex pattern;
  TokenType type;
};

const std::vector<Rule> rules = {
    {std::regex{R"(int\b)"}, TokenType::IntKeyword},
    {std::regex{R"(void\b)"}, TokenType::VoidKeyword},
    {std::regex{R"(return\b)"}, TokenType::ReturnKeyword},
    {std::regex{R"([a-zA-Z_]\w*\b)"}, TokenType::Identifier},
    {std::regex{R"([0-9]+\b)"}, TokenType::Constant},
    {std::regex{R"(\()"}, TokenType::OpenParen},
    {std::regex{R"(\))"}, TokenType::CloseParen},
    {std::regex{R"(\{)"}, TokenType::OpenBrace},
    {std::regex{R"(\})"}, TokenType::CloseBrace},
    {std::regex{R"(;)"}, TokenType::Semicolon},
};

std::vector<Token> lex(const std::string &source) {
  std::vector<Token> tokens;
  auto pos = source.cbegin();
  const auto end = source.cend();

  while (pos != end) {
    if (std::isspace(static_cast<unsigned char>(*pos))) {
      ++pos;
      continue;
    }
  

    std::ptrdiff_t best_len = 0;
    const Rule *best_rule = nullptr;

    for (const Rule &rule : rules) {
      auto flags = std::regex_constants::match_continuous;
      if (pos != source.cbegin()) {
        flags |= std::regex_constants::match_prev_avail;
      }

      std::smatch m;
      if (std::regex_search(pos, end, m, rule.pattern, flags)) {
        if (m.length(0) > best_len) {
          best_len = m.length(0);
          best_rule = &rule;
        }
      }
    }

    if (best_rule == nullptr) {
      throw std::runtime_error("Lexer error: unexpected character '" + std::string(1, *pos) + "'");
    }

    tokens.push_back({best_rule->type, std::string(pos, pos + best_len)});
    pos += best_len;
  }

  return tokens;
}

const char *token_name(TokenType t) {
  switch (t) {
    case TokenType::Identifier: return "Identifier";
    case TokenType::Constant: return "Constant";
    case TokenType::IntKeyword: return "IntKeyword";
    case TokenType::VoidKeyword: return "VoidKeyword";
    case TokenType::ReturnKeyword: return "ReturnKeyword";
    case TokenType::OpenParen: return "OpenParen";
    case TokenType::CloseParen: return "CloseParen";
    case TokenType::OpenBrace: return "OpenBrace";
    case TokenType::CloseBrace: return "CloseBrace";
    case TokenType::Semicolon: return "Semicolon";
  }
  return "?";
}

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

  try {
    for (const Token &tok : lex(source)) {
    std::cout << token_name(tok.type) << " '" << tok.text << "'\n";
    }
  } catch (const std::runtime_error &e) {
    std::cerr << e.what() << '\n';
    return 3;
  }
}
