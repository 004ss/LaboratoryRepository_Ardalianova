#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;

// Global variables: input data of the program
double a, b, h;
int n;
bool dataReady = false;

// ---------------------------------------------------------------
// Functions that check the data. If the data is wrong, they throw
// an exception (invalid_argument) with the text of the error.
// ---------------------------------------------------------------

// Converts a line to a number. Throws if the line is not a number (for example "1f").
double checkValidInput(string s)
{
    for (int i = 0; i < (int)s.length(); i++)  // 1,5 -> 1.5
    {
        if (s[i] == ',') s[i] = '.';
    }

    stringstream ss(s);
    double value;
    char extra;
    if (!(ss >> value) || (ss >> extra))      // not a number, or something after it
    {
        throw invalid_argument("enter a number (for example 2 or 1.5)");
    }
    return value;
}

// Checks the range: a must be less than or equal to b.
void checkValidRange(double a, double b)
{
    if (a > b)
    {
        throw invalid_argument("a must be less than or equal to b");
    }
}

// Checks the step: h must be greater than 0.
void checkValidStep(double h)
{
    if (h <= 0)
    {
        throw invalid_argument("h must be greater than 0");
    }
}

// Checks n: it must be an integer and n > 2. Returns n as int.
int checkValidN(double n)
{
    if (n <= 2 || n != (int)n)
    {
        throw invalid_argument("n must be an integer, n > 2");
    }
    return (int)n;
}

// Checks the menu option: only a whole number from 1 to 4.
int checkMenuOption(string s)
{
    stringstream ss(s);
    int option;
    char extra;
    if (!(ss >> option) || (ss >> extra) || option < 1 || option > 4)
    {
        throw invalid_argument("enter only a whole number from 1 to 4");
    }
    return option;
}

// ---------------------------------------------------------------
// Calculation
// ---------------------------------------------------------------

// Calculates y for one value of x.
double calculate(double x, int n)
{
    checkValidN(n);                 // the formula has sense only for n > 2

    double y = 0;
    if (x < 0)
    {
        for (int i = 2; i <= n; i++)
        {
            y = y + pow(i - 3 + x, 2);
        }
        y = y - 5 * x;
    }
    else
    {
        for (int i = 0; i <= n; i++)
        {
            double p = 1;
            for (int j = 1; j <= n - 1; j++)
            {
                p = p * (i + j) / (2 * pow(1 + x, 2));
            }
            y = y + p;
        }
    }
    return y;
}

// Returns how many points x = a, a+h, ... <= b there are in the range.
int countPoints(double a, double b, double h)
{
    checkValidRange(a, b);
    checkValidStep(h);
    return (int)floor((b - a) / h + 0.000001) + 1;   // small value against rounding errors
}

// ---------------------------------------------------------------
// Screens
// ---------------------------------------------------------------

void clearScreen()
{
    system("cls");
}

void line()
{
    cout << "--------------------------------------------------\n";
}

void waitEnter()
{
    cout << "\nPress Enter to return to main menu...";
    cin.get();
}

void showError(const invalid_argument& e)
{
    cout << "  [!] Error: " << e.what() << ". Enter again.\n";
}

// Asks for a number until the user enters a correct one.
double inputNumber(string text)
{
    while (true)
    {
        cout << text;
        string s;
        if (!getline(cin, s)) exit(0);        // exit if input is closed
        try
        {
            return checkValidInput(s);
        }
        catch (const invalid_argument& e)
        {
            showError(e);
        }
    }
}

void showEntryScreen()
{
    clearScreen();
    line();
    cout << "        Function Calculator (Task 1)\n";
    line();
    cout << "Welcome to the calculator.\n";
    cout << "Press Enter to see the Main Menu...";
    cin.get();
}

void showMenu()
{
    clearScreen();
    line();
    cout << "        Function Calculator\n";
    line();
    cout << "1. Enter data (a, b, h, n)\n";
    cout << "2. Calculate and show results\n";
    cout << "3. Show formula and help\n";
    cout << "4. Exit\n";
    line();
}

void enterData()
{
    clearScreen();
    line();
    cout << "        Enter data\n";
    line();

    while (true)
    {
        a = inputNumber("Enter a (start of range): ");
        b = inputNumber("Enter b (end of range):   ");
        try
        {
            checkValidRange(a, b);
            break;
        }
        catch (const invalid_argument& e)
        {
            showError(e);
        }
    }

    while (true)
    {
        h = inputNumber("Enter h (step, h > 0):    ");
        try
        {
            checkValidStep(h);
            break;
        }
        catch (const invalid_argument& e)
        {
            showError(e);
        }
    }

    while (true)
    {
        double temp = inputNumber("Enter n (integer, n > 2): ");
        try
        {
            n = checkValidN(temp);
            break;
        }
        catch (const invalid_argument& e)
        {
            showError(e);
        }
    }

    dataReady = true;
    cout << "\nData saved successfully!\n";
    waitEnter();
}

void showResults()
{
    clearScreen();
    line();
    cout << "        Results\n";
    line();

    if (dataReady == false)
    {
        cout << "  [!] No data yet. Choose option 1 first.\n";
        waitEnter();
        return;
    }

    ofstream file("results.txt");   // create (or rewrite) the file

    cout << "a = " << a << ", b = " << b << ", h = " << h << ", n = " << n << "\n";
    file << "a = " << a << ", b = " << b << ", h = " << h << ", n = " << n << "\n";
    line();
    cout << setw(5) << "#" << setw(14) << "x" << setw(22) << "y" << "\n";
    file << setw(5) << "#" << setw(14) << "x" << setw(22) << "y" << "\n";
    line();

    int count = countPoints(a, b, h);
    for (int k = 0; k < count; k++)
    {
        double x = a + k * h;
        double y = calculate(x, n);
        cout << setw(5) << k + 1 << setw(14) << fixed << setprecision(3) << x
            << setw(22) << setprecision(4) << y << "\n";
        file << setw(5) << k + 1 << setw(14) << fixed << setprecision(3) << x
            << setw(22) << setprecision(4) << y << "\n";
    }
    file.close();

    line();
    cout << "Results are saved to the file results.txt\n";
    waitEnter();
}

void showFormula()
{
    clearScreen();
    line();
    cout << "        Formula and help\n";
    line();
    cout << "y = sum(i=2..n) (i-3+x)^2 - 5x,                      x < 0\n";
    cout << "y = sum(i=0..n) prod(j=1..n-1) (i+j)/(2(1+x)^2),      x >= 0\n\n";
    cout << "Constraints: a <= b (if a = b, y is calculated at one point), step h > 0, n is an integer, n > 2.\n";
    cout << "The program calculates y for x = a, a+h, a+2h, ... while x <= b.\n";
    cout << "Decimal numbers can be typed with a dot or a comma (1.5 or 1,5).\n";
    cout << "The results are also saved to the file results.txt.\n";
    waitEnter();
}

int main()
{
    try
    {
        int choice = 0;
        bool wrongInput = false;

        showEntryScreen();

        while (choice != 4)
        {
            showMenu();
            if (wrongInput)
            {
                cout << "  [!] Error: enter only a whole number from 1 to 4.\n";
            }
            cout << "Select option: ";

            string s;
            if (!getline(cin, s)) break;          // exit if input is closed

            try
            {
                choice = checkMenuOption(s);
                wrongInput = false;
            }
            catch (const invalid_argument&)
            {
                wrongInput = true;
                choice = 0;
            }

            if (choice == 1) enterData();
            if (choice == 2) showResults();
            if (choice == 3) showFormula();
        }

        clearScreen();
        cout << "Exiting program...\nGoodbye!\n";
    }
    catch (const exception& e)          // any other error from the standard library
    {
        cout << "\n  [!] Unexpected error: " << e.what() << "\n";
        return -1;
    }
    catch (...)                         // any other error
    {
        cout << "\n  [!] Unknown error\n";
        return -2;
    }
    return 0;
}