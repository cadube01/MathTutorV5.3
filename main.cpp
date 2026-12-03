/*
Program Header
----------------------
Program Name: MathTutorV5
Programmers: Candice Dube
Date: 11.13.2026
GitHub Repo:https://github.com/cadube01/MathTutorV5.3.git
Description: This is a Silly Simple Math Tutor for young children.
Math Tutor V5:
Display the program header
Tells a few jokes
Gets the user's name and welcomes to the user to the game
Displays a random math question
Gets the user's answer
Checks if the user's answer is correct
3 Correct = Level up and the User's potential #'s range increases by 10
3 Incorrect = Level down and the User's potential # range decreases by 10
User has three attempts
Says goodbye to the user
NEW CONCEPTS USED
enums
Switch and if-else
do-while loop
for and while loops
constant variables for range change/attempts


*/
#include <iostream> // For cin and cout
#include <string> // for User's name
#include <vector>
#include <cstdlib>
#include <ctime>

#include "math_tutor.h" // all the prototypes for the math tutor functions

using namespace std;


int main() {
    srand(time(0));

    string userName = "?"; //user's name
    string userInput = "?"; // used for yes/no prompt

    // Adding new variables for new User outcomes
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;
    int levelRange = 10;


    int corrAnswer = 0; //correct answer
    int tempNumb = 0; //uses to swap two values

    // Store all math allQuestions for the summary report
    vector<vector<int> > allQuestions;

    DisplayGameIntro();
    userName = GetUserName();

    do {
        //keep asking math questions until user wants to quit

        vector<int> currentQuestions = GenerateRandomQuestions(mathLevel);

        bool isCorrect = GiveThreeAttempts(userName, currentQuestions);

        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        //Save completed question into the 2D vector
        allQuestions.push_back(currentQuestions);

        // Leveling Logic
        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);

        // clear input buffer before using getline again
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        userInput = AskToPlayAgain();
    } while
    (userInput
     ==
     "yes"
     ||
     userInput
     ==
     "y"
    );

    DisplaySummaryReport(allQuestions);

    //end of program message
    cout
            <<
            endl;
    cout
            <<
            "Thank you for choosing MathTutor!"
            <<
            endl;
    return
            0;
} //end of main
