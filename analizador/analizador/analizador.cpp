#include <iostream>   // Para entrada y salida (cout, cin)
#include <string>     // Para usar std::string
#include <cctype>     // Para funciones como isalpha, isalnum, isspace
#include <stdexcept>  // Para manejar errores con excepciones

// ---------- TOKENS ----------

// Enumeración que define los tipos de tokens posibles
enum class TokenType {
    IDENT,   //"id"
    PLUS,    // +
    STAR,    // *
    LPAREN,  // (
    RPAREN,  // )
    END      // fin de la entrada
};

// Estructura que representa un token
struct Token {
    TokenType type;     // Tipo del token
    std::string lexeme; // Texto del token (ej: "id", "+")
};

// ---------- LEXER ----------

// Clase que convierte texto en tokens
class Lexer {
public:
    // Constructor que recibe la cadena de entrada
    Lexer(const std::string& input) : input(input), pos(0) {}

    // Función que obtiene el siguiente token
    Token nextToken() {
        skipWhitespace(); // Ignora espacios en blanco

        // Si ya llegamos al final del texto
        if (pos >= input.size())
            return { TokenType::END, "" }; // Retorna token de fin

        char c = input[pos]; // Toma el carácter actual

        // Si es una letra (posible identificador)
        if (std::isalpha(c)) {
            std::string word; // Para construir la palabra

            // Mientras sean letras o números
            while (pos < input.size() && std::isalnum(input[pos])) {
                word += input[pos++]; // Agrega carácter y avanza
            }

            // Solo se permite exactamente "id"
            if (word == "id")
                return { TokenType::IDENT, word }; // Token válido
            else
                throw std::runtime_error("Only 'id' is allowed as identifier"); // Error
        }

        pos++; // Avanza posición para símbolos

        // Detecta el tipo de símbolo
        switch (c) {
        case '+': return { TokenType::PLUS, "+" };     // Suma
        case '*': return { TokenType::STAR, "*" };     // Multiplicación
        case '(': return { TokenType::LPAREN, "(" };   // Paréntesis izquierdo
        case ')': return { TokenType::RPAREN, ")" };   // Paréntesis derecho
        default:
            throw std::runtime_error("Invalid character"); // Error si no reconoce
        }
    }

private:
    std::string input; // Texto de entrada
    size_t pos;        // Posición actual en el texto

    // Función para saltar espacios en blanco
    void skipWhitespace() {
        while (pos < input.size() && std::isspace(input[pos])) {
            pos++; // Avanza mientras haya espacios
        }
    }
};

// ---------- PARSER ----------

// Clase que valida la estructura de la expresión
class Parser {
public:
    // Constructor que recibe el lexer
    Parser(Lexer& lexer) : lexer(lexer), operatorFound(false) {
        advance(); // Carga el primer token
    }

    // Función principal de análisis
    void parse() {
        parseExpression(); // Inicia con la expresión

        // Verifica que haya al menos un operador
        if (!operatorFound)
            throw std::runtime_error("Expression must contain at least one operator (+ or *)");

        // Verifica que no haya texto extra
        if (current.type != TokenType::END)
            throw std::runtime_error("Unexpected extra input");
    }

private:
    Lexer& lexer;       // Referencia al lexer
    Token current;      // Token actual
    bool operatorFound; // Indica si se encontró un operador

    // Avanza al siguiente token
    void advance() {
        current = lexer.nextToken();
    }

    // Verifica que el token actual sea el esperado
    void expect(TokenType type) {
        if (current.type != type)
            throw std::runtime_error("Syntax error"); // Error si no coincide
        advance(); // Avanza al siguiente token
    }

    // E → T E'
    void parseExpression() {
        parseTerm();            // Procesa término
        parseExpressionPrime(); // Procesa resto de la expresión
    }

    // E' → + T E' | ε
    void parseExpressionPrime() {
        if (current.type == TokenType::PLUS) { // Si hay +
            operatorFound = true; // Marca que encontró operador
            advance();            // Avanza
            parseTerm();          // Procesa término
            parseExpressionPrime(); // Repite recursivamente
        }
    }

    // T → F T'
    void parseTerm() {
        parseFactor();      // Procesa factor
        parseTermPrime();   // Procesa multiplicaciones
    }

    // T' → * F T' | ε
    void parseTermPrime() {
        if (current.type == TokenType::STAR) { // Si hay *
            operatorFound = true; // Marca operador
            advance();            // Avanza
            parseFactor();        // Procesa factor
            parseTermPrime();     // Repite recursivamente
        }
    }

    // F → (E) | id
    void parseFactor() {
        if (current.type == TokenType::IDENT) { // Si es "id"
            advance(); // Consume el token
        }
        else if (current.type == TokenType::LPAREN) { // Si es (
            advance();           // Consume '('
            parseExpression();   // Procesa expresión interna
            expect(TokenType::RPAREN); // Espera ')'
        }
        else {
            throw std::runtime_error("Syntax error"); // Error si no coincide
        }
    }
};

// ---------- MAIN ----------

int main() {
    try {
        std::string input; // Variable para guardar la entrada

        std::cout << "Enter expression: "; // Mensaje al usuario
        std::getline(std::cin, input);     // Lee toda la línea

        Lexer lexer(input);   // Crea el lexer con la entrada
        Parser parser(lexer); // Crea el parser

        parser.parse(); // Analiza la expresión

        std::cout << "Valid expression.\n"; // Si todo sale bien
    }
    catch (const std::exception& e) { // Captura errores
        std::cout << "Invalid expression: " << e.what() << "\n"; // Muestra error
    }

    return 0; // Fin del programa
}