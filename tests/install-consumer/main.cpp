#include <mathcloud/current/core/lexer.hpp>

int main() {
    const mathcloud::common::Token token;
    return token.m_tokenKind == mathcloud::common::TokenKind::Invalid ? 0 : 1;
}
