
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
// Structure to store player information
struct PlayerResult 
{
    string name;
    string level;
    int score;
    bool won;
};
// Maximum leaderboard records
const int MAX_RECORDS = 100;
// FUNCTION 1: Generate random secret code
int generateCode(int digits) 
{
    int minimum = 1;
    for (int i = 1; i < digits; i++)
     {
        minimum = minimum * 10;
    }
    int maximum = minimum * 10 - 1;
    return minimum + rand() % (maximum - minimum + 1);
}
// FUNCTION 2: Update score using pointer
void calculateScore(int *score, int maxScore, int attempt) 
{
    *score = maxScore - (attempt - 1) * 10;
}
// FUNCTION 3: Count correct digit positions
int correctPositions(int guess, int secret, int digits)
 {
    int divisor = 1;
    int count = 0;

    for (int i = 1; i < digits; i++)
     {
        divisor = divisor * 10;
    }
    for (int i = 0; i < digits; i++) 
    {
        int digit1 = (guess / divisor) % 10;
        int digit2 = (secret / divisor) % 10;
        if (digit1 == digit2) 
        {
            count++;
        }
        divisor = divisor / 10;
    }
    return count;
 }
// FUNCTION 4: Display smart hints
void giveHints(int guess, int secret, int difference,
               int digits) 
               {
    if (guess > secret) 
    {
        cout << "Hint: Your guess is TOO HIGH!" << endl;
    }
    else
     {
        cout << "Hint: Your guess is TOO LOW!" << endl;
    }
    // Distance hints
    if (difference <= 10)
     {
        cout << "You are VERY CLOSE!" << endl;
    }
    else if (difference <= 50)
     {
        cout << "You are CLOSE!" << endl;
    }
    else
     {
        cout << "You are FAR from the code!" << endl;
    }
    // Correct digit positions
    int correct = correctPositions(guess, secret, digits);
    cout << "Correct digits in correct positions: "
         << correct << endl;
    // Even or odd hint
    if (secret % 2 == 0) 
    {
        cout << "Extra Hint: Secret code is EVEN." << endl;
    }
    else
     {
        cout << "Extra Hint: Secret code is ODD." << endl;
    }
}
// FUNCTION 5: Save game result in file
void saveResult(string name, string level,
                int score, bool won) 
                {
    ofstream file("game_results.txt", ios::app);
    if (file.is_open()) 
    {
        file << name << " "
             << level << " "
             << score << " ";
        if (won) 
        {
            file << "WIN";
        }
        else
         {
            file << "LOSE";
        }
        file << endl;
        file.close();
        cout << "\nGame result saved successfully!" << endl;
    }
    else 
    {
        cout << "Unable to open file!" << endl;
    }
}
// FUNCTION 6: Load records into an array
int loadRecords(PlayerResult records[], int maxRecords) 
{
    ifstream file("game_results.txt");
    int count = 0;
    string result;

    while (count < maxRecords &&
           file >> records[count].name
                >> records[count].level
                >> records[count].score
                >> result) 
                {
        if (result == "WIN") 
        {
            records[count].won = true;
        }
        else
         {
            records[count].won = false;
        }
        count++;
    }
    file.close();
    return count;
}
// FUNCTION 7: Display leaderboard
void showLeaderboard() 
{
    PlayerResult players[MAX_RECORDS];
    int count = loadRecords(players, MAX_RECORDS);
    // Sort players according to score
    for (int i = 0; i < count; i++) 
    {
        for (int j = 0; j < count - i - 1; j++)
         {
            if (players[j].score < players[j + 1].score) 
            {
                PlayerResult temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
    cout << "\n========== LEADERBOARD ==========" << endl;
    int rank = 1;
    for (int i = 0; i < count; i++) 
    {
        if (players[i].won) 
        {
            cout << rank << ". "
                 << players[i].name
                 << " | Level: " << players[i].level
                 << " | Score: " << players[i].score
                 << endl;
            rank++;
            if (rank > 10) 
            {
                break;
            }
        }
    }
    if (rank == 1) 
    {
        cout << "No winning records available yet." << endl;
    }
}
// FUNCTION 8: Display previous game results
void showHistory() 
{
    PlayerResult players[MAX_RECORDS];
    int count = loadRecords(players, MAX_RECORDS);
    cout << "\n========== GAME HISTORY ==========" << endl;
    if (count == 0) 
    {
        cout << "No previous records found." << endl;
    }
    for (int i = 0; i < count; i++)
     {
        cout << "\nPlayer: " << players[i].name;
        cout << "\nLevel: " << players[i].level;
        cout << "\nScore: " << players[i].score;
        if (players[i].won) 
        {
            cout << "\nResult: WIN";
        }
        else
         {
            cout << "\nResult: LOSE";
        }
        cout << "\n--------------------------------" << endl;
    }
}
// FUNCTION 9: Display instructions
void showInstructions() 
{
    cout << "\n========== INSTRUCTIONS ==========" << endl;

    cout << "1. Select a difficulty level." << endl;
    cout << "2. Guess the secret code." << endl;
    cout << "3. You have limited attempts." << endl;
    cout << "4. Follow the hints." << endl;
    cout << "5. Guess correctly to earn points." << endl;
    cout << "6. Your results are saved in a file." << endl;

    cout << "==================================" << endl;
}
// FUNCTION 10: Start the game
void startGame(string playerName)
 {
    char again = 'Y';
    while (again == 'Y' || again == 'y') {

        int choice;
        int secretCode;
        int guess;
        int score = 0;
        int attempts;
        int digits;
        int maxScore;
        bool won = false;
        string level;
        // Difficulty selection
        cout << "\n========== SELECT LEVEL ==========" << endl;

        cout << "1. Easy" << endl;
        cout << "2. Medium" << endl;
        cout << "3. Hard" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1)
         {
            level = "Easy";
            digits = 3;
            attempts = 5;
            maxScore = 50;
        }
        else if (choice == 2) 
        {
            level = "Medium";
            digits = 3;
            attempts = 3;
            maxScore = 30;
        }
        else if (choice == 3)
         {
            level = "Hard";
            digits = 4;
            attempts = 2;
            maxScore = 20;
        }
        else
         {
            cout << "Invalid level selection!" << endl;
            continue;
        }
        // Generate random code
        secretCode = generateCode(digits);
        cout << "\nWelcome " << playerName << "!" << endl;
        cout << "Selected Level: " << level << endl;
        cout << "Secret code contains "
             << digits << " digits." << endl;
        cout << "You have " << attempts << " attempts." << endl;
        // Game loop
        for (int attempt = 1; attempt <= attempts; attempt++)
         {
            cout << "\nAttempt " << attempt << endl;

            cout << "Enter your guess: ";
            cin >> guess;
            // Calculate minimum and maximum values
            int minimum = 1;
            for (int i = 1; i < digits; i++)
             {
                minimum = minimum * 10;
            }
            int maximum = minimum * 10 - 1;
            // Validate number of digits
            while (guess < minimum || guess > maximum)
             {
                cout << "Invalid number of digits!" << endl;
                cout << "You must enter exactly "
                     << digits << " digits." << endl;
                cout << "Enter again: ";
                cin >> guess;
            }
            // Calculate distance
            int difference = guess - secretCode;
            if (difference < 0)
            {
                difference = -difference;
            }
            cout << "Distance from secret code: "
                 << difference << endl;
            // Check correct guess
            if (guess == secretCode)
             {
               calculateScore(&score, maxScore, attempt);
                won = true;
                cout << "\nCONGRATULATIONS!" << endl;
                cout << "You cracked the secret code!" << endl;
                cout << "Your score: " << score << endl;
                break;
            }
            // Display hints
            giveHints(guess, secretCode, difference, digits);
            cout << "Attempts remaining: "
                 << attempts - attempt << endl;
        }
        // Final result
        if (!won) 
        {
            cout << "\nGAME OVER!" << endl;
            cout << "Secret code was: "
                 << secretCode << endl;
            cout << "Your score: 0" << endl;
        }
        // Save result
        saveResult(playerName, level, score, won);
        // Replay option
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> again;
    }
}
// MAIN FUNCTION
int main() 
{
    // Initialize random number generator
    srand(time(0));
    string playerName;
    int choice;
    cout << "==================================" << endl;
    cout << "          CODE BREAKER" << endl;
    cout << "       CRACK THE SECRET CODE" << endl;
    cout << "==================================" << endl;

    cout << "\nEnter your player name: ";
    cin >> playerName;

    cout << "\nWelcome to Code Breaker, "
         << playerName << "!" << endl;
    // Main menu
    do {
        cout << "\n========== MAIN MENU ==========" << endl;

        cout << "1. Start New Game" << endl;
        cout << "2. Game Instructions" << endl;
        cout << "3. View Leaderboard" << endl;
        cout << "4. View Previous Results" << endl;
        cout << "5. Exit Game" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) 
        {
            startGame(playerName);
        }
        else if (choice == 2)
         {
            showInstructions();
        }
        else if (choice == 3)
         {
            showLeaderboard();
        }
        else if (choice == 4)
         {
            showHistory();
        }
        else if (choice == 5) 
        {
            cout << "\nThank you for playing Code Breaker!"
                 << endl;
        }
        else
         {
            cout << "Invalid choice! Try again." << endl;
        }
    }
     while (choice != 5);
    return 0;
}
