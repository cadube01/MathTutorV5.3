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
#include <cstdlib> // For random numbers
#include <ctime> // for time
#include <string> // for User's name
#include <vector>
#include <iomanip> // for setw

using namespace std;

void DisplayGameIntro();

string GetUserName();

int GetNumericValue();

string AskToPlayAgain();

int main() {
    string userInput = "";

    enum MathType {
        MT_ADD = 1,
        MT_SUBTRACT = 2,
        MT_MULTIPLY = 3,
        MT_DIVIDE = 4
    };

    srand(time(0));

    // declaring constants for level system
    const int MAX_ATTEMPTS = 3;
    const int LEVEL_RANGE_CHANGE = 10;

    string userName = "unknown";
    int leftNumber = 0;
    int rightNumber = 0;
    int userAnswer = 0;
    int correctAnswer = 0;

    // Adding new variables for new User outcomes
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;
    int currentRange = LEVEL_RANGE_CHANGE;


    MathType mathType = MT_ADD;
    char mathSymbol = '?';
    int corrAnswer = 0;
    int tempNumb = 0;

    // Store all math questions for the summary report
    vector<vector<int> > questions;

    DisplayGameIntro();

    userName = GetUserName();

    do {
        // 1. Generate numbers using the current level range
        leftNumber = rand() % currentRange + 1;
        rightNumber = rand() % currentRange + 1;

        mathType = static_cast<MathType>(rand() % 4 + 1);

        // 2. Switch for Operations
        switch (mathType) {
            // addition scenario below
            case MT_ADD:
                corrAnswer = leftNumber + rightNumber;
                mathSymbol = '+';
                break;
            // subtraction scenario below
            case MT_SUBTRACT:
                if (leftNumber < rightNumber) {
                    tempNumb = leftNumber;
                    leftNumber = rightNumber;
                    rightNumber = tempNumb;
                }
                corrAnswer = leftNumber - rightNumber;
                mathSymbol = '-';
                break;
            // multiplication scenario below
            case MT_MULTIPLY:
                corrAnswer = leftNumber * rightNumber;
                mathSymbol = '*';
                break;
            // division scenario below
            case MT_DIVIDE:
                corrAnswer = leftNumber;
                leftNumber *= rightNumber;
                mathSymbol = '/';
                break;
            // default block error test below
            default:
                cout << "Invalid question type: " << mathType << endl;
                cout << "Program ended with an error -1" << endl;
                cout << "Please report this error to Jacob and Tobi" << endl;
                return -1;
        } // end of switch

        // Store the information for this math question
        vector<int> row = {
            mathLevel,
            leftNumber,
            mathSymbol,
            rightNumber,
            corrAnswer,
        };

        //  for loop of 3 attempts to answer question correctly
        for (int i = 1; i <= MAX_ATTEMPTS; i++) {
            //prompt the user to answer a random math question & get the userAnswer
            cout << endl;
            cout << "[Level #" << mathLevel << "]";
            cout << " " << userName << " ," << " What is " << leftNumber << " " << mathSymbol << " " << rightNumber <<
                    " ? = ";

            userAnswer = GetNumericValue();

            //if userAnswer is correct then add to correct counter, display correct & break out
            //else tell the user incorrect & how many attempts left
            //if user has no more attempts, display correct answer
            if (userAnswer == corrAnswer) {
                cout << "Correct! The answer was " << corrAnswer << " :) " << endl;
                totalCorrect++;
                row.push_back(i); //store number of attempts
                row.push_back(1); //store 1 for correct

                break;
            } else {
                // logic for ATTEMPT change/count
                if (i == MAX_ATTEMPTS) {
                    cout << "Sorry, you are out of attempts!" << endl;
                    cout << "The correct answer is " << corrAnswer << "." << endl;
                    totalIncorrect++;
                    row.push_back(i);
                    row.push_back(0); //Store 0 for incorrect
                } else {
                    cout << "You have " << MAX_ATTEMPTS - i << " attempt(s) left." << endl;
                }
            }
        } // end of for loop

        //Save completed question into the 2D vector
        questions.push_back(row);

        // Leveling Logic
        if (totalCorrect >= 3) {
            mathLevel++;
            totalCorrect = 0;
            totalIncorrect = 0;
            currentRange += LEVEL_RANGE_CHANGE;
            cout << endl;
            cout << "Leveling you up to level " << mathLevel << "!" << endl;
            cout << "Numbers are now between 1 and " << currentRange << "." << endl;
        }

        // Brings down level if the TOTAL WRONG ATTEMPTS is more than or equal to three and math level is higher than one
        else if (totalIncorrect >= 3) {
            if (mathLevel > 1) {
                mathLevel--;
                currentRange -= LEVEL_RANGE_CHANGE;
                cout << endl;
                cout << "Leveling you down to level " << mathLevel << "... lock in." << endl;
                cout << "Numbers are now between 1 and " << currentRange << "." << endl;
                totalCorrect = 0;
                totalIncorrect = 0;
            }
        }
        // clear input buffer before using getline again
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        userInput = AskToPlayAgain();
    } while (userInput == "yes" || userInput == "y");

    //Summary Report
    cout << endl;
    cout << "=======================================" << endl;
    cout << "       Summary Report                 " << endl;
    cout << "=====================================" << endl;
    cout << " level  Question   Attempts" << endl;
    cout << "-------------------------" << endl;

    //Reset counters for the summary report
    totalCorrect = 0;
    totalIncorrect = 0;

    //Loop through all saved questions
    for (int i = 0; i < questions.size(); i++) {
        mathLevel = questions.at(i).at(0);
        leftNumber = questions.at(i).at(1);
        mathSymbol = static_cast<char>(questions.at(i).at(2));
        rightNumber = questions.at(i).at(3);
        corrAnswer = questions.at(i).at(4);
        int attempts = questions.at(i).at(5);
        int result = questions.at(i).at(6);

        //Display the question
        cout << setw(2) << right << mathLevel << "  "
                << setw(3) << right << leftNumber << "  "
                << mathSymbol << "  "
                << setw(3) << right << rightNumber << " = "
                << setw(4) << right << corrAnswer << "  ";

        //Display attempts & count results
        if (result == 1) {
            cout << attempts << endl;
            totalCorrect++;
        } else {
            cout << "Incorrect" << endl;
            totalIncorrect++;
        }
    }

    //Calculate total question
    int totalQuestions = questions.size();

    //Calculate average percentage
    int average = 0;

    if (totalQuestions > 0) {
        average = (totalCorrect * 100) / totalQuestions;
    }

    //Display summary totals
    cout << "---------------------------------------------------------" << endl;
    cout << "Total Questions: " << setw(5) << right << totalQuestions << endl;
    cout << "Total Correct: " << setw(5) << right << totalCorrect << endl;
    cout << "Total Incorrect: " << setw(5) << right << totalIncorrect << endl;
    cout << "Average Correct: " << setw(4) << right << average << "%" << endl;

    // End of program message
    cout << endl;
    cout << "Thank you for choosing MathTutor!" << endl;
    return 0;
} //end of main
/************************************************************************************************
 *Display the time, ascii art, & math jokes
 *Params: none
 *Return: void
 ***********************************************************************************************/

void DisplayGameIntro() {
    cout << R"(
                                                _..._       .-'''-.
                                .---.    .-'_..._''.   '   _    \
                  __.....__     |   |  .' .'      '.\/   /` '.   \  __  __   ___
      _     _ .-''         '.   |   | / .'          .   |     \  ' |  |/  `.'   `.
/\    \\   ///     .-''"'-.  `. |   |. '            |   '      |  '|   .-.  .-.   '
`\\  //\\ ///     /________\   \|   || |            \    \     / / |  |  |  |  |  |
  \`//  \'/ |                  ||   || |             `.   ` ..' /  |  |  |  |  |  |
   \|   |/  \    .-------------'|   |. '                '-...-'`   |  |  |  |  |  |
    '        \    '-.____...---.|   | \ '.          .              |  |  |  |  |  |
              `.             .' |   |  '. `._____.-'/              |__|  |__|  |__|
                `''-...... -'   '---'    `-.______ /
                                       .---..---. `
      __.....__                        |   ||   |
  .-''         '.                      |   ||   |
 /     .-''"'-.  `.                    |   ||   |
/     /________\   \             __    |   ||   |
|                  |          .:--.'.  |   ||   |
\    .-------------'         / |   \ | |   ||   |
 \    '-.____...---.         `" __ | | |   ||   |
  `.             .'           .'.''| | |   ||   |
    `''-...... -'            / /   | |_'---''---'
                             \ \._,\ '/
                              `--'  `"



                                                            )" << endl;

    cout << "   = = ========================================= = =" << endl;
    cout << "       Welcome to the Silly Simple Math Tutor V1" << endl;
    cout << "   = = ========================================= = =\n" << endl;

    cout << "\n";

    cout << "\n";

    cout << "= = ============================================================================ = =" << endl;

    // The following facts come from here: https://whizz.com/en-us/blog/20-cool-facts-about-math/
    cout << "Fun Facts!" << endl;

    cout << "The word hundreth comes from the old Norse term, hundrath, which roughly means 120!" << endl;

    cout << "Before math symbols, equations were written in words!" << endl;

    cout << "From 0 to 1000, the only number with the letter a in it is one thousand!" << endl;

    cout << "Every odd number has the letter E in it!" << endl;

    cout << "= = ============================================================================ = =" << endl;

    return;
} // end of DisplayGameIntro
/*************************************************************************************************************
 *Get the user's name, welcome the user, & return the user's name.
 *Params:none
 *************************************************************************************************************/

string GetUserName() {
    string userName = "?";

    // Asks User for their name
    cout << "What is your name? ";
    getline(cin, userName); //handle for spaces in a persons name
    cout << "Welcome " << userName << "to the Silly Simple Math Tutor !" << endl;

    return userName;
} //end of GetUserName

/*************************************************************************************************************
 *loop until the user inputs a numeric value & then return the value
 *Params:none
 *Return: the user's numeric input
 *************************************************************************************************************/

int GetNumericValue() {
    int userAnswer = 0;

    // Loop until the user enters numeric data
    while (!(cin >> userAnswer)) {
        cin.clear(); //clear the cin error flag
        //need to include the limits library to use numeric_limits
        cin.ignore(numeric_limits<streamsize>::max(),
                   '\n'); //ignore the max input up to '\n'
        cout << "Invalid input" << endl;
        cout << "Please enter a number: ";
    } // end of get userAnswer while loop

    return userAnswer;
} //end of getnumericvalue

/*************************************************************************************************************
 *loop until the user inputs y, yes, n, no & then return the value
 *Params: string - user's name
 *Return: the user's yes, y, no, n input
 *************************************************************************************************************/

string AskToPlayAgain() {
    string userInput = "?";
    //lock Userinput to only accept certain values
    while (true) {
        cout << endl;
        cout << "Do you want to continue? [Y/N] " << " ";
        //clear newline from input buffer
        getline(cin, userInput);
        //lowercase string
        for (int i = 0; i < userInput.size(); i++) {
            userInput.at(i) = tolower(userInput.at(i));
        }
        //breakout if valid, if not display invalid input and loop again
        if (userInput == "y" || userInput == "yes" || userInput == "n" || userInput == "no") {
            cout << "Alright! " << endl;
            break; //break out of the inner while loop
        } else {
            cout << "Invalid input! Please enter y, yes, n, or no: " << endl;
            cout << endl;
        } //end of inner while loop to validated y, yes, n, no
    }

    return userInput;

} //end of AskToPlayAgain
