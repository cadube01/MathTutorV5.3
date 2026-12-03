# Math Tutor V5

## Table of Contents
- [Summary](#summary)
- [Maintainer](#maintainer)
- [New Concepts Used](#new-concepts-used)
- [Console Output Examples](#console-output-examples)
  - [Correct Answer](#console-output-testing-for-correct-answer)
  - [Wrong Answer](#console-output-testing-for-wrong-answer)
  - [Incorrect Math Type](#console-output-testing-for-incorrect-math-type)
  - [Leveling Up](#console-output-testing-for-leveling-up)
  - [Leveling Down](#console-output-testing-for-leveling-down)
  - [Invalid Numeric Input](#console-output-testing-for-invalid-numeric-input)
  - [Invalid Yes/No Input](#console-output-testing-for-invalid-yesno-input)
  - [Summary Report](#console-output-testing-for-summary-report)

## Summary

This is a Silly Simple Math Tutor for young children.

Math Tutor V5:

- Displays the program header
- Tells a few jokes and fun math facts
- Gets the user's name and welcomes them to the game
- Displays random math questions
- Includes addition, subtraction, multiplication, and division
- Gets the user's answer
- Checks if the user's answer is correct
- Gives the user three attempts to answer each question
- 3 Correct = Level up and the user's potential number range increases by 10
- 3 Incorrect = Level down and the user's potential number range decreases by 10
- Uses a Yes/No system to ask the user to continue or quit
- Validates numeric and Yes/No input
- Stores all math questions in a 2D vector
- Records how many attempts the user takes for each question
- Displays a summary report when the user quits
- Shows the math level, question, and attempts for each question
- Calculates total questions, total correct, and total incorrect
- Calculates the average percentage of correct answers
- Divided the main program into smaller functions 
- Stored function prototypes in a header file 
- Stored function implementations in a separate source file 
- Added function level documentation 
- Improved code organization and readability
- Says goodbye to the user

## Maintainer

[@cadube01](https://github.com/cadube01) Candice Dube

## New Concepts Used
- Functions
- Function prototypes 
- Return types 
- Parameters and arguments 
- Pass by Reference 
- Global constants 
- Header files 
- Source files
- Function level documentation 


### Previous Concepts
- Enums
- Switch statements
- If-else statements
- Do-while loops
- For loops
- While loops
- Constant variables
- Random number generation
- Input validation

### Chapter 5 Concepts
- `#include <vector>` — allows the program to store questions
- `vector<vector<int>>` — creates a two-dimensional vector
- `vector<int>` — stores information about an individual math question
- `push_back()` — adds data to a vector
- `at()` — accesses specific values stored in the vector
- `size()` — finds the total number of stored questions
- `#include <iomanip>` — allows formatted console output
- `setw()` — organizes output into columns
- `left` and `right` — controls the alignment of output
- `static_cast<char>()` — converts the stored math symbol back into a character
- Integer arithmetic — calculates the average percentage of correct answers

### Chapter 6 Concepts
- Functions - divide the program into smaller, single-purpose sections
- Function prototypes - declare functions before they are called
- Function definitions - contain the code that performs a specific task
- Function calls - execute a specific function
- Parameters - allow functions to receive data
- Arguments - pass values into functions
- Return types - determine the type of data returned by a function
- `return` - ends a function and returns a value when required
- `void` - indicates that a function does not return a value
- Pass by value - passes a copy of a variable to a function
- Pass by reference (`&`) - allows a function to modify the original variable
- `const` reference - passes data without allowing it to be modified
- Global constants - allow multiple functions to access constant values
- Local variables - variables declared and used within a specific function
- `#include "math_tutor.h"` - provides access to function prototypes
- `#ifndef`, `#define`, and `#endif` - prevent the header file from being included multiple times
- Header files (`.h`) - store function prototypes
- Source files (`.cpp`) - store function implementations
- `exit(-1)` - terminates the program when an unexpected error occurs
- Function-level documentation - describes each function's purpose, parameters, and return values
- Modular programming - improves code organization, readability, testing, and maintenance

### Project Files
- File - Description
- `main.cpp` - Controls the main game loop and calls the functions. 
- `math_tutor.h` - Contains the function prototypes. 
- `math_tutor.cpp` - Contains the function implementations. 

### Functions
- Function - What it does
- `DisplayGameIntro()` | Displays the introduction and game instructions. |
- `GetUserName()` | Prompts the user for their name, welcomes them, and returns their name. |
- `GenerateRandomQuestion()` | Generates a random math question based on the current difficulty level and returns the question data as a vector. |
- `GetNumericValue()` | Validates numeric input and returns a valid number. |
- `GiveThreeAttempts()` | Gives the user up to three attempts to answer a question and records the result. |
- `CheckForLevelChange()` | Increases the difficulty after three correct answers or decreases it after three incorrect answers without going below level 1. |
- `AskToPlayAgain()` | Asks whether the user wants to continue playing and validates their response. |
- `DisplaySummaryReport()` | Displays all completed questions, difficulty levels, attempts, results, total correct and incorrect answers, and the percentage correct. |

## Console Output Examples

The following sections show testing for Math Tutor. The previous version's tests are included, along with the new summary report for Version 4.

### Console Output Testing for Correct Answer

<img width="372" height="343" alt="Screenshot 2026-11-04 151856" src="https://github.com/user-attachments/assets/acc2d9b7-f155-4400-8ee5-397b057a6d7d" />

### Console Output Testing for Wrong Answer

<img width="317" height="366" alt="Screenshot 2026-11-04 152301" src="https://github.com/user-attachments/assets/27d33e93-0701-4508-956f-a1fa61ef52cc" />

### Console Output Testing for Incorrect Math Type

<img width="310" height="264" alt="Screenshot 2026-11-04 152620" src="https://github.com/user-attachments/assets/385ab76d-4243-421a-aa8f-ec08e7adeb8c" />

### Console Output Testing for Leveling UP

<img width="337" height="536" alt="Screenshot 2026-11-04 152924" src="https://github.com/user-attachments/assets/1c06d5f2-9bba-4c6f-8886-694330982d1e" />

### Console Output Testing for Leveling DOWN

<img width="342" height="258" alt="Screenshot 2026-11-04 153603" src="https://github.com/user-attachments/assets/de422430-5801-4575-8406-301973668e30" />

### Console Output Testing for Invalid Numeric Input

<img width="298" height="183" alt="Screenshot 2026-11-04 153740" src="https://github.com/user-attachments/assets/596716b3-ee56-42e1-b902-393a09e0c591" />

### Console Output Testing for Invalid Yes/No Input

<img width="417" height="126" alt="Screenshot 2026-11-04 153900" src="https://github.com/user-attachments/assets/5c99ea4e-8ed2-44fd-a4a0-6e005d0a7261" />

### Console Output Testing for Summary Report

This is the new functionality added in Math Tutor V4. When the user quits the game, the program displays every math question, the level, the number of attempts, and the final results.

<img width="632" height="558" alt="Screenshot 2026-11-04 at 20 07 59" src="https://github.com/user-attachments/assets/cd4dd12e-c354-4650-bf4e-a3f80bfe3666" />

The report includes:
- Total Questions
- Total Correct
- Total Incorrect
- Average Correct

## Conclusion

Math Tutor V5 builds on the previous versions by adding a two-dimensional vector to store the user's math questions. The summary report allows the user to review their performance after finishing the game.
