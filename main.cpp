#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Manual string comparison
bool stringEquals(string str1, string str2)
{
    if (str1.length() != str2.length())
    {
        return false;
    }
    for (int i = 0; i < str1.length(); i++)
    {
        if (str1[i] != str2[i])
        {
            return false;
        }
    }
    return true;
}

// Check if character is a letter
bool isLetter(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

// Check if character is a digit
bool isDigit(char ch)
{
    return ch >= '0' && ch <= '9';
}

// Check if character is whitespace
bool isWhitespace(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

// Check if string is a keyword
bool isKeyword(string token)
{
    string keywords[] =
    {
        "int", "float", "double", "char", "bool", "void", "long", "short",
        "if", "else", "while", "for", "do", "switch", "case", "default",
        "break", "continue", "return", "class", "struct", "public", "private",
        "protected", "static", "const", "sizeof", "typedef", "enum", "union",
        "namespace", "using", "template", "try", "catch", "throw", "new", "delete"
    };

    int numKeywords = 38;
    for (int i = 0; i < numKeywords; i++)
    {
        if (stringEquals(token, keywords[i]))
        {
            return true;
        }
    }
    return false;
}

// Check if character is an operator character
bool isOperatorChar(char ch)
{
    char operators[] = {'+', '-', '*', '/', '%', '=', '!', '<', '>', '&', '|', '^', '~'};
    for (int i = 0; i < 13; i++)
    {
        if (ch == operators[i])
        {
            return true;
        }
    }
    return false;
}

// Check if character is punctuation
bool isPunctuation(char ch)
{
    char puncts[] = {'(', ')', '{', '}', '[', ']', ';', ',', '.', ':', '?'};
    for (int i = 0; i < 11; i++)
    {
        if (ch == puncts[i])
        {
            return true;
        }
    }
    return false;
}

// Tokenize a single line
void tokenize(string line)
{
    int i = 0;
    int len = line.length();

    while (i < len)
    {
        // Skip whitespace
        if (isWhitespace(line[i]))
        {
            i++;
            continue;
        }

        // Check for identifiers or keywords
        if (isLetter(line[i]) || line[i] == '_')
        {
            string token = "";

            while (i < len && (isLetter(line[i]) || isDigit(line[i]) || line[i] == '_'))
            {
                token += line[i];
                i++;
            }

            if (isKeyword(token))
            {
                cout << "<Keyword> " << token << endl;
            }
            else
            {
                cout << "<Identifier> " << token << endl;
            }
        }
        // Check for numbers
        else if (isDigit(line[i]))
        {
            string token = "";

            while (i < len && (isDigit(line[i]) || line[i] == '.'))
            {
                token += line[i];
                i++;
            }

            cout << "<Literal> " << token << endl;
        }
        // Check for operators
        else if (isOperatorChar(line[i]))
        {
            string token = "";

            token += line[i];
            i++;

            // Check for two-character operators
            if (i < len && (line[i] == '=' || line[i] == line[i-1] ||
                            (line[i-1] == '<' && line[i] == '<') ||
                            (line[i-1] == '>' && line[i] == '>')))
            {
                token += line[i];
                i++;

                // Check for three-character operators like <<=, >>=
                if (i < len && line[i] == '=')
                {
                    token += line[i];
                    i++;
                }
            }

            cout << "<Operator> " << token << endl;
        }
        // Check for punctuation
        else if (isPunctuation(line[i]))
        {
            cout << "<Punctuation> " << line[i] << endl;
            i++;
        }
        // Skip unknown characters
        else
        {
            i++;
        }
    }
}

int main()
{
    string filename = "sample.txt";

    ifstream file(filename);

    if (!file)
    {
        cout << "Error: Could not open file " << filename << endl;
        return 1;
    }

    string line;
    while (getline(file, line))
    {
        tokenize(line);
    }

    file.close();
    return 0;
}
