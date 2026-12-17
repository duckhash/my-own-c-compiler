#ifndef LEXER
#define LEXER 

#include <string>
#include <regex>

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

std::vector<Token> lex(const std::string &source);
const char *token_name(TokenType t);

#endif
