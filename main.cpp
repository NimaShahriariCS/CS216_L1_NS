// This program reads whole numbers once from an input file, stores them in fixed-size arrays by divisibility, displays menu reports, and writes the final report to an output file.

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <fstream>

using namespace std;

const string INPUT_FILE_NAME = "input.txt";
const string OUTPUT_FILE_NAME = "output.txt";
const int MAX_VALUES = 1000;
const int LABEL_COL = 26;
const int VALUE_COL = 15;
const int LINE_LENGTH = 70;

bool readInputFile(int fiveValues[], int& fiveCount,
    int sevenValues[], int& sevenCount,
    int otherValues[], int& otherCount,
    int& fiveOverflow, int& sevenOverflow,
    int& otherOverflow, int& numbersRead);
void classifyValue(int number,
    int fiveValues[], int& fiveCount,
    int sevenValues[], int& sevenCount,
    int otherValues[], int& otherCount,
    int& fiveOverflow, int& sevenOverflow,
    int& otherOverflow);
void storeValue(int values[], int& count, int number, int& overflowCount);
int getMenuChoice();
void displayMenu();
void printInputSummary(ostream& out, int numbersRead,
    int fiveOverflow, int sevenOverflow,
    int otherOverflow);
void printArraysAndStats(ostream& out,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount);
void printOneArrayAndStats(ostream& out, const string& title,
    const int values[], int count);
void printSortedArrays(ostream& out,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount);
void printOneSortedArray(ostream& out, const string& title,
    const int values[], int count);
void printValues(ostream& out, const int values[], int count);
void printStats(ostream& out, const int values[], int count);
long long findTotal(const int values[], int count);
double findAverage(const int values[], int count);
double findMedian(const int values[], int count);
void copyArray(const int source[], int destination[], int count);
void bubbleSortDescending(int values[], int count);
bool writeOutputFile(int numbersRead,
    int fiveOverflow, int sevenOverflow,
    int otherOverflow,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount);
void printLine(ostream& out);

int main()
{
    int fiveValues[MAX_VALUES];
    int sevenValues[MAX_VALUES];
    int otherValues[MAX_VALUES];
    int fiveCount;
    int sevenCount;
    int otherCount;
    int fiveOverflow;
    int sevenOverflow;
    int otherOverflow;
    int numbersRead;
    int menuChoice;
    bool fileOpened;
    bool done;
    bool outputWritten;

    fiveCount = 0;
    sevenCount = 0;
    otherCount = 0;
    fiveOverflow = 0;
    sevenOverflow = 0;
    otherOverflow = 0;
    numbersRead = 0;
    done = false;

    fileOpened = readInputFile(fiveValues, fiveCount,
        sevenValues, sevenCount,
        otherValues, otherCount,
        fiveOverflow, sevenOverflow,
        otherOverflow, numbersRead);

    if (!fileOpened)
    {
        cout << "Unable to open " << INPUT_FILE_NAME << ". Program ended.\n";
        return 1;
    }

    cout << "Input file processed: " << INPUT_FILE_NAME << "\n";
    printInputSummary(cout, numbersRead, fiveOverflow, sevenOverflow, otherOverflow);

    while (!done)
    {
        menuChoice = getMenuChoice();

        switch (menuChoice)
        {
        case 1:
            printArraysAndStats(cout,
                fiveValues, fiveCount,
                sevenValues, sevenCount,
                otherValues, otherCount);
            break;
        case 2:
            printSortedArrays(cout,
                fiveValues, fiveCount,
                sevenValues, sevenCount,
                otherValues, otherCount);
            break;
        case 3:
            outputWritten = writeOutputFile(numbersRead,
                fiveOverflow, sevenOverflow,
                otherOverflow,
                fiveValues, fiveCount,
                sevenValues, sevenCount,
                otherValues, otherCount);

            if (outputWritten)
            {
                cout << "Report written to " << OUTPUT_FILE_NAME << ".\n";
            }
            else
            {
                cout << "Unable to write to " << OUTPUT_FILE_NAME << ".\n";
            }

            done = true;
            break;
        }
    }

    return 0;
}

bool readInputFile(int fiveValues[], int& fiveCount,
    int sevenValues[], int& sevenCount,
    int otherValues[], int& otherCount,
    int& fiveOverflow, int& sevenOverflow,
    int& otherOverflow, int& numbersRead)
{
    ifstream inputFile;
    int number;

    inputFile.open(INPUT_FILE_NAME.c_str());

    if (!inputFile)
    {
        return false;
    }

    while (inputFile >> number)
    {
        numbersRead = numbersRead + 1;
        classifyValue(number,
            fiveValues, fiveCount,
            sevenValues, sevenCount,
            otherValues, otherCount,
            fiveOverflow, sevenOverflow,
            otherOverflow);
    }

    inputFile.close();

    return true;
}

void classifyValue(int number,
    int fiveValues[], int& fiveCount,
    int sevenValues[], int& sevenCount,
    int otherValues[], int& otherCount,
    int& fiveOverflow, int& sevenOverflow,
    int& otherOverflow)
{
    bool divisibleByFive;
    bool divisibleBySeven;

    divisibleByFive = number % 5 == 0;
    divisibleBySeven = number % 7 == 0;

    if (divisibleByFive)
    {
        storeValue(fiveValues, fiveCount, number, fiveOverflow);
    }

    if (divisibleBySeven)
    {
        storeValue(sevenValues, sevenCount, number, sevenOverflow);
    }

    if (!divisibleByFive && !divisibleBySeven)
    {
        storeValue(otherValues, otherCount, number, otherOverflow);
    }
}

void storeValue(int values[], int& count, int number, int& overflowCount)
{
    if (count < MAX_VALUES)
    {
        values[count] = number;
        count = count + 1;
    }
    else
    {
        overflowCount = overflowCount + 1;
    }
}

int getMenuChoice()
{
    int choice;
    bool validChoice;

    choice = 0;
    validChoice = false;

    while (!validChoice)
    {
        displayMenu();
        cout << "Enter menu option: ";

        if (cin >> choice)
        {
            if (choice >= 1 && choice <= 3)
            {
                validChoice = true;
            }
            else
            {
                cout << "Option must be 1, 2, or 3.\n";
            }
        }
        else
        {
            cout << "Invalid input. Enter a whole number menu option.\n";
            cin.clear();
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return choice;
}

void displayMenu()
{
    printLine(cout);
    cout << "MENU\n";
    printLine(cout);
    cout << "1. Print values in each array with average, median, and sum\n";
    cout << "2. Print values in each array sorted in descending order\n";
    cout << "3. Quit and write arrays and statistics to output file\n";
    printLine(cout);
}

void printInputSummary(ostream& out, int numbersRead,
    int fiveOverflow, int sevenOverflow,
    int otherOverflow)
{
    printLine(out);
    out << "INPUT SUMMARY\n";
    printLine(out);
    out << left << setw(LABEL_COL) << "Numbers read";
    out << right << setw(VALUE_COL) << numbersRead << "\n";
    out << left << setw(LABEL_COL) << "Divisible by 5 overflow";
    out << right << setw(VALUE_COL) << fiveOverflow << "\n";
    out << left << setw(LABEL_COL) << "Divisible by 7 overflow";
    out << right << setw(VALUE_COL) << sevenOverflow << "\n";
    out << left << setw(LABEL_COL) << "Other overflow";
    out << right << setw(VALUE_COL) << otherOverflow << "\n";

    if (numbersRead == 0)
    {
        out << "The input file did not contain any numbers.\n";
    }

    if (fiveOverflow > 0 || sevenOverflow > 0 || otherOverflow > 0)
    {
        out << "Some values were not stored because an array reached capacity.\n";
    }
}

void printArraysAndStats(ostream& out,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount)
{
    out << "\nARRAY REPORT WITH STATISTICS\n";
    printOneArrayAndStats(out, "Numbers divisible by 5", fiveValues, fiveCount);
    printOneArrayAndStats(out, "Numbers divisible by 7", sevenValues, sevenCount);
    printOneArrayAndStats(out, "Numbers not divisible by 5 or 7", otherValues, otherCount);
}

void printOneArrayAndStats(ostream& out, const string& title,
    const int values[], int count)
{
    printLine(out);
    out << title << "\n";
    out << left << setw(LABEL_COL) << "Stored count";
    out << right << setw(VALUE_COL) << count << "\n";
    out << "\nValues\n";
    printValues(out, values, count);
    out << "\nStatistics\n";
    printStats(out, values, count);
}

void printSortedArrays(ostream& out,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount)
{
    out << "\nSORTED ARRAYS - DESCENDING ORDER\n";
    printOneSortedArray(out, "Numbers divisible by 5", fiveValues, fiveCount);
    printOneSortedArray(out, "Numbers divisible by 7", sevenValues, sevenCount);
    printOneSortedArray(out, "Numbers not divisible by 5 or 7", otherValues, otherCount);
}

void printOneSortedArray(ostream& out, const string& title,
    const int values[], int count)
{
    int sortedValues[MAX_VALUES];

    printLine(out);
    out << title << "\n";
    out << left << setw(LABEL_COL) << "Stored count";
    out << right << setw(VALUE_COL) << count << "\n";

    if (count > 0)
    {
        copyArray(values, sortedValues, count);
        bubbleSortDescending(sortedValues, count);
    }

    printValues(out, sortedValues, count);
}

void printValues(ostream& out, const int values[], int count)
{
    int index;

    if (count == 0)
    {
        out << "No values stored.\n";
        return;
    }

    out << left << setw(10) << "Index";
    out << right << setw(VALUE_COL) << "Value" << "\n";

    for (index = 0; index < count; index = index + 1)
    {
        out << left << setw(10) << index + 1;
        out << right << setw(VALUE_COL) << values[index] << "\n";
    }
}

void printStats(ostream& out, const int values[], int count)
{
    long long total;
    double average;
    double median;

    total = findTotal(values, count);

    out << left << setw(LABEL_COL) << "Sum";
    out << right << setw(VALUE_COL) << total << "\n";

    if (count > 0)
    {
        average = findAverage(values, count);
        median = findMedian(values, count);

        out << fixed << showpoint << setprecision(2);
        out << left << setw(LABEL_COL) << "Average";
        out << right << setw(VALUE_COL) << average << "\n";
        out << left << setw(LABEL_COL) << "Median";
        out << right << setw(VALUE_COL) << median << "\n";
    }
    else
    {
        out << left << setw(LABEL_COL) << "Average";
        out << right << setw(VALUE_COL) << "N/A" << "\n";
        out << left << setw(LABEL_COL) << "Median";
        out << right << setw(VALUE_COL) << "N/A" << "\n";
    }
}

long long findTotal(const int values[], int count)
{
    long long total;
    int index;

    total = 0;

    for (index = 0; index < count; index = index + 1)
    {
        total = total + values[index];
    }

    return total;
}

double findAverage(const int values[], int count)
{
    long long total;
    double average;

    total = findTotal(values, count);
    average = static_cast<double>(total) / count;

    return average;
}

double findMedian(const int values[], int count)
{
    int sortedValues[MAX_VALUES];
    int middleIndex;
    double median;

    copyArray(values, sortedValues, count);
    bubbleSortDescending(sortedValues, count);
    middleIndex = count / 2;

    if (count % 2 == 1)
    {
        median = sortedValues[middleIndex];
    }
    else
    {
        median = (static_cast<double>(sortedValues[middleIndex - 1]) + sortedValues[middleIndex]) / 2.0;
    }

    return median;
}

void copyArray(const int source[], int destination[], int count)
{
    int index;

    for (index = 0; index < count; index = index + 1)
    {
        destination[index] = source[index];
    }
}

void bubbleSortDescending(int values[], int count)
{
    int pass;
    int index;
    int temp;

    for (pass = 0; pass < count - 1; pass = pass + 1)
    {
        for (index = 0; index < count - 1 - pass; index = index + 1)
        {
            if (values[index] < values[index + 1])
            {
                temp = values[index];
                values[index] = values[index + 1];
                values[index + 1] = temp;
            }
        }
    }
}

bool writeOutputFile(int numbersRead,
    int fiveOverflow, int sevenOverflow,
    int otherOverflow,
    const int fiveValues[], int fiveCount,
    const int sevenValues[], int sevenCount,
    const int otherValues[], int otherCount)
{
    ofstream outputFile;

    outputFile.open(OUTPUT_FILE_NAME.c_str());

    if (!outputFile)
    {
        return false;
    }

    outputFile << "ARRAY DIVISIBILITY REPORT\n";
    printInputSummary(outputFile, numbersRead, fiveOverflow, sevenOverflow, otherOverflow);
    printArraysAndStats(outputFile,
        fiveValues, fiveCount,
        sevenValues, sevenCount,
        otherValues, otherCount);

    outputFile.close();

    return true;
}

void printLine(ostream& out)
{
    int count;

    for (count = 0; count < LINE_LENGTH; count = count + 1)
    {
        out << "-";
    }

    out << "\n";
}