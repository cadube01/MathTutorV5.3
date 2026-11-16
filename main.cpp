/*
Program Header
----------------------
Program Name: MathTutorV4
Programmers: Candice Dube
Date: 11.04.2026
GitHub Repo:https://github.com/cadube01/MathTutorV4.git
Description: This is a Silly Simple Math Tutor for young children.
Math Tutor V4:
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
#include <cctype> // for tolower
#include <iostream> // For cin and cout
#include <cstdlib> // For random numbers
#include <ctime> // for time
#include <limits> // for invalid numeric input
#include <string> // For User's name
#include <vector> // include for summary report
#include <iomanip>

using namespace std;

enum MathType {
    MT_ADD = 1,
    MT_SUBTRACT = 2,
    MT_MULTIPLY = 3,
    MT_DIVIDE = 4
};

int main() {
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
    vector<vector<int>> questions;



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

    // Asks User for their name
    cout << "What is your name? ";
    getline(cin, userName);
    cout << "Welcome " << userName << "!" << endl;
    string userInput = "?";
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
        }// end of switch

        // Store the information for this math question
        vector<int> row = {
            mathLevel,
            leftNumber,
            mathSymbol,
            rightNumber,
            corrAnswer,
        };

        //  for loop of 3 attempts
        for (int i = 1; i <= MAX_ATTEMPTS; i++) {
            cout << endl;
            cout << "[Level #" << mathLevel << "]";
             cout << " " << userName << " ," << " What is " << leftNumber << " " << mathSymbol << " " << rightNumber << " ? = ";

            // Validate number input
            while (!(cin >> userAnswer)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input" << endl;
                cout << "Please enter a number: ";
            }

            if (userAnswer == corrAnswer) {
                cout << "Correct! The answer was " << corrAnswer << " :) " << endl;
                totalCorrect++;
                row.push_back(i); // Store number of attempts

                break;

            } else { // logic for ATTEMPT change/count so user knows how many chances they have left.
                if (i == MAX_ATTEMPTS) {
                    cout << "Sorry, you are out of attempts!" << endl;
                    cout << "The correct answer is " << corrAnswer << "." << endl;
                    totalIncorrect++;
                    row.push_back(0); //Store 0 for incorrect
                }
                else {

                    cout << "You have " << MAX_ATTEMPTS - i << " attempt(s) left." << endl;
                }
            }
        }// end of for loop

        //Save completed question into the 2D vector
        questions.push_back(row);

        // Leveling Logic
        if (totalCorrect >= 3) {
            mathLevel++;
            totalCorrect = 0;
            totalIncorrect = 0;
            currentRange += LEVEL_RANGE_CHANGE;
            cout << endl;
            cout << "Leveling you up to level "<< mathLevel << "!" << endl;
            cout << "Numbers are now between 1 and " << currentRange << "." << endl;
        }

        // Brings down level if the TOTAL WRONG ATTEMPTS is more than or equal to three and math level is higher than one
        else if (totalIncorrect >= 3) {
            if (mathLevel > 1) {
                mathLevel--;
                currentRange -= LEVEL_RANGE_CHANGE;
                cout << endl;
                cout << "Leveling you down to level "<< mathLevel << "... lock in." << endl;
                cout << "Numbers are now between 1 and " << currentRange << "." << endl;

                //Reset the counters so that the next set of questions starts fresh
                totalCorrect = 0;
                totalIncorrect = 0;
            }

            }


                     // clear input buffer before using getline again
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // Lock Userinput to only accept certain values
                    while (true) {
                        cout << endl;
                        cout << "Do you want to continue? [Y/N] " << " ";
                        // Clear newline from input buffer
                        getline (cin,userInput);
                        // Lowercase string
                        for (int i = 0; i < userInput.size(); i++) {
                            userInput.at(i) = tolower(userInput.at(i));
                        }
                        // Breakout if valid, if not display invalid input and loop again
                        if (userInput == "y" || userInput == "yes" || userInput == "n" || userInput == "no") {
                            cout << "Alright! " << endl;
                            break;
                        }
                        else {
                            cout << "Invalid input! Please enter y, yes, n, or no: " << endl;
                        }
                    }

        } while (userInput == "yes" || userInput == "y");

        //Summary Report
        cout << endl;
        cout << "=========================================================================" << endl;
        cout << "                           Summary Report                                " << endl;
        cout << "=========================================================================" << endl;
        cout << " level                         Question                          Attempts" << endl;
        cout << "-------------------------------------------------------------------------" << endl;

    //Reset counters for the summary report for summary report
    totalCorrect = 0;
    totalIncorrect = 0;

    //Loop through all saved questions
    for (int i = 0; i < questions.size(); i++) {
        // pull the current row's data into more readable variables
        mathLevel = questions.at(i).at(0);
        leftNumber = questions.at(i).at(1);
        mathSymbol = static_cast<char>(questions.at(i).at(2));
        rightNumber = questions.at(i).at(3);
        corrAnswer = questions.at(i).at(4);
        int attempts = questions.at(i).at(5);

        //Display the question
        cout << setw(2) << right << mathLevel << "  "
             << setw(3) << right << leftNumber << "  "
             << mathSymbol << "  "
             << setw(3) << right << rightNumber << " = "
             << setw(4) << right << corrAnswer << "  ";

        //A number bigger than 0 means the user answered correctly within the allowed attempts.
        // A value of 0 means they did not get it correct.
        if (attempts != 0) {
            cout << attempts << endl;
            totalIncorrect++;
        }
        else {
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
}
