
#include <iostream>
#include <string>
#include <unordered_map>
#include <list>
#include <cctype>
#include <sstream>

using namespace std;

//=================== Hash Table ===========================
// English to Morse Code
unordered_map<char, string> morseCode = 
{
    {'A', ".-"},    {'B', "-..."},    {'C', "-.-."},    {'D', "-.."},
    {'E', "."},     {'F', "..-."},    {'G', "--."},     {'H', "...."},
    {'I', ".."},    {'J', ".---"},    {'K', "-.-"},     {'L', ".-.."},
    {'M', "--"},    {'N', "-."},      {'O', "---"},     {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},     {'S', "..."},     {'T', "-"},
    {'U', "..-"},   {'V', "...-"},    {'W', ".--"},     {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."}
};

// Translates English into Morse code
string englishToMorse(string input) 
{
    string result = "";

    for (int i = 0; i < input.length(); i++)
    {
        char letter = input[i];
        letter = toupper(static_cast<unsigned char>(letter));

        if (letter == ' ') 
        {
            result += "/ ";
        }
        else if (morseCode.count(letter) > 0) 
        {
            result += morseCode[letter] + " ";
        }
        else 
        {
            result += "? ";
        }
    }

    return result;
}

//===================== Binary Tree ========================

struct Node
{
    char letter;
    Node* left;
    Node* right;

    Node (char value)
    {
        letter = value;
        left = nullptr;
        right = nullptr;
    }
};

//Puts an English letter into the tree
void insertNode(Node* root, char letter, string code)
{
    Node* current = root;

    for (int i = 0; i < code.length(); i++)
    {
        if (code[i] == '.')
        {
            if (current->left == nullptr)
            {
                current->left = new Node (' ');
            }
            current = current->left;
        }
        else if (code[i] == '-')
        {
            if (current->right == nullptr)
            {
                current->right = new Node(' ');
            }
            current = current->right;
        }
    }
    current->letter = letter;
}

//Builds tree usin hash table
void buildTree(Node* root)
{
    for (char letter = 'A'; letter <= 'Z'; letter++)
    {
        insertNode(root, letter, morseCode[letter]);
    }
}

//Translates Morse Code sequence
char decodeLetter(Node* root, string code)
{
    Node* current = root;

    for (int i = 0; i < code.length(); i++)
    {
        if (code[i] == '.')
        {
            current = current->left;
        }
        else if (code[i] == '-')
        {
            current = current->right;
        }
        else
        {
            return '?';
        }

        if (current == nullptr)
        {
            return '?';
        }
    }

    if (current->letter == ' ')
    {
        return '?';
    }
    return current->letter;
}

//Translates Morse Code to English
string morseToEnglish(Node* root, string input)
{
    stringstream text(input);
    string code;
    string result = "";

    while (text >> code)
    {
        if (code == "/")
        {
            result += " ";
        }
        else
        {
            result += decodeLetter(root, code);
        }
    }
    return result;
}

//Deletes binary tree
void deleteTree(Node* root)
{
    if (root == nullptr)
    {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

//======================= List =============================
// Stores translation history
list<string> history;

// Adds to translation history
void addHistory(string input, string result)
{
    history.push_back(input + " -> " + result);
}

// Displays previous translations
void displayHistory()
{
    if (history.empty())
    {
        cout << "No previous translations." << endl;
    }
    else
    {
        cout << "\nTranslation History:" << endl;

        int number = 1;

        for (auto i = history.begin(); i != history.end(); i++)
        {
            cout << number << ": " << *i << endl;
            number++;
        }
    }
}

//Displays Main Menu
void displayMenu() 
{
    cout << "\nMorse Code Translator" << endl;
    cout << "Please enter a number from the following choices." << endl;
    cout << "1: English to Morse Code" << endl;
    cout << "2: Morse Code to English" << endl;
    cout << "3: Translation History" << endl;
    cout << "4: Exit" << endl;
    cout << "Select a number: ";
}

int main()
{
    Node* root = new Node(' ');
    buildTree(root);

    string choice;
    string input;
    string result;

    do
    {
        displayMenu();

        if (!getline(cin, choice))
        {
            break;
        }

        if (choice == "1")
        {
            cout << "Enter English text: ";
            getline(cin, input);

            result = englishToMorse(input);

            cout << "Morse Code: " << result << endl;

            addHistory(input, result);
        }
        else if (choice == "2")
        {
            cout << "Separate letters with spaces and words with /." << endl;
            cout << "Enter Morse Code: ";
            getline(cin, input);

            result = morseToEnglish(root, input);

            cout << "English: " << result << endl;

            addHistory(input, result);
        }
        else if (choice == "3")
        {
            displayHistory();
        }
        else if (choice == "4")
        {
            cout << "Exiting program..." << endl;
        }
        else
        {
            cout << "Invalid number choice." << endl;
        }

    } while (choice != "4");

    deleteTree(root);

    return 0;
}