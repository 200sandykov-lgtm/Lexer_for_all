#pragma once 
#include <string>
#include <vector>

using namespace std;


enum class TokenType 
{
    Identifier,
    Keyword,
    Number,
    String,
    Operator,
    Punctuation,
    EndOfFile
};

class Token 
{
    public:
        TokenType type;
        string value;

        Token(TokenType t, const string& v) : type(t), value(v) 
        {}
        string typeToString(TokenType type)
        {}

};


class Lexer 
{
    public:
        vector<Token> input ();
        void evaluateExpression();
        void printTokens(const vector<Token>& tokens);
};