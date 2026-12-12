//Ruben Viramontes CS21O Final Project
#include "raylib.h"
#include <iostream>
#include <cctype>
#include <list>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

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
    {'Y', "-.--"},  {'Z', "--.."},    {'0', "-----"},   {'1', ".----"},
    {'2', "..---"}, {'3', "...--"},   {'4', "....-"},   {'5', "....."},
    {'6', "-...."}, {'7', "--..."},   {'8', "---.."},   {'9', "----."}
};

// Translates text into Morse Code
string textToMorse(string input)
{
    string result = "";

    if (input.empty())
    {
        return "Invalid, try again.";
    }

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
            return "Invalid, try again.";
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

    for (char number = '0'; number <= '9'; number++)
    {
        insertNode(root, number, morseCode[number]);
    }
}

// Decodes a Morse Code character
char decodeCharacter(Node* root, string code)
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
            return '\0';
        }

        if (current == nullptr)
        {
            return '\0';
        }
    }

    if (current->letter == ' ')
    {
        return '\0';
    }

    return current->letter;
}

// Translates Morse Code to text
string morseToText(Node* root, string input)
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
            char character = decodeCharacter(root, code);

            if (character == '\0')
            {
                return "Invalid, try again.";
            }

            result += character;
        }
    }

    if (result.empty())
    {
        return "Invalid, try again.";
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

//======================= Stack ============================
stack<string> undoStack;

// Adds to translation history
void addHistory(string input, string result)
{
    string translation = input + " -> " + result;

    history.push_back(translation);
    undoStack.push(translation);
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

//==================== Linear Search =======================
// Searches previous translations
void searchHistory()
{
    string search;
    bool found = false;

    cout << "Enter text or Morse Code to search: ";
    getline(cin, search);

    if (search.empty())
    {
        cout << "Invalid, try again." << endl;
        return;
    }

    // Converts search input to uppercase
    for (int i = 0; i < search.length(); i++)
    {
        search[i] = toupper(static_cast<unsigned char>(search[i]));
    }

    cout << "\nSearch Results:" << endl;

    for (auto i = history.begin(); i != history.end(); i++)
    {
        string entry = *i;

        // Converts history entry to uppercase
        for (int j = 0; j < entry.length(); j++)
        {
            entry[j] = toupper(static_cast<unsigned char>(entry[j]));
        }

        if (entry.find(search) != string::npos)
        {
            cout << *i << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No matching translations found." << endl;
    }
}

//==================== Insertion Sort ======================
// Sorts translation history
void sortHistory()
{
    if (history.empty())
    {
        cout << "No previous translations." << endl;
        return;
    }

    vector<string> sortedHistory(history.begin(), history.end());

    for (int i = 1; i < sortedHistory.size(); i++)
    {
        string key = sortedHistory[i];
        int j = i - 1;

        while (j >= 0 && sortedHistory[j] > key)
        {
            sortedHistory[j + 1] = sortedHistory[j];
            j--;
        }

        sortedHistory[j + 1] = key;
    }

    cout << "\nSorted Translation History:" << endl;

    for (int i = 0; i < sortedHistory.size(); i++)
    {
        cout << i + 1 << ": " << sortedHistory[i] << endl;
    }
}

// Undoes the most recent translation
void undoTranslation()
{
    if (undoStack.empty())
    {
        cout << "No translations to undo." << endl;
    }
    else
    {
        cout << "Removed: " << undoStack.top() << endl;

        undoStack.pop();
        history.pop_back();
    }
}

//======================= Queue ============================
// Displays Morse Code transmission
void playMorse(string input, string morse)
{
    SetTraceLogLevel(LOG_WARNING);

    InitWindow(600, 400, "Morse Code Translator");

    Color navyBlue = {31, 41, 55, 255};

    queue<float> sequence;

    // Adds Morse Code timing to the queue
    for (int i = 0; i < morse.length(); i++)
    {
        if (morse[i] == '.')
        {
            sequence.push(0.4f);
        }
        else if (morse[i] == '-')
        {
            sequence.push(1.2f);
        }
        else if (morse[i] == '/')
        {
            sequence.push(-2.8f);
        }
        else if (morse[i] == ' ')
        {
            if (i > 0 && i + 1 < morse.length())
            {
                if (morse[i - 1] != '/' && morse[i + 1] != '/')
                {
                    sequence.push(-1.2f);
                }
            }
        }

        // Adds a break between dots and dashes
        if (i + 1 < morse.length())
        {
            if (morse[i] == '.' || morse[i] == '-')
            {
                if (morse[i + 1] == '.' || morse[i + 1] == '-')
                {
                    sequence.push(-0.4f);
                }
            }
        }
    }

    bool lightOn = false;
    float duration = 0;
    float timer = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        timer += GetFrameTime();

        // Processes the next signal in the queue
        if (timer >= duration)
        {
            if (!sequence.empty())
            {
                float signal = sequence.front();
                sequence.pop();

                lightOn = signal > 0;

                if (signal < 0)
                {
                    duration = -signal;
                }
                else
                {
                    duration = signal;
                }

                timer = 0;
            }
            else
            {
                lightOn = false;
            }
        }

        BeginDrawing();

        ClearBackground(navyBlue);

        DrawText("Morse Code Translator",
                 (600 - MeasureText("Morse Code Translator", 30)) / 2,
                 40, 30, WHITE);

        DrawText(input.c_str(),
                 (600 - MeasureText(input.c_str(), 24)) / 2,
                 100, 24, WHITE);

        DrawText(morse.c_str(),
                 (600 - MeasureText(morse.c_str(), 24)) / 2,
                 140, 24, WHITE);

        if (lightOn)
        {
            DrawCircle(300, 230, 55, WHITE);
        }
        else
        {
            DrawCircle(300, 230, 55, DARKGRAY);
        }

        if (sequence.empty() && timer >= duration)
        {
            DrawText("Transmission Complete",
                     (600 - MeasureText("Transmission Complete", 22)) / 2,
                     310, 22, WHITE);
        }
        else
        {
            DrawText("Transmitting",
                     (600 - MeasureText("Transmitting", 22)) / 2,
                     310, 22, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
}

//================ Interactive Morse Code ==================
// Interactive translator for both text and Morse Code
void interactiveMorse(Node* root)
{
    SetTraceLogLevel(LOG_WARNING);

    InitWindow(600, 500, "INTERACTIVE MORSE CODE TRANSLATOR");

    Color navyBlue = {31, 41, 55, 255};
    Color selected = {71, 85, 105, 255};
    Color unselected = {51, 65, 85, 255};

    Rectangle morseButton = {40, 65, 255, 40};
    Rectangle textButton = {305, 65, 255, 40};

    string input = "";
    string result = "";
    string status = "";

    int mode = 1;

    double startTime = 0;
    double pressDuration = 0;

    queue<float> sequence;

    bool lightOn = false;
    bool transmitting = false;

    float duration = 0;
    float timer = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Switches between translation modes
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(GetMousePosition(), morseButton))
            {
                mode = 1;
            }
            else if (CheckCollisionPointRec(GetMousePosition(), textButton))
            {
                mode = 2;
            }

            if (CheckCollisionPointRec(GetMousePosition(), morseButton) ||
                CheckCollisionPointRec(GetMousePosition(), textButton))
            {
                input = "";
                result = "";
                status = "";

                while (!sequence.empty())
                {
                    sequence.pop();
                }

                lightOn = false;
                transmitting = false;
                timer = 0;
                duration = 0;
            }
        }

        //================ Morse Code to Text ================

        if (mode == 1)
        {
            // Records when the spacebar is pressed
            if (IsKeyPressed(KEY_SPACE))
            {
                startTime = GetTime();
                status = "";
            }

            // Determines whether the input is a dot or dash
            if (IsKeyReleased(KEY_SPACE))
            {
                pressDuration = GetTime() - startTime;

                if (pressDuration < 0.6)
                {
                    input += ".";
                }
                else
                {
                    input += "-";
                }
            }

            // Adds a letter break
            if (IsKeyPressed(KEY_B))
            {
                if (!input.empty() && input.back() != ' ')
                {
                    input += " ";
                }
            }

            // Adds a word break
            if (IsKeyPressed(KEY_TAB))
            {
                if (!input.empty())
                {
                    if (input.back() == ' ')
                    {
                        input.pop_back();
                    }

                    if (!input.empty() && input.back() != '/')
                    {
                        input += " / ";
                    }
                }
            }

            lightOn = IsKeyDown(KEY_SPACE);
        }

        //================ Text to Morse Code ================

        else if (mode == 2)
        {
            // Reads normal keyboard input
            int character = GetCharPressed();

            while (character > 0)
            {
                if (!transmitting)
                {
                    if ((character >= 'A' && character <= 'Z') ||
                        (character >= 'a' && character <= 'z') ||
                        (character >= '0' && character <= '9') ||
                        character == ' ')
                    {
                        input += static_cast<char>(character);
                        status = "";
                    }
                }

                character = GetCharPressed();
            }
        }

        // Removes the last character
        if (IsKeyPressed(KEY_BACKSPACE) && !transmitting)
        {
            if (!input.empty())
            {
                input.pop_back();
                status = "";
            }
        }

        //================ Translation =======================

        if (IsKeyPressed(KEY_ENTER) && !transmitting)
        {
            if (mode == 1)
            {
                result = morseToText(root, input);
            }
            else
            {
                result = textToMorse(input);
            }

            if (result == "Invalid, try again.")
            {
                status = "INVALID, TRY AGAIN.";
                result = "";
            }
            else
            {
                addHistory(input, result);
                status = "TRANSLATION COMPLETE";

                // Adds flashing signals to the queue
                if (mode == 2)
                {
                    for (int i = 0; i < result.length(); i++)
                    {
                        if (result[i] == '.')
                        {
                            sequence.push(0.4f);
                        }
                        else if (result[i] == '-')
                        {
                            sequence.push(1.2f);
                        }
                        else if (result[i] == '/')
                        {
                            sequence.push(-2.8f);
                        }
                        else if (result[i] == ' ')
                        {
                            if (i > 0 && i + 1 < result.length())
                            {
                                if (result[i - 1] != '/' &&
                                    result[i + 1] != '/')
                                {
                                    sequence.push(-1.2f);
                                }
                            }
                        }

                        // Adds a break between dots and dashes
                        if (i + 1 < result.length())
                        {
                            if (result[i] == '.' || result[i] == '-')
                            {
                                if (result[i + 1] == '.' ||
                                    result[i + 1] == '-')
                                {
                                    sequence.push(-0.4f);
                                }
                            }
                        }
                    }

                    transmitting = true;
                    timer = 0;
                    duration = 0;
                    status = "TRANSMITTING";
                }
            }
        }

        //================ Queue Transmission ================

        if (transmitting)
        {
            timer += GetFrameTime();

            if (timer >= duration)
            {
                if (!sequence.empty())
                {
                    float signal = sequence.front();
                    sequence.pop();

                    lightOn = signal > 0;

                    if (signal < 0)
                    {
                        duration = -signal;
                    }
                    else
                    {
                        duration = signal;
                    }

                    timer = 0;
                }
                else
                {
                    lightOn = false;
                    transmitting = false;
                    status = "TRANSMISSION COMPLETE";
                }
            }
        }

        // Clears the current translation
        if (IsKeyPressed(KEY_DELETE) && !transmitting)
        {
            input = "";
            result = "";
            status = "";
        }

        //================ Graphical Window ==================

        BeginDrawing();

        ClearBackground(navyBlue);

        // Displays the title
        DrawText("INTERACTIVE MORSE CODE TRANSLATOR",
                 (600 - MeasureText("INTERACTIVE MORSE CODE TRANSLATOR", 24)) / 2,
                 20, 24, WHITE);

        // Displays the mode buttons
        if (mode == 1)
        {
            DrawRectangleRec(morseButton, selected);
            DrawRectangleRec(textButton, unselected);
        }
        else
        {
            DrawRectangleRec(morseButton, unselected);
            DrawRectangleRec(textButton, selected);
        }

        DrawText("MORSE TO TEXT",
                 40 + (255 - MeasureText("MORSE TO TEXT", 20)) / 2,
                 77, 20, WHITE);

        DrawText("TEXT TO MORSE",
                 305 + (255 - MeasureText("TEXT TO MORSE", 20)) / 2,
                 77, 20, WHITE);

        // Displays the input
        DrawText(input.c_str(),
                 (600 - MeasureText(input.c_str(), 26)) / 2,
                 135, 26, WHITE);

        // Displays the flashing light
        if (lightOn)
        {
            DrawCircle(300, 235, 55, WHITE);
        }
        else
        {
            DrawCircle(300, 235, 55, DARKGRAY);
        }

        // Displays the translation
        DrawText(result.c_str(),
                 (600 - MeasureText(result.c_str(), 26)) / 2,
                 305, 26, WHITE);

        // Displays the translation status
        DrawText(status.c_str(),
                 (600 - MeasureText(status.c_str(), 18)) / 2,
                 345, 18, WHITE);

        // Separates the translator from the controls
        DrawLine(40, 382, 560, 382, selected);

        //================ Controls ==========================

        // First row
        if (mode == 1)
        {
            DrawText("SPACEBAR: DOT/DASH",
                     110 - MeasureText("SPACEBAR: DOT/DASH", 16) / 2,
                     400, 16, WHITE);

            DrawText("|",
                     210 - MeasureText("|", 16) / 2,
                     400, 16, WHITE);

            DrawText("B: BREAK",
                     300 - MeasureText("B: BREAK", 16) / 2,
                     400, 16, WHITE);

            DrawText("|",
                     390 - MeasureText("|", 16) / 2,
                     400, 16, WHITE);

            DrawText("TAB: WORD SPACE",
                     490 - MeasureText("TAB: WORD SPACE", 16) / 2,
                     400, 16, WHITE);
        }
        else
        {
            DrawText("TYPE LETTERS AND NUMBERS",
                     (600 - MeasureText("TYPE LETTERS AND NUMBERS", 16)) / 2,
                     400, 16, WHITE);
        }

        // Second row
        DrawText("ENTER: TRANSLATE",
                 155 - MeasureText("ENTER: TRANSLATE", 16) / 2,
                 432, 16, WHITE);

        DrawText("|",
                 300 - MeasureText("|", 16) / 2,
                 432, 16, WHITE);

        DrawText("BACKSPACE: DELETE",
                 445 - MeasureText("BACKSPACE: DELETE", 16) / 2,
                 432, 16, WHITE);

        // Third row
        DrawText("DELETE: CLEAR",
                 155 - MeasureText("DELETE: CLEAR", 16) / 2,
                 464, 16, WHITE);

        DrawText("|",
                 300 - MeasureText("|", 16) / 2,
                 464, 16, WHITE);

        DrawText("ESC: RETURN TO MENU",
                 445 - MeasureText("ESC: RETURN TO MENU", 16) / 2,
                 464, 16, WHITE);

        EndDrawing();
    }

    CloseWindow();
}

//======================= Graph ============================
// Adjacency list for menu navigation
vector<vector<int>> menuGraph =
{
    {1, 2, 3, 4, 5, 6, 7, 8},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {}
};

// Checks if navigation between vertices is valid
bool validNavigation(int current, int next)
{
    for (int i = 0; i < menuGraph[current].size(); i++)
    {
        if (menuGraph[current][i] == next)
        {
            return true;
        }
    }

    return false;
}

// Displays Main Menu
void displayMenu()
{
    cout << "\nMorse Code Translator" << endl;
    cout << "Please enter a number from the following choices." << endl;
    cout << "1: Text to Morse Code" << endl;
    cout << "2: Morse Code to Text" << endl;
    cout << "3: Translation History" << endl;
    cout << "4: Undo Last Translation" << endl;
    cout << "5: Search Translation History" << endl;
    cout << "6: Sort Translation History" << endl;
    cout << "7: Interactive Morse Code Input" << endl;
    cout << "8: Exit" << endl;
    cout << "Select a number: ";
}

int main()
{
    Node* root = new Node(' ');
    buildTree(root);

    string choice;
    string input;
    string result;

    int current = 0;
    int next;

    do
    {
        displayMenu();

        if (!getline(cin, choice))
        {
            break;
        }

        if (choice.length() != 1 || !isdigit(static_cast<unsigned char>(choice[0])))
        {
            cout << "Invalid, try again." << endl;
            continue;
        }

        next = choice[0] - '0';

        if (!validNavigation(current, next))
        {
            cout << "Invalid, try again." << endl;
            continue;
        }

        current = next;

        if (current == 1)
        {
            do
            {
                cout << "Enter text: ";

                if (!getline(cin, input))
                {
                    break;
                }

                result = textToMorse(input);

                if (result == "Invalid, try again.")
                {
                    cout << result << endl;
                }
                else
                {
                    cout << "Morse Code: " << result << endl;
                    addHistory(input, result);
                    playMorse(input, result);
                }

            } while (result == "Invalid, try again.");
        }
        else if (current == 2)
        {
            cout << "Separate letters with spaces and words with /." << endl;

            do
            {
                cout << "Enter Morse Code: ";

                if (!getline(cin, input))
                {
                    break;
                }

                result = morseToText(root, input);

                if (result == "Invalid, try again.")
                {
                    cout << result << endl;
                }
                else
                {
                    cout << "Text: " << result << endl;
                    addHistory(input, result);
                }

            } while (result == "Invalid, try again.");
        }
        else if (current == 3)
        {
            displayHistory();
        }
        else if (current == 4)
        {
            undoTranslation();
        }
        else if (current == 5)
        {
            searchHistory();
        }
        else if (current == 6)
        {
            sortHistory();
        }
        else if (current == 7)
        {
            interactiveMorse(root);
        }
        else if (current == 8)
        {
            cout << "Exiting program..." << endl;
            break;
        }

        if (validNavigation(current, 0))
        {
            current = 0;
        }

    } while (current != 8);

    deleteTree(root);

    return 0;
}