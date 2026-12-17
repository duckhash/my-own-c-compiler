#include "../include/lexer.hpp"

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
