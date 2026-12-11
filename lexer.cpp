#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <map>
#include <cmath>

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

class Lexer
{
    private:
    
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
    public:
        void evaluateExpression()
        {
            vector<Token> tokens = input();
        
            vector<double> numbers;
            vector<string> operators;
        
            string number_value;
        
            map<string, int> priority = 
            {
                {"+", 1},
                {"-", 1},
                {"*", 2},
                {"/", 2},
                {"^", 3}
            };
        
            for (const auto& token : tokens)
            {
                if (token.type == TokenType::Number)
                {
                    number_value += token.value;
                }
                else if (token.type == TokenType::Operator)
                {
                    if (number_value.empty() ||
                        priority.count(token.value) == 0)
                    {
                        cout << "Invalid expression!" << endl;
                        return;
                    }
                
                    numbers.push_back(stod(number_value));
                    operators.push_back(token.value);
                
                    number_value.clear();
                }
                else
                {
                    cout << "Invalid token!" << endl;
                    return;
                }
            }
        
            if (number_value.empty())
            {
                cout << "Invalid expression!" << endl;
                return;
            }
        
            numbers.push_back(stod(number_value));
        
            while (!operators.empty())
            {
                int index = 0;
            
                for (int i = 1; i < operators.size(); i++)
                {
                    if (priority[operators[i]] > priority[operators[index]] ||
                        (operators[i] == "^" && operators[index] == "^"))
                    {
                        index = i;
                    }
                }
            
                double number1 = numbers[index];
                double number2 = numbers[index + 1];
                double result = 0;
            
                string op = operators[index];
            
                if (op == "+")
                {
                    result = number1 + number2;
                }
                else if (op == "-")
                {
                    result = number1 - number2;
                }
                else if (op == "*")
                {
                    result = number1 * number2;
                }
                else if (op == "/")
                {
                    if (number2 == 0)
                    {
                        cout << "Division by zero!" << endl;
                        return;
                    }
                
                    result = number1 / number2;
                }
                else if (op == "^")
                {
                    result = pow(number1, number2);
                }
            
                numbers[index] = result;
            
                numbers.erase(numbers.begin() + index + 1);
                operators.erase(operators.begin() + index);
            }
        
            cout << "result=" << numbers[0] << endl;
        }

        
};



int main()
{
    Lexer lexer;
    lexer.evaluateExpression(); 
    
    
    return 0;
}