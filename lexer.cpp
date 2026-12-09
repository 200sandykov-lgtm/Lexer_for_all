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


vector<Token> input ()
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
    return tokens;
}


<<<<<<< HEAD
int main ()
{
    vector<Token> tokens = input();
    string number_value;
    string number_value2;
    bool operator_found = false;
    for (const auto& it : tokens) 
    {
        if (it.type == TokenType::Operator) 
        {
            if (it.value == "+") 
            {
                for (const auto& token : tokens) 
                {
                    if (token.type == TokenType::Operator) 
                    {
                        break;
                    }
                    if (token.type == TokenType::Number)
                    {
                        number_value += token.value;
                    }
                }

                for (const auto& token : tokens) 
                {
                    if (token.type == TokenType::Operator) 
                    {
                        operator_found = true;
                        continue;
                    }
                    if (operator_found && token.type == TokenType::Number) 
                    {
                        number_value2 += token.value;
                    }
                }
            }
        }
    }
    cout << "number1: " << number_value << endl << "number2: " << number_value2 << endl;
    return 0;   
=======
int main()
{
    vector<Token> tokens = input();

    string number_value;
    string number_value2;
    double result = 0;
    bool operator_found = false;

    for (const auto& it : tokens)
    {
        if (it.type == TokenType::Operator)
        {
            for (const auto& token : tokens)
            {
                if (token.type == TokenType::Operator)
                {
                    break;
                }

                if (token.type == TokenType::Number)
                {
                    number_value += token.value;
                }
            }

            for (const auto& token : tokens)
            {
                if (token.type == TokenType::Operator)
                {
                    operator_found = true;
                    continue;
                }

                if (operator_found && token.type == TokenType::Number)
                {
                    number_value2 += token.value;
                }
            }

            double number1 = stod(number_value);
            double number2 = stod(number_value2);

            if (it.value == "+")
            {
                result = number1 + number2;
            }
            else if (it.value == "-")
            {
                result = number1 - number2;
            }
            else if (it.value == "*")
            {
                result = number1 * number2;
            }
            else if (it.value == "/")
            {
                if (number2 == 0)
                {
                    cout << "Division by zero!";
                    return 1;
                }

                result = number1 / number2;
            }
            else if (it.value == "^")
            {
                result = pow(number1, number2);
            }

            break;
        }
    }

    cout << "result=" << result;

    return 0;
>>>>>>> 8fb0925 (just add more functional)
}