/**************************************************************************
Program Header
----------------------
Program Name: MathTutorV5
Programmers: Candice Dube
Date: 11.13.2026
GitHub Repo:https://github.com/cadube01/MathTutorV5.3.git
Description: All the functions for the MathTutor functions
***************************************************************************/

#include <iostream> // For cin and cout
#include <string> // for User's name
#include <vector> // for storing the allQuestions in a 2D vector
#include <iomanip> // for setw
#include <cstdlib>

#include "math_tutor.h" // all the prototypes for the math tutor functions

using namespace std;

//max number of attempts per question before displaying the answer
const int MAX_ATTEMPTS = 3;
//how much to increase or decrease the random number range per level
const int LEVEL_RANGE_CHANGE = 10;

//used to convert a random number to a specific math type
enum MathType {
    MT_ADD = 1,
    MT_SUBTRACT = 2,
    MT_MULTIPLY = 3,
    MT_DIVIDE = 4
};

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
 *Generates 3 random numbers used to set up the next random question
 *Params:mathLevel used to control the range of ran number
 *Return: vector {mathLevel, leftNumber,mathSymbol, rightNumber,corrAnswer)
 *************************************************************************************************************/

vector<int> GenerateRandomQuestions(int mathLevel) {
    int leftNumber = 0; // first random number between 1 & 10
    int rightNumber = 0; //second random number between 1 & 10

    int levelRange = mathLevel * LEVEL_RANGE_CHANGE;

    MathType mathType = MT_ADD;
    char mathSymbol = '?'; // [+ , -, *, /]
    int corrAnswer = 0; //correct answer

    int tempNumb = 0; //uses to swap two values

    // Generate two random numbers
    leftNumber = rand() % levelRange + 1;
    rightNumber = rand() % levelRange + 1;

    // Randomly select a math operation
    mathType = static_cast<MathType>(rand() % 4 + 1);

    // Determine the math symbol and correct answer
    switch (mathType) {
        case MT_ADD:
            mathSymbol = '+';
            corrAnswer = leftNumber + rightNumber;
            break;

        case MT_SUBTRACT:
            mathSymbol = '-';

            if (leftNumber < rightNumber) {
                tempNumb = leftNumber;
                leftNumber = rightNumber;
                rightNumber = tempNumb;
            }

            corrAnswer = leftNumber - rightNumber;
            break;

        case MT_MULTIPLY:
            mathSymbol = '*';
            corrAnswer = leftNumber * rightNumber;
            break;

        case MT_DIVIDE:
            mathSymbol = '/';
            leftNumber = leftNumber * rightNumber;
            corrAnswer = leftNumber / rightNumber;
            break;

        default:
            cout << "Invalid question type" << mathType << endl;
            cout << "Program ended with an error -1" << endl;
            cout << "Please report this error to Candice" << endl;
            exit(-1); //end of prog due to error
    }
    // Store the information for this math question
    return {mathLevel, leftNumber, mathSymbol, rightNumber, corrAnswer};
} //end of GenerateRandomQuestions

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
} //end of GetNumericValue

/*************************************************************************************************************
 *using a for loop give the user, give the user three attempts
 *Params: userName to address user by name & the currentQuestion's vector data
 *Return: true if the user answers the question correctly, otherwise false
 *************************************************************************************************************/

bool GiveThreeAttempts(string userName, vector<int> &currentQuestion) {
    int userAnswer = 0;
    bool isCorrect = false;

    //pull the question's data out of out into more readable variables
    int mathLevel = currentQuestion.at(0);
    int leftNumber = currentQuestion.at(1);
    char mathSymbol = static_cast<char>(currentQuestion.at(2));
    int rightNumber = currentQuestion.at(3);
    int corrAnswer = currentQuestion.at(4);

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
            isCorrect = true;
            currentQuestion.push_back(i); //store number of attempts
            currentQuestion.push_back(1); //store 1 for correct

            break;
        } else {
            // logic for ATTEMPT change/count
            if (i == MAX_ATTEMPTS) {
                cout << "Sorry, you are out of attempts!" << endl;
                cout << "The correct answer is " << corrAnswer << "." << endl;
                currentQuestion.push_back(i);
                currentQuestion.push_back(0); //Store 0 for incorrect
            } else {
                cout << "You have " << MAX_ATTEMPTS - i << " attempt(s) left." << endl;
            } //end of if last attempt
        } //end of if correct
    } //end of for loop

    return isCorrect;
} //end of GiveThreeAttempts

void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {
    if (totalCorrect == 3) {
        mathLevel++;
        totalCorrect = 0;
        totalIncorrect = 0;
        cout << endl;
        cout << "Leveling you up to level " << mathLevel << "!" << endl;
        cout << "Numbers are now between 1 and " << (mathLevel * LEVEL_RANGE_CHANGE) << "." << endl;
    }

    // Brings down level if the TOTAL WRONG ATTEMPTS is more than or equal to three and math level is higher than one
    else if (totalIncorrect == 3 && mathLevel > 1) {
        if (mathLevel > 1) {
            mathLevel--;
            cout << "Leveling you down to level " << mathLevel << "... lock in." << endl;
            cout << "Numbers are now between 1 and " << (mathLevel * LEVEL_RANGE_CHANGE) << "." << endl;
            totalCorrect = 0;
            totalIncorrect = 0;
            cout << endl;
        }
    }
}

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

/*************************************************************************************************************
 *Display summary report & totals at the end of the game
 *Params: 2D vector of allQuestions
 *Return: void
 *************************************************************************************************************/
void DisplaySummaryReport(const vector<vector<int> > &allQuestions) {
    //variables to pull data out of my 2D vector
    int leftNumber = 0; // first random number between 1 & 10
    int rightNumber = 0; //second random number between 1 & 10
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;
    char mathSymbol = '?'; // [+ , -, *, /]
    int corrAnswer = 0; //correct answer

    cout << endl;
    cout << "=======================================" << endl;
    cout << "       Summary Report                 " << endl;
    cout << "=====================================" << endl;
    cout << " level  Question   Attempts" << endl;
    cout << "-------------------------" << endl;

    //reset counters for the summary report
    totalCorrect = 0;
    totalIncorrect = 0;

    //loop through all saved allQuestions
    for (int i = 0; i < allQuestions.size(); i++) {
        mathLevel = allQuestions.at(i).at(0);
        leftNumber = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNumber = allQuestions.at(i).at(3);
        corrAnswer = allQuestions.at(i).at(4);
        int attempts = allQuestions.at(i).at(5);
        int result = allQuestions.at(i).at(6);

        //display the question
        cout << setw(2) << right << mathLevel << "  "
                << setw(3) << right << leftNumber << "  "
                << mathSymbol << "  "
                << setw(3) << right << rightNumber << " = "
                << setw(4) << right << corrAnswer << "  ";

        //display attempts & count results
        if (result == 1) {
            cout << attempts << endl;
            totalCorrect++;
        } else {
            cout << "Incorrect" << endl;
            totalIncorrect++;
        }
    }

    //calculate total question
    int totalQuestions = allQuestions.size();

    //calculate average percentage
    int average = 0;

    if (totalQuestions > 0) {
        average = (totalCorrect * 100) / totalQuestions;
    }

    //display summary totals
    cout << "---------------------------------------------------------" << endl;
    cout << "Total Questions: " << setw(5) << right << totalQuestions << endl;
    cout << "Total Correct: " << setw(5) << right << totalCorrect << endl;
    cout << "Total Incorrect: " << setw(5) << right << totalIncorrect << endl;
    cout << "Average Correct: " << setw(4) << right << average << "%" << endl;
} //end of display summary report
