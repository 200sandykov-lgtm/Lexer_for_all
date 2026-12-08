#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <map>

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
    {
        switch (type)
        {
            case TokenType::String :
                return "STRING";

            case TokenType::Number:
                return "NUMBER";

            case TokenType::Operator:
                return "OPERATOR";

            default:
                return "UNKNOWN";
        }
    }
};

int main ()
{
    string s;
    getline(cin, s);
    string storage;

    vector<Token> tokens;
    vector<vector<Token>> tokenList;

    for (char c : s) 
    {
        if (isalpha(c))
        {
            storage += c;
            tokens.emplace_back(TokenType::String, storage);   
            storage.clear();  
        }

        if (isdigit(c))
        {
            storage += c;
            tokens.emplace_back(TokenType::Number, storage);
            storage.clear();
        }
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '^')
        {
            storage += c;
            tokens.emplace_back(TokenType::Operator, storage);
            storage.clear();
        }
    }
    
    for (int i = 0; i < tokens.size(); i++)
    { 
        int x = 1;
        cout << x << ":" << tokens[i].typeToString(tokens[i].type) << endl;
        x++;
    }
    
    return 0;   
}