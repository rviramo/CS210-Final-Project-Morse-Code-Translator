# Morse Code Translator

## Problem Statement

For my final project, I wanted to develop an interactive Morse code translator. This program allows users to translate English messages into Morse code, or vice versa. Additionally, my goal is to have users be able to use the space bar to enter Morse code. The dots would be quick presses, while the dashes would be holding the space bar.

As for my intended users, it is best for people who want to learn or practice Morse code with little to no experience. It can be extended further into an interactive learning program in the future.

## Core Features

- **English to Morse Code:** Allows users to translate English letters, words, and sentences into Morse code.
- **Morse Code to English:** Allows users to translate Morse code sequences into English.
- **Translation History:** Stores previous translations for reflective learning.
- **Interactive Menu:** Allows users to navigate through the different features of the program.
- **Undo Function:** Allows users to remove their most recent input (in progress).
- **Space Bar Functionality:** Allows users to enter Morse code through short and long presses of the space bar (in progress).

## Planned Data Structures

My program will include five data structures, each with its own intended purpose.

- **List:** Stores and displays previous translations, allowing users to review their translation history.
- **Stack:** Allows users to undo their most recent input by following a Last In, First Out (LIFO) structure.
- **Hash Table:** Stores English letters and their matching Morse code values for quick translation.
- **Binary Tree:** Translates Morse code into English letters by traversing left for every dot and right for every dash until it reaches the corresponding English letter.
- **Graph:** Manages program navigation by representing menu options as vertices and connecting them through edges.

## Build Instructions

- Standard C++17 libraries and compatible compiler.

**macOS**

Compile: `g++ -std=c++17 morse.cpp -o morse`

Select a number from the main menu to use the desired feature. When entering Morse code, separate letters with spaces and words with a forward slash such as " / ".

## Current Project Status

The program currently has three of the five planned data structures implemented. Users can translate English into Morse code, translate Morse code into English, and view their translation history.

| Data Structure | Status      |
| -------------- | ----------- |
| Hash Table     | Implemented |
| Binary Tree    | Implemented |
| List           | Implemented |
| Stack          | In Progress |
| Graph          | In Progress |

## Completed Work

- Developed an interactive main menu.
- Implemented the hash table, binary tree, and list.
- Implemented English to Morse code translation.
- Implemented Morse code to English translation.
- Implemented translation history.
- Implemented lowercase to uppercase conversion.
- Implemented basic error handling.

## Remaining Work

- Implement the stack for undoing previous inputs.
- Implement the graph for menu navigation.
- Implement space bar functionality for entering dots and dashes.
- Develop a separate interactive window.
- Conduct further testing.

## Known Issues and Limitations

- The program currently only supports English letters and spaces.
- Numbers and punctuation are not supported in program.
- Invalid characters and Morse code sequences return a question mark.
- Users must manually enter dots and dashes for Morse code.
