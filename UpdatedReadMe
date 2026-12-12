# Morse Code Translator

## Problem Statement

The Morse Code Translator is an interactive C++ program that allows users to translate English text into Morse Code and Morse Code into English text. The program provides both a terminal-based menu and a graphical interface developed using raylib from Homebrew.

Users can visually see Morse Code transmissions through a flashing light or manually type Morse Code by pressing and holding the spacebar. The program also allows users to view, search, sort, and undo previous translations.

## Core Features

- English to Morse Code translation
- Morse Code to English translation
- Uppercase and lowercase letter support
- Numerical support (0–9)
- Visual Morse Code transmission
- Interactive spacebar input
- Graphical keyboard input
- Translation history
- Undo previous translations
- Search translation history
- Sort translation history
- Invalid input handling

## Data Structures

| Data Structure | Purpose                                                                                       |
| -------------- | --------------------------------------------------------------------------------------------- |
| Hash Table     | Translates English characters into Morse Code.                                                |
| Binary Tree    | Translates Morse Code into English characters.                                                |
| Linked List    | Stores previous translations.                                                                 |
| Stack          | Removes the most recent translation.                                                          |
| Queue          | Processes Morse Code flashing signals in sequential order.                                    |
| Graph          | Manages navigation between menu options.                                                      |
| Vector         | Temporarily stores translation history for sorting and represents the graph's adjacency list. |

## Build Instructions

### Requirements

- macOS
- C++17
- C++ compiler (g++)
- Homebrew
- raylib

### Install raylib

Using the terminal, enter:

```bash
brew install raylib
```

### Compile the Program

Navigate to the directory containing `morse.cpp` and enter:

```bash
g++ -std=c++17 morse.cpp -o morse -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib
```

### Run the Program

```bash
./morse
```

## Main Menu

1. Text to Morse Code
2. Morse Code to Text
3. Translation History
4. Undo Last Translation
5. Search Translation History
6. Sort Translation History
7. Interactive Morse Code Input
8. Exit

## Interactive Morse Code Translator

Select option 7 from the main menu to open the graphical interface. Users can switch between Morse to Text and Text to Morse by clicking the corresponding buttons.

### Morse to Text Controls

| Input                                   | Action                |
| --------------------------------------- | --------------------- |
| Quick spacebar press                    | Dot                   |
| Hold spacebar for 0.6 seconds or longer | Dash                  |
| B                                       | Letter break          |
| Tab                                     | Word space            |
| Enter                                   | Translate             |
| Backspace                               | Delete last character |
| Delete                                  | Clear translation     |
| Escape                                  | Return to main menu   |

### Text to Morse Controls

| Input     | Action                             |
| --------- | ---------------------------------- |
| Keyboard  | Enter letters, numbers, and spaces |
| Enter     | Translate and begin transmission   |
| Backspace | Delete last character              |
| Delete    | Clear translation                  |
| Escape    | Return to main menu                |

### Morse Code Transmission Timing

| Signal       | Duration    |
| ------------ | ----------- |
| Dot          | 0.4 seconds |
| Dash         | 1.2 seconds |
| Symbol break | 0.4 seconds |
| Letter break | 1.2 seconds |
| Word break   | 2.8 seconds |

## Known Limitations

- The program only supports English letters and numbers. It does not support punctuation or special characters.
- Translation history is only stored temporarily and is cleared when the program exits.
