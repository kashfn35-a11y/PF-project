
#include <iostream>
using namespace std;
int main() 
{
    int secretCode = 482;
    int guess;
    int score = 0;
    int maxAttempts = 3;
    int difference;
    bool won = false;

    cout << "================================" << endl;
    cout << "       THE CODE BREAKER GAME" << endl;
    cout << "      Crack the Code Challenge!" << endl;
    cout << "================================" << endl;

    cout << "Guess the 3 Digit Secret Code" << endl;
    cout << "You have " << maxAttempts << " Attempts" << endl << endl;
    for (int attempt = 1; attempt <= maxAttempts; attempt++)
     {
        cout << "Attempt " << attempt << ": Enter your guess: ";
        cin >> guess;
        // Check number of digits
        while (guess < 100 || guess > 999)
         {
            if (guess >= 0 && guess <= 99)
             {
                cout << "Your number has 2 digits!" << endl;
            }
            else
             {
                cout << "Your number has more than 3 digits!" << endl;
            }
            cout << "Secret code has exactly 3 digits." << endl;
            cout << "Enter a 3 digit number again: ";
            cin >> guess;
        }
        // Check the difference
        difference = guess - secretCode;
        if (difference < 0)
         {
            difference = -difference;
        }
        cout << "You are " << difference
             << " numbers away from the secret code." << endl;
        if (guess == secretCode)
         {
            if (attempt == 1)
             {
                score = 30;
            }
            else if (attempt == 2)
             {
                score = 20;
            }
            else
             {
                score = 10;
            }
            won = true;
            cout << "\nCongratulations! You cracked the code!" << endl;
            cout << "Points earned: " << score << endl;
            break;
        }
        else if (guess > secretCode)
         {
            cout << "Your guess is HIGH!" << endl;
        }
        else
         {
            cout << "Your guess is LOW!" << endl;
        }
        // Tell the player how close the guess is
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
            cout << "You are FAR from the secret code!" << endl;
        }
        cout << "Attempts remaining: "
             << maxAttempts - attempt << endl << endl;
    }
    if (!won)
     {
        cout << "\nOut of Attempts!" << endl;
        cout << "The secret code was: " << secretCode << endl;
        cout << "Points earned: " << score << endl;
    }
    return 0;
}
