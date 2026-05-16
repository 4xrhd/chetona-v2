#include <cstdlib>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace chetona {

enum class TokenType {
    AROMVHO, SHOMAPTI, DHORO, VAR, SHORTO, NATUVA, NAHOLE, ONNO_THAY,
    GHURNON, JOTOKHON, SHOTTO, MITHYA,
    SHONKOLON, BIYOJON, GUNON, VABHON, MOD, SHOMOTA, BORO, CHOTO,
    PRODORSHON, GROHON, GROHON_SHOBDO, GROHON_SHONKHYA,
    NUMBER, STRING, IDENTIFIER,
    PLUS, MINUS, MULTIPLY, DIVIDE, MODULO,
    ASSIGN, EQUAL, NOT_EQUAL, GREATER, LESS, GREATER_EQUAL, LESS_EQUAL,
    LPAREN, RPAREN, LBRACE, RBRACE, SEMICOLON, COMMA,
    END_OF_FILE, UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

enum class NodeType {
    PROGRAM, MAIN_FUNCTION, BLOCK,
    VARIABLE_DECLARATION, ASSIGNMENT,
    IF_STATEMENT, WHILE_LOOP, FOR_LOOP,
    PRINT_STATEMENT, INPUT_STATEMENT,
    BINARY_EXPRESSION, LITERAL, IDENTIFIER, FUNCTION_CALL, RETURN_STATEMENT
};

struct ASTNode {
    NodeType type;
    std::string value;
    std::vector<std::shared_ptr<ASTNode>> children;
    ASTNode(NodeType t, const std::string& v = "") : type(t), value(v) {}
};

class ParserError : public std::runtime_error {
public:
    ParserError(const std::string& msg, int line, int col)
        : std::runtime_error("Parser Error at line " + std::to_string(line) +
                             ", column " + std::to_string(col) + ": " + msg) {}
};

class Lexer {
private:
    std::string source;
    size_t pos = 0;
    int line = 1;
    int column = 1;
    std::unordered_map<std::string, TokenType> keywords = {
        {"aromvho", TokenType::AROMVHO}, {"shomapti", TokenType::SHOMAPTI}, {"dhoro", TokenType::DHORO},
        {"var", TokenType::VAR}, {"shorto", TokenType::SHORTO}, {"natuva", TokenType::NATUVA},
        {"nahole", TokenType::NAHOLE}, {"onno_thay", TokenType::ONNO_THAY}, {"ghurnon", TokenType::GHURNON},
        {"jotokhon", TokenType::JOTOKHON}, {"shotto", TokenType::SHOTTO}, {"mithya", TokenType::MITHYA},
        {"shonkolon", TokenType::SHONKOLON}, {"biyojon", TokenType::BIYOJON}, {"gunon", TokenType::GUNON},
        {"vabhon", TokenType::VABHON}, {"mod", TokenType::MOD}, {"shomota", TokenType::SHOMOTA},
        {"boro", TokenType::BORO}, {"choto", TokenType::CHOTO}, {"prodorshon", TokenType::PRODORSHON},
        {"grohon", TokenType::GROHON}, {"grohon_shobdo", TokenType::GROHON_SHOBDO}, {"grohon_shonkhya", TokenType::GROHON_SHONKHYA}
    };

    char peek() const { return pos < source.size() ? source[pos] : '\0'; }
    char peekNext() const { return pos + 1 < source.size() ? source[pos + 1] : '\0'; }

    char advance() {
        char c = source[pos++];
        if (c == '\n') { ++line; column = 1; }
        else { ++column; }
        return c;
    }

    void skipWhitespaceAndComments() {
        while (true) {
            while (std::isspace(static_cast<unsigned char>(peek()))) advance();
            if (peek() == '/' && peekNext() == '/') {
                while (peek() != '\n' && peek() != '\0') advance();
                continue;
            }
            break;
        }
    }

    Token readNumber() {
        int l = line, c = column;
        std::string v;
        while (std::isdigit(static_cast<unsigned char>(peek())) || peek() == '.') v += advance();
        return {TokenType::NUMBER, v, l, c};
    }

    Token readString() {
        int l = line, c = column;
        advance();
        std::string v;
        while (peek() != '"' && peek() != '\0') v += advance();
        if (peek() == '"') advance();
        return {TokenType::STRING, v, l, c};
    }

    Token readIdentifier() {
        int l = line, c = column;
        std::string v;
        while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') v += advance();
        auto it = keywords.find(v);
        if (it != keywords.end()) return {it->second, v, l, c};
        return {TokenType::IDENTIFIER, v, l, c};
    }

public:
    explicit Lexer(const std::string& src) : source(src) {}

    std::vector<Token> tokenize() {
        std::vector<Token> out;
        while (pos < source.size()) {
            skipWhitespaceAndComments();
            if (pos >= source.size()) break;

            char c = peek();
            int l = line, col = column;

            if (std::isdigit(static_cast<unsigned char>(c))) { out.push_back(readNumber()); continue; }
            if (c == '"') { out.push_back(readString()); continue; }
            if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') { out.push_back(readIdentifier()); continue; }

            switch (c) {
                case '+': advance(); out.push_back({TokenType::PLUS, "+", l, col}); break;
                case '-': advance(); out.push_back({TokenType::MINUS, "-", l, col}); break;
                case '*': advance(); out.push_back({TokenType::MULTIPLY, "*", l, col}); break;
                case '/': advance(); out.push_back({TokenType::DIVIDE, "/", l, col}); break;
                case '%': advance(); out.push_back({TokenType::MODULO, "%", l, col}); break;
                case '=':
                    advance();
                    if (peek() == '=') { advance(); out.push_back({TokenType::EQUAL, "==", l, col}); }
                    else out.push_back({TokenType::ASSIGN, "=", l, col});
                    break;
                case '!':
                    advance();
                    if (peek() == '=') { advance(); out.push_back({TokenType::NOT_EQUAL, "!=", l, col}); }
                    else out.push_back({TokenType::UNKNOWN, "!", l, col});
                    break;
                case '>':
                    advance();
                    if (peek() == '=') { advance(); out.push_back({TokenType::GREATER_EQUAL, ">=", l, col}); }
                    else out.push_back({TokenType::GREATER, ">", l, col});
                    break;
                case '<':
                    advance();
                    if (peek() == '=') { advance(); out.push_back({TokenType::LESS_EQUAL, "<=", l, col}); }
                    else out.push_back({TokenType::LESS, "<", l, col});
                    break;
                case '(': advance(); out.push_back({TokenType::LPAREN, "(", l, col}); break;
                case ')': advance(); out.push_back({TokenType::RPAREN, ")", l, col}); break;
                case '{': advance(); out.push_back({TokenType::LBRACE, "{", l, col}); break;
                case '}': advance(); out.push_back({TokenType::RBRACE, "}", l, col}); break;
                case ';': advance(); out.push_back({TokenType::SEMICOLON, ";", l, col}); break;
                case ',': advance(); out.push_back({TokenType::COMMA, ",", l, col}); break;
                default:
                    advance();
                    out.push_back({TokenType::UNKNOWN, std::string(1, c), l, col});
                    break;
            }
        }
        out.push_back({TokenType::END_OF_FILE, "", line, column});
        return out;
    }

    static std::string tokenTypeToString(TokenType t) {
        static const char* names[] = {
            "AROMVHO", "SHOMAPTI", "DHORO", "VAR", "SHORTO", "NATUVA", "NAHOLE", "ONNO_THAY",
            "GHURNON", "JOTOKHON", "SHOTTO", "MITHYA",
            "SHONKOLON", "BIYOJON", "GUNON", "VABHON", "MOD", "SHOMOTA", "BORO", "CHOTO",
            "PRODORSHON", "GROHON", "GROHON_SHOBDO", "GROHON_SHONKHYA",
            "NUMBER", "STRING", "IDENTIFIER",
            "PLUS", "MINUS", "MULTIPLY", "DIVIDE", "MODULO",
            "ASSIGN", "EQUAL", "NOT_EQUAL", "GREATER", "LESS", "GREATER_EQUAL", "LESS_EQUAL",
            "LPAREN", "RPAREN", "LBRACE", "RBRACE", "SEMICOLON", "COMMA",
            "END_OF_FILE", "UNKNOWN"
        };
        return names[static_cast<int>(t)];
    }
};

class Parser {
private:
    std::vector<Token> tokens;
    size_t current = 0;

    Token peek() const { return tokens[current]; }
    Token previous() const { return tokens[current - 1]; }
    bool isAtEnd() const { return peek().type == TokenType::END_OF_FILE; }

    Token advance() {
        if (!isAtEnd()) ++current;
        return previous();
    }

    bool check(TokenType t) const {
        if (isAtEnd()) return false;
        return peek().type == t;
    }

    bool match(std::initializer_list<TokenType> types) {
        for (TokenType t : types) {
            if (check(t)) {
                advance();
                return true;
            }
        }
        return false;
    }

    Token expect(TokenType t, const std::string& msg) {
        if (check(t)) return advance();
        throw ParserError(msg, peek().line, peek().column);
    }

    std::shared_ptr<ASTNode> parseStatement() {
        if (check(TokenType::DHORO) || check(TokenType::VAR)) return parseVariableDeclaration();
        if (check(TokenType::SHORTO)) return parseIfStatement();
        if (check(TokenType::GHURNON)) return parseWhileLoop();
        if (check(TokenType::JOTOKHON)) return parseForLoop();
        if (check(TokenType::PRODORSHON)) return parsePrintStatement();
        if (check(TokenType::GROHON)) return parseGrohonStatement();

        if (check(TokenType::SHOMAPTI)) {
            advance();
            expect(TokenType::LPAREN, "Expected '(' after 'shomapti'");
            expect(TokenType::RPAREN, "Expected ')' after 'shomapti('");
            expect(TokenType::SEMICOLON, "Expected ';' after 'shomapti()'");
            return std::make_shared<ASTNode>(NodeType::RETURN_STATEMENT, "return");
        }

        if (check(TokenType::IDENTIFIER)) {
            Token name = advance();
            expect(TokenType::ASSIGN, "Expected '=' after identifier");
            auto expr = parseExpression();
            expect(TokenType::SEMICOLON, "Expected ';' after assignment");
            auto n = std::make_shared<ASTNode>(NodeType::ASSIGNMENT, name.value);
            n->children.push_back(expr);
            return n;
        }

        throw ParserError("Unexpected token: " + peek().value, peek().line, peek().column);
    }

    std::shared_ptr<ASTNode> parseBlock() {
        expect(TokenType::LBRACE, "Expected '{'");
        auto b = std::make_shared<ASTNode>(NodeType::BLOCK, "block");
        while (!check(TokenType::RBRACE) && !isAtEnd()) b->children.push_back(parseStatement());
        expect(TokenType::RBRACE, "Expected '}'");
        return b;
    }

    std::shared_ptr<ASTNode> parseVariableDeclaration() {
        advance();
        Token name = expect(TokenType::IDENTIFIER, "Expected variable name");
        expect(TokenType::ASSIGN, "Expected '=' after variable name");
        auto v = parseExpression();
        expect(TokenType::SEMICOLON, "Expected ';' after declaration");
        auto n = std::make_shared<ASTNode>(NodeType::VARIABLE_DECLARATION, name.value);
        n->children.push_back(v);
        return n;
    }

    std::shared_ptr<ASTNode> parseIfStatement() {
        advance();
        expect(TokenType::LPAREN, "Expected '(' after 'shorto'");
        auto cond = parseExpression();
        expect(TokenType::RPAREN, "Expected ')' after condition");
        auto thenBlock = parseBlock();

        auto n = std::make_shared<ASTNode>(NodeType::IF_STATEMENT, "if");
        n->children.push_back(cond);
        n->children.push_back(thenBlock);

        while (check(TokenType::NATUVA) || check(TokenType::NAHOLE)) {
            advance();
            expect(TokenType::LPAREN, "Expected '(' after else-if");
            auto ec = parseExpression();
            expect(TokenType::RPAREN, "Expected ')' after else-if condition");
            auto eb = parseBlock();
            auto ei = std::make_shared<ASTNode>(NodeType::IF_STATEMENT, "elseif");
            ei->children.push_back(ec);
            ei->children.push_back(eb);
            n->children.push_back(ei);
        }

        if (check(TokenType::ONNO_THAY)) {
            advance();
            n->children.push_back(parseBlock());
        }
        return n;
    }

    std::shared_ptr<ASTNode> parseWhileLoop() {
        advance();
        expect(TokenType::LPAREN, "Expected '(' after 'ghurnon'");
        auto cond = parseExpression();
        expect(TokenType::RPAREN, "Expected ')' after condition");
        auto b = parseBlock();
        auto n = std::make_shared<ASTNode>(NodeType::WHILE_LOOP, "while");
        n->children.push_back(cond);
        n->children.push_back(b);
        return n;
    }

    std::shared_ptr<ASTNode> parseForLoop() {
        advance();
        expect(TokenType::LPAREN, "Expected '(' after 'jotokhon'");
        auto init = parseVariableDeclaration();
        auto cond = parseExpression();
        expect(TokenType::SEMICOLON, "Expected ';' after loop condition");
        Token name = expect(TokenType::IDENTIFIER, "Expected identifier in update");
        expect(TokenType::ASSIGN, "Expected '=' in update");
        auto upExpr = parseExpression();
        expect(TokenType::RPAREN, "Expected ')' after update");
        auto body = parseBlock();

        auto update = std::make_shared<ASTNode>(NodeType::ASSIGNMENT, name.value);
        update->children.push_back(upExpr);

        auto n = std::make_shared<ASTNode>(NodeType::FOR_LOOP, "for");
        n->children.push_back(init);
        n->children.push_back(cond);
        n->children.push_back(update);
        n->children.push_back(body);
        return n;
    }

    std::shared_ptr<ASTNode> parsePrintStatement() {
        advance();
        expect(TokenType::LPAREN, "Expected '(' after 'prodorshon'");
        auto e = parseExpression();
        expect(TokenType::RPAREN, "Expected ')' after print expression");
        expect(TokenType::SEMICOLON, "Expected ';' after print statement");
        auto n = std::make_shared<ASTNode>(NodeType::PRINT_STATEMENT, "print");
        n->children.push_back(e);
        return n;
    }

    std::shared_ptr<ASTNode> parseGrohonStatement() {
        advance();
        expect(TokenType::LPAREN, "Expected '(' after 'grohon'");
        Token id = expect(TokenType::IDENTIFIER, "Expected variable in 'grohon(var)'");
        expect(TokenType::RPAREN, "Expected ')' after input variable");
        expect(TokenType::SEMICOLON, "Expected ';' after input statement");
        return std::make_shared<ASTNode>(NodeType::INPUT_STATEMENT, id.value);
    }

    std::shared_ptr<ASTNode> parseExpression() { return parseEquality(); }

    template <typename F>
    std::shared_ptr<ASTNode> parseBinary(F nextParser, std::initializer_list<TokenType> types) {
        auto expr = (this->*nextParser)();
        while (match(types)) {
            std::string op = previous().value;
            auto right = (this->*nextParser)();
            auto n = std::make_shared<ASTNode>(NodeType::BINARY_EXPRESSION, op);
            n->children.push_back(expr);
            n->children.push_back(right);
            expr = n;
        }
        return expr;
    }

    std::shared_ptr<ASTNode> parseEquality() { return parseBinary(&Parser::parseComparison, {TokenType::EQUAL, TokenType::NOT_EQUAL}); }
    std::shared_ptr<ASTNode> parseComparison() { return parseBinary(&Parser::parseTerm, {TokenType::GREATER, TokenType::LESS, TokenType::GREATER_EQUAL, TokenType::LESS_EQUAL, TokenType::BORO, TokenType::CHOTO, TokenType::SHOMOTA}); }
    std::shared_ptr<ASTNode> parseTerm() { return parseBinary(&Parser::parseFactor, {TokenType::PLUS, TokenType::MINUS, TokenType::SHONKOLON, TokenType::BIYOJON}); }
    std::shared_ptr<ASTNode> parseFactor() { return parseBinary(&Parser::parsePrimary, {TokenType::MULTIPLY, TokenType::DIVIDE, TokenType::MODULO, TokenType::GUNON, TokenType::VABHON, TokenType::MOD}); }

    std::shared_ptr<ASTNode> parsePrimary() {
        if (match({TokenType::NUMBER})) return std::make_shared<ASTNode>(NodeType::LITERAL, previous().value);
        if (match({TokenType::STRING})) return std::make_shared<ASTNode>(NodeType::LITERAL, "\"" + previous().value + "\"");
        if (match({TokenType::SHOTTO})) return std::make_shared<ASTNode>(NodeType::LITERAL, "true");
        if (match({TokenType::MITHYA})) return std::make_shared<ASTNode>(NodeType::LITERAL, "false");
        if (match({TokenType::IDENTIFIER})) return std::make_shared<ASTNode>(NodeType::IDENTIFIER, previous().value);

        if (match({TokenType::GROHON_SHOBDO})) {
            expect(TokenType::LPAREN, "Expected '(' after 'grohon_shobdo'");
            expect(TokenType::RPAREN, "Expected ')' after 'grohon_shobdo('");
            return std::make_shared<ASTNode>(NodeType::FUNCTION_CALL, "grohon_shobdo");
        }

        if (match({TokenType::GROHON_SHONKHYA})) {
            expect(TokenType::LPAREN, "Expected '(' after 'grohon_shonkhya'");
            expect(TokenType::RPAREN, "Expected ')' after 'grohon_shonkhya('");
            return std::make_shared<ASTNode>(NodeType::FUNCTION_CALL, "grohon_shonkhya");
        }

        if (match({TokenType::SHONKOLON, TokenType::BIYOJON, TokenType::GUNON, TokenType::VABHON,
                   TokenType::MOD, TokenType::SHOMOTA, TokenType::BORO, TokenType::CHOTO})) {
            std::string fn = previous().value;
            expect(TokenType::LPAREN, "Expected '(' after function name");
            auto l = parseExpression();
            expect(TokenType::COMMA, "Expected ',' between arguments");
            auto r = parseExpression();
            expect(TokenType::RPAREN, "Expected ')' after arguments");

            std::string op = fn;
            if (fn == "shonkolon") op = "+";
            else if (fn == "biyojon") op = "-";
            else if (fn == "gunon") op = "*";
            else if (fn == "vabhon") op = "/";
            else if (fn == "mod") op = "%";
            else if (fn == "shomota") op = "==";
            else if (fn == "boro") op = ">";
            else if (fn == "choto") op = "<";

            auto n = std::make_shared<ASTNode>(NodeType::BINARY_EXPRESSION, op);
            n->children.push_back(l);
            n->children.push_back(r);
            return n;
        }

        if (match({TokenType::LPAREN})) {
            auto e = parseExpression();
            expect(TokenType::RPAREN, "Expected ')' after expression");
            return e;
        }

        throw ParserError("Unexpected token in expression: " + peek().value, peek().line, peek().column);
    }

public:
    explicit Parser(const std::vector<Token>& toks) : tokens(toks) {}

    std::shared_ptr<ASTNode> parse() {
        auto p = std::make_shared<ASTNode>(NodeType::PROGRAM, "program");
        while (!isAtEnd()) {
            if (check(TokenType::AROMVHO)) p->children.push_back(parseMainFunction());
            else advance();
        }
        return p;
    }

    std::shared_ptr<ASTNode> parseMainFunction() {
        expect(TokenType::AROMVHO, "Expected 'aromvho'");
        expect(TokenType::LPAREN, "Expected '(' after 'aromvho'");
        expect(TokenType::RPAREN, "Expected ')' after 'aromvho('");
        auto n = std::make_shared<ASTNode>(NodeType::MAIN_FUNCTION, "main");
        n->children.push_back(parseBlock());
        return n;
    }
};

class Interpreter {
private:
    struct Value {
        enum class Type { NUMBER, STRING, BOOLEAN } type = Type::NUMBER;
        double number = 0.0;
        std::string str;
        bool boolean = false;
    };

    std::unordered_map<std::string, Value> vars;

    static bool isNumberLiteral(const std::string& s) {
        if (s.empty()) return false;
        bool seenDot = false;
        size_t i = (s[0] == '-') ? 1 : 0;
        for (; i < s.size(); ++i) {
            if (s[i] == '.') {
                if (seenDot) return false;
                seenDot = true;
            } else if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
                return false;
            }
        }
        return true;
    }

    static Value makeNumber(double v) {
        Value out;
        out.type = Value::Type::NUMBER;
        out.number = v;
        return out;
    }

    static Value makeString(const std::string& v) {
        Value out;
        out.type = Value::Type::STRING;
        out.str = v;
        return out;
    }

    static Value makeBool(bool v) {
        Value out;
        out.type = Value::Type::BOOLEAN;
        out.boolean = v;
        return out;
    }

    static double toNumber(const Value& v) {
        if (v.type == Value::Type::NUMBER) return v.number;
        if (v.type == Value::Type::BOOLEAN) return v.boolean ? 1.0 : 0.0;
        try { return std::stod(v.str); } catch (...) { return 0.0; }
    }

    static bool toBool(const Value& v) {
        if (v.type == Value::Type::BOOLEAN) return v.boolean;
        if (v.type == Value::Type::NUMBER) return v.number != 0.0;
        return !v.str.empty();
    }

    static std::string toString(const Value& v) {
        if (v.type == Value::Type::STRING) return v.str;
        if (v.type == Value::Type::BOOLEAN) return v.boolean ? "true" : "false";
        std::ostringstream ss;
        ss << v.number;
        return ss.str();
    }

    Value evalExpr(const std::shared_ptr<ASTNode>& n) {
        if (!n) return makeNumber(0);
        if (n->type == NodeType::LITERAL) {
            if (n->value == "true") return makeBool(true);
            if (n->value == "false") return makeBool(false);
            if (n->value.size() >= 2 && n->value.front() == '"' && n->value.back() == '"') {
                return makeString(n->value.substr(1, n->value.size() - 2));
            }
            if (isNumberLiteral(n->value)) return makeNumber(std::stod(n->value));
            return makeString(n->value);
        }
        if (n->type == NodeType::IDENTIFIER) {
            auto it = vars.find(n->value);
            if (it == vars.end()) throw std::runtime_error("Undefined variable: " + n->value);
            return it->second;
        }
        if (n->type == NodeType::FUNCTION_CALL) {
            if (n->value == "grohon_shobdo") {
                std::string s;
                std::getline(std::cin >> std::ws, s);
                return makeString(s);
            }
            if (n->value == "grohon_shonkhya") {
                double d = 0;
                std::cin >> d;
                return makeNumber(d);
            }
            throw std::runtime_error("Unknown function call: " + n->value);
        }
        if (n->type == NodeType::BINARY_EXPRESSION && n->children.size() >= 2) {
            Value l = evalExpr(n->children[0]);
            Value r = evalExpr(n->children[1]);
            const std::string& op = n->value;
            if (op == "+") {
                if (l.type == Value::Type::STRING || r.type == Value::Type::STRING) {
                    return makeString(toString(l) + toString(r));
                }
                return makeNumber(toNumber(l) + toNumber(r));
            }
            if (op == "-") return makeNumber(toNumber(l) - toNumber(r));
            if (op == "*") return makeNumber(toNumber(l) * toNumber(r));
            if (op == "/") return makeNumber(toNumber(l) / toNumber(r));
            if (op == "%") return makeNumber(static_cast<int>(toNumber(l)) % static_cast<int>(toNumber(r)));
            if (op == "==") return makeBool(toString(l) == toString(r));
            if (op == "!=") return makeBool(toString(l) != toString(r));
            if (op == ">") return makeBool(toNumber(l) > toNumber(r));
            if (op == "<") return makeBool(toNumber(l) < toNumber(r));
            if (op == ">=") return makeBool(toNumber(l) >= toNumber(r));
            if (op == "<=") return makeBool(toNumber(l) <= toNumber(r));
            throw std::runtime_error("Unsupported operator: " + op);
        }
        return makeNumber(0);
    }

    bool execBlock(const std::shared_ptr<ASTNode>& n) {
        if (!n) return false;
        for (const auto& c : n->children) {
            if (execStmt(c)) return true;
        }
        return false;
    }

    bool execIf(const std::shared_ptr<ASTNode>& n) {
        if (n->children.size() < 2) return false;
        if (toBool(evalExpr(n->children[0]))) return execBlock(n->children[1]);
        for (size_t i = 2; i < n->children.size(); ++i) {
            auto c = n->children[i];
            if (c->type == NodeType::IF_STATEMENT && c->children.size() >= 2) {
                if (toBool(evalExpr(c->children[0]))) return execBlock(c->children[1]);
            } else if (c->type == NodeType::BLOCK) {
                return execBlock(c);
            }
        }
        return false;
    }

    bool execStmt(const std::shared_ptr<ASTNode>& n) {
        if (!n) return false;
        switch (n->type) {
            case NodeType::VARIABLE_DECLARATION:
                vars[n->value] = evalExpr(n->children[0]);
                return false;
            case NodeType::ASSIGNMENT: {
                auto it = vars.find(n->value);
                if (it == vars.end()) throw std::runtime_error("Undefined variable: " + n->value);
                it->second = evalExpr(n->children[0]);
                return false;
            }
            case NodeType::PRINT_STATEMENT:
                std::cout << toString(evalExpr(n->children[0])) << "\n";
                return false;
            case NodeType::INPUT_STATEMENT: {
                auto it = vars.find(n->value);
                if (it == vars.end()) throw std::runtime_error("Undefined variable: " + n->value);
                if (it->second.type == Value::Type::NUMBER) {
                    double d = 0;
                    std::cin >> d;
                    it->second = makeNumber(d);
                } else {
                    std::string s;
                    std::getline(std::cin >> std::ws, s);
                    it->second = makeString(s);
                }
                return false;
            }
            case NodeType::IF_STATEMENT:
                return execIf(n);
            case NodeType::WHILE_LOOP:
                while (toBool(evalExpr(n->children[0]))) {
                    if (execBlock(n->children[1])) return true;
                }
                return false;
            case NodeType::FOR_LOOP:
                execStmt(n->children[0]);
                while (toBool(evalExpr(n->children[1]))) {
                    if (execBlock(n->children[3])) return true;
                    execStmt(n->children[2]);
                }
                return false;
            case NodeType::RETURN_STATEMENT:
                return true;
            default:
                return false;
        }
    }

public:
    void execute(const std::shared_ptr<ASTNode>& ast) {
        if (!ast) return;
        for (const auto& child : ast->children) {
            if (child && child->type == NodeType::MAIN_FUNCTION && !child->children.empty()) {
                execBlock(child->children[0]);
                return;
            }
        }
        throw std::runtime_error("No 'aromvho()' main function found");
    }
};

}  // namespace chetona

static void printUsage(const std::string& programName) {
    std::cout << "Chetona Interpreter (single-file)\n";
    std::cout << "Usage: " << programName << " <input.chetona> [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -t           Print tokens\n";
    std::cout << "  -h, --help   Show help\n";
}

static std::string readFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return "";
    }
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string inputFile;
    bool printTokens = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-t") {
            printTokens = true;
        } else if (!arg.empty() && arg[0] != '-') {
            inputFile = arg;
        } else {
            std::cerr << "Unknown option: " << arg << "\n";
            return 1;
        }
    }

    if (inputFile.empty()) {
        std::cerr << "Error: No input file specified\n";
        return 1;
    }

    std::string source = readFile(inputFile);
    if (source.empty()) return 1;

    try {
        chetona::Lexer lexer(source);
        auto tokens = lexer.tokenize();

        if (printTokens) {
            for (const auto& t : tokens) {
                std::cout << chetona::Lexer::tokenTypeToString(t.type)
                          << " [" << t.value << "]"
                          << " (line " << t.line << ", col " << t.column << ")\n";
            }
        }

        chetona::Parser parser(tokens);
        auto ast = parser.parse();

        chetona::Interpreter interpreter;
        interpreter.execute(ast);
    } catch (const chetona::ParserError& e) {
        std::cerr << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
