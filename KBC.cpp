#include <iostream>
#include <string>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
#include <cctype>  // For toupper()

using namespace std;

// Define secure money levels (milestones)
// Note: These must match the prizeMoney values in the questions array.
const long long SAFE_LEVEL_1 = 50000;
const long long SAFE_LEVEL_2 = 500000;

// Structure to hold question data
struct Question
{
    string text;
    string options[4];
    char correctOption;
    long long prizeMoney; // Using long long for large amounts
    int timeLimit; // Time in seconds
};

// Function to display the question and options
void displayQuestion(const Question& q, long long currentSecureWinnings)
{
    cout << "Kaun Banega Crorepati" << endl;
    cout << "\n==================================================" << endl;
    cout << "?? Current Winnings Secured: Rs. " << currentSecureWinnings << endl;
    cout << "?? NEXT PRIZE: Rs. " << q.prizeMoney << " | Time Limit: " << q.timeLimit << " seconds ?" << endl;
    cout << "==================================================" << endl;
    cout << "Question: " << q.text << endl;
    cout << "A. " << q.options[0] << endl;
    cout << "B. " << q.options[1] << endl;
    cout << "C. " << q.options[2] << endl;
    cout << "D. " << q.options[3] << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "Enter your choice (A/B/C/D) or 'Q' to walk away: ";
}

// Function to determine the last secured amount based on the current prize money
long long getSecuredWinnings(long long currentWinnings) {
    if (currentWinnings >= SAFE_LEVEL_2) {
        return SAFE_LEVEL_2;
    } else if (currentWinnings >= SAFE_LEVEL_1) {
        return SAFE_LEVEL_1;
    } else {
        return 0;
    }
}

int main()
{
    // Seed the random number generator
    srand(time(0));

    // Array of questions
    // Note: The prize money is now sorted for the game structure.
    Question questions[] = {
        {"What is the capital of India?", {"Mumbai", "Kolkata", "New Delhi", "Chennai"}, 'C', 1000, 15},
        {"Which planet is known as the Red Planet?", {"Jupiter", "Mars", "Venus", "Saturn"}, 'B', 2000, 20},
        {"When did India gain independence from British rule (date)?", {"15 August", "15 October", "15 September", "15 July"}, 'A', 5000, 13},
        {"When is India's Constitution Day celebrated (date)?", {"26 January", "7 January", "26 March", "29 June"}, 'A', 10000, 45},
        {"What is the national bird of India?", {"Peacock", "Tiger", "Lion", "Snake"}, 'A', 20000, 35},
        {"What is the national animal of India?", {"Peacock", "Tiger", "Lion", "Snake"}, 'B', 50000, 56}, 
	    {"How many parts of speech are there in English?", {"Eight", "Seven", "Eleven", "Ten"}, 'A', 60000, 56},
        {"Who is the current PM of India?", {"Rabindranath Tagore","Narendra Modi", "Rahul Gandhi", "Shivraj Singh Chouhan"}, 'B', 70000, 56},
        {"Which Indian actor is often referred to as 'King'?", {"SRK", "Sunny Deol", "Prabhas", "Yash"}, 'A', 80000, 56},
        {"The chemical symbol for water is...?", {"O2", "H2O", "CO2", "NaCl"}, 'B', 90000, 10},
        {"Who wrote the Indian national anthem?", {"Bankim Chandra Chatterjee", "Rabindranath Tagore", "Satyajit Ray", "Sarojini Naidu"}, 'B', 100000, 30},
        {"Which Indian actor is known as the 'He-Man' of Bollywood?", {"Dharmendra Deol", "Sunny Deol", "Amitabh Bachchan", "Bobby Deol"}, 'A', 200000, 50},
        {"Which programming language is commonly used for back-end web development?", {"Python", "ReactScript", "C#", "Ruby"}, 'A', 300000, 50},
        {"Which programming language is mainly used for front-end web development?", {"NegativScript", "ReactScript", "JavaScript", "Both A and B"}, 'C', 500000, 50}, 
        {"Who captained India to victory in the 1983 ODI World Cup?", {"Virat Kohli", "MS Dhoni", "Rohit Sharma", "Kapil Dev"}, 'D', 600000, 50},
        {"How many players are on a standard Cricket team?", {"Eleven", "Ten", "Eight", "Nine"}, 'A', 700000, 50},
        {"Which Indian player is known as 'Captain Cool'?", {"Virat Kohli", "MS Dhoni", "Rohit Sharma", "Kapil Dev"}, 'B', 800000, 55},
        {"How many ODI Cricket World Cup trophies has India won?", {"Six", "Five", "Four", "Three"}, 'D', 900000, 56},
        {"What is the sum of (4+4) multiplied by (4+4)?", {"80", "60", "70", "64"}, 'D', 1000000, 45},
        {"How many players play in a standard Football (Soccer) match per team?", {"Six", "Eight", "Eleven", "Nine"}, 'C', 1500000, 46} // Corrected answer from D to C
    };

    int numQuestions = sizeof(questions) / sizeof(questions[0]);
    int currentQuestionIndex = 0;

    long long currentPrize = 0; // Winnings for the *last* correct question
    long long securedPrize = 0; // Winnings secured at the last milestone
    bool gameRunning = true;
    
    cout << "?? Welcome to Koun Banega Crorepati! ??" << endl;
    cout << "Answer " << numQuestions << " questions correctly to win the Grand Prize!" << endl;
    cout << "Milestones at Rs. " << SAFE_LEVEL_1 << " and Rs. " << SAFE_LEVEL_2 << "." << endl;

    // The main game loop
    while (gameRunning && currentQuestionIndex < numQuestions) {
        
        Question q = questions[currentQuestionIndex]; // Get the current question

        displayQuestion(q, securedPrize);
        
        // Timer implementation (basic simulation)
        time_t startTime = time(NULL);
        
        string userInput;
        cin >> userInput;
        
        // Check for 'Q'uit option first
        if (userInput.length() == 1 && (toupper(userInput[0]) == 'Q')) {
            cout << "\n? *WALK AWAY* You have chosen to leave the game." << endl;
            gameRunning = false;
            break; // Exit the loop
        }

        char userAnswer = toupper(userInput[0]); // Take the first character and capitalize

        time_t endTime = time(NULL);
        int timeTaken = endTime - startTime;

        cout << "Time taken: " << timeTaken << " seconds." << endl;

        // Check for time limit
        if (timeTaken > q.timeLimit) {
            cout << "\n? *Time is UP!* You took " << timeTaken << " seconds, exceeding the limit of " << q.timeLimit << " seconds." << endl;
            currentPrize = securedPrize; // Fall back to the last secured prize
            gameRunning = false;
        } else {
            // Check the answer
            bool isCorrect = (userAnswer == q.correctOption);

            if (isCorrect) {
                currentPrize = q.prizeMoney; // Update the prize money
                securedPrize = getSecuredWinnings(currentPrize); // Check if this new amount is a safe level
                
                cout << "\n? *Correct Answer!* You have won Rs. " << currentPrize << "!" << endl;
                
                // If the player hit a milestone
                if (currentPrize == SAFE_LEVEL_1 || currentPrize == SAFE_LEVEL_2) {
                    cout << "?? *** MILESTONE REACHED! *** Your winnings of Rs. " << securedPrize << " are now SECURED!" << endl;
                }

                currentQuestionIndex++; // Move to the next question
                
                // If this was the last question
                if (currentQuestionIndex == numQuestions) {
                    cout << "\n?? *GRAND CONGRATULATIONS!* You have answered all questions and won the top prize!" << endl;
                    gameRunning = false; // End the game
                }
            } else {
                cout << "\n? *Incorrect Answer!* The correct option was " << q.correctOption << "." << endl;
                cout << "You fall back to your last secured winnings." << endl;
                currentPrize = securedPrize; // Winnings revert to the last secured level
                gameRunning = false; // End the game
            }
        }
    }

    // Final result output
    cout << "\n==================================================" << endl;
    cout << "?? *GAME SUMMARY*" << endl;
    cout << "Final secured winnings: *Rs. " << currentPrize << "*" << endl;
    cout << "Thank you for playing!" << endl;
    cout << "==================================================" << endl;

    return 0;
}
