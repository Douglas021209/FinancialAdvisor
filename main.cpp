#include <iostream>
#include <string>
#include <iomanip>//for the setw and the set precision
#include <fstream>//for reading and writing information to/from a file
#include <cstdlib>//for generating random numbers but it is unused in this program
#include <memory>//mart pointers and other memory management utilities
#include <limits>//provides the std::numeric_limits class template, which allows you to
                //obtain properties of fundamental data types (e.g., integers, floating-point numbers,

/*this program was created by douglas makofane
date: october 2024
north west university*/

using namespace std;

// Function for validating input
//this function will be used throughout the program to validate user input
double getValidatedInput(const string& prompt)
{
    double input;
    while (true)
    {
        cout << prompt;
        cin >> input;
        if (cin.fail() || input < 0)//checking the user input is positive and is a digit
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');//using this method to ignore any input buffer left in the cin
            cout << "Invalid input, please enter a positive number.\n";
        } else {
            break;//to exit the loop prematurly
        }
    }
    return input;
}

// The Client class definition
//This class will store user information of different data types such as string,integers
class Client
{
public:
    string name;
    int age;
    double income;
    double expenses[12];  // Array to store monthly expenses

    Client(const string& n, int a, double inc, const double exp[12])
        : name(n), age(a), income(inc)
        {
            for (int i = 0; i < 12; ++i)
            {
                expenses[i] = exp[i];
            }
        }

//function to display user information which includes personal and financial
void displayClientInfo()
{
    double totalExpenses = 0;
    for (int i = 0; i < 12; ++i)
    {
        totalExpenses += expenses[i];
    }
    double savings = income - totalExpenses;

    cout << "\nClient Financial Information:\n";
    cout << "======================================================================\n";

    // Set the column widths using setw from the iomanip header file
    cout << left << setw(20) << "Client Name"
         << setw(8)  << "Age"
         << setw(15) << "Income"
         << setw(15) << "Expenses"
         << setw(15) << "Savings" << endl;

    cout << "----------------------------------------------------------------------\n";

    // Display the client info in tabular format
    cout << left << setw(20) << name
         << setw(8)  << age
         << "R" << setw(10) << fixed << setprecision(2) << income   // Align Income with 2 decimals
         << right <<setw(6) << fixed << setprecision(2) << "R" << totalExpenses   // Align Expenses with 2 decimals
         << right << setw(8) << fixed << setprecision(2) << "R"<< savings   // Align Savings with 2 decimals
         << endl;

    cout << "======================================================================\n";
}
    // function to save client information in a file to a file
   void saveToFile()
{
    ofstream outFile("clientData.txt", ios::app); // Creating an object to write information in a file
    if (outFile.is_open()) // Checking if the file is open using the .is_open method
    {
        // Writing the user information to a file using the insertion operators
        outFile << "Client: " << name
                << "\nAge: " << age // Saving the age here
                << "\nIncome: R" << income
                << "\nExpenses: R";

        double totalExpenses = 0;
        for (int i = 0; i < 12; ++i)
        {
            totalExpenses += expenses[i];
        }

        outFile << totalExpenses
                << "\nSavings: R" << (income - totalExpenses)
                << "\n\n"; // Writing a newline for separation between clients
        outFile.close(); // Closing the file
    }
    else
    {
        cout << "Error: Could not save client data." << endl;
    }
}

};

// Function to enter client information
unique_ptr<Client> EnterClientDetails()
{
    string name;
    int age;
    double income;
    double expenses[12];  // Array to hold monthly expenses

    cout << "Enter your name: ";
    cin.ignore(); // Clear the newline character from previous input
    getline(cin, name);

    age = getValidatedInput("Enter client age: ");//get the age from the user and validate it using the validate function
    income = getValidatedInput("Enter client income: ");//get the income from the user and validate it

    // Collect monthly expenses
    for (int i = 0; i < 6; ++i)
    {
        expenses[i] = getValidatedInput("Enter expenses for month " + to_string(i + 1) + ": ");
    }

    // Create a client using a smart pointer
    unique_ptr<Client> clientPtr = make_unique<Client>(name, age, income, expenses);

    // Display the client info
    clientPtr->displayClientInfo();

    // Save the client data to a file
    clientPtr->saveToFile();

    return clientPtr;  // Return the unique_ptr to the client
}

// Function to calculate budget (savings) for the client
void CalculateBudget(const unique_ptr<Client>& client)
{
    double totalExpenses = 0;

    // Calculate total annual expenses and monthly savings
    cout << "\nMonthly Breakdown:\n";
    for (int i = 0; i < 6; ++i)
    {
        totalExpenses += client->expenses[i];
        double monthlySavings = (client->income / 12) - client->expenses[i];
        cout << "Month " << i + 1 << ": Income = R" << client->income / 12
             << ", Expenses = R" << client->expenses[i]
             << ", Savings = R" << monthlySavings << endl;
    }

    // Calculate total savings for the year
    double savings = client->income - totalExpenses;

    // Display the budget summary
    cout << "\nBudget Summary for " << client->name << ":\n";
    cout << "Annual Income: R" << client->income << endl;
    cout << "Total Annual Expenses: R" << totalExpenses << endl;
    cout << "Total Savings: R" << savings << endl;

    // Provide feedback based on the savings result
    if (savings < 0)
    {
        cout << "Warning: You are overspending!\n";
    } else
    {
        cout << "Good job! You are saving money.\n";
    }
}
// Function to assess risk tolerance
int AssessRisk(const unique_ptr<Client>& client)
{
    int riskScore = 0;

    cout << "\nAssessing risk tolerance for " << client->name << ":\n";

    // Simple questions to evaluate risk tolerance
    riskScore += getValidatedInput("how comfortable are you with market fluctuations? (1 = not comfortable, 10 = very comfortable): ");
    riskScore += getValidatedInput("What is your investment time horizon? (1 = less than 1 year, 10 = more than 10 years): ");
    riskScore += getValidatedInput("How would you react if your investments dropped 20% in a short time? (1 = panic, 10 = hold steady): ");

    // Calculate average risk score
    riskScore /= 3;  // Simplifying the risk score calculation

    // Output risk profile
    if (riskScore <= 4)
    {
        cout << "Risk Profile: Low Risk Tolerance.\n";
    } else if (riskScore <= 7)
    {
        cout << "Risk Profile: Medium Risk Tolerance.\n";
    } else {
        cout << "Risk Profile: High Risk Tolerance.\n";
    }

    return riskScore;  // Return the calculated risk score
}


void GenerateInvestmentRecommendation(const unique_ptr<Client>& client, int riskScore) {
    cout << "\nGenerating Investment Recommendations for " << client->name << "...\n";

    // Calculate the available savings for investment
    double totalExpenses = 0;
    for (int i = 0; i < 12; ++i)
    {
        totalExpenses += client->expenses[i];
    }
    double savings = client->income - totalExpenses;

    // Open the file that will store the recommended strategies
    ofstream outFile("clientData.txt", ios::app);
    if (!outFile.is_open())
    {
        cout << "Error: Could not save recommendations to file.\n";
        return;
    }

    // Write the recommendations to the file
    outFile << "\nInvestment Recommendations for " << client->name << ":\n";

    /*recommende strategies based on the risk tolerance
     and save them in a file*/

    if (riskScore <= 4)
    {
        cout << "Risk Profile: Low Risk Tolerance\n";
        cout << "Recommended Investment Strategy: \n";
        cout << "- 70% in Government Bonds or Fixed Deposits\n";
        cout << "- 20% in Mutual Funds\n";
        cout << "- 10% in High-Yield Savings Accounts\n";

        // Write to file
        outFile << "Risk Profile: Low Risk Tolerance\n";
        outFile << "Recommended Investment Strategy:\n";
        outFile << "- 70% in Government Bonds or Fixed Deposits\n";
        outFile << "- 20% in Mutual Funds\n";
        outFile << "- 10% in High-Yield Savings Accounts\n";
    }
    else if (riskScore <= 7)
    {
        cout << "Risk Profile: Medium Risk Tolerance\n";
        cout << "Recommended Investment Strategy: \n";
        cout << "- 50% in Stocks\n";
        cout << "- 30% in Bonds or Mutual Funds\n";
        cout << "- 20% in Real Estate or ETFs\n";

        // Write the recommended strategies to a file so that the user can access this information again
        outFile << "Risk Profile: Medium Risk Tolerance\n";
        outFile << "Recommended Investment Strategy:\n";
        outFile << "- 50% in Stocks\n";
        outFile << "- 30% in Bonds or Mutual Funds\n";
        outFile << "- 20% in Real Estate or ETFs\n";
    }
    else
    {
        cout << "Risk Profile: High Risk Tolerance\n";
        cout << "Recommended Investment Strategy: \n";
        cout << "- 70% in Stocks or Cryptocurrency\n";
        cout << "- 20% in Real Estate or ETFs\n";
        cout << "- 10% in High-Risk Mutual Funds\n";

        // Write to file
        outFile << "Risk Profile: High Risk Tolerance\n";
        outFile << "Recommended Investment Strategy:\n";
        outFile << "- 70% in Stocks or Cryptocurrency\n";
        outFile << "- 20% in Real Estate or ETFs\n";
        outFile << "- 10% in High-Risk Mutual Funds\n";
    }

    // Display and save available savings for investment
    cout << "Available Savings for Investment: R" << savings << endl;
    outFile << "Available Savings for Investment: R" << savings << "\n\n";

    // Close the file
    outFile.close();
}

// Function to view the report from the saved file for a specific client
void ViewReport()
{
    string line;
    ifstream inFile("clientData.txt");//creating an object to read the file

    // Check if the file exists and is open
    if (!inFile.is_open())
    {
        cout << "Error: Could not open the report file.\n";
        return;
    }

    cout << "\n--- Client Financial Report ---\n";

    // Read and display the file contents line by line
    while (getline(inFile, line))
    {
        cout << line << endl;
    }

    // Close the file after reading
    inFile.close();
}

//function to read all the information from the file and display it
void ViewReport(const string& clientName)
{
    string line;//declaring  string that will hold the data that is read from the file
    ifstream inFile("clientData.txt");
    bool clientFound = false;

    if (!inFile.is_open())
    {
        cout << "Error: Could not open the report file.\n";
        return;
    }

    cout << "\n--- Report for Client: " << clientName << " ---\n";

    // Read the file line by line and search for the client
    while (getline(inFile, line))
    {
        if (line.find("Client: " + clientName) != string::npos) {
            // Client found, start displaying the report in a tabular format
            clientFound = true;

            // Table header for client financial information
            cout << "\nClient Financial Information:\n";
            cout << "======================================================================\n";
            cout << left << setw(20) << "Client Name"
                 << setw(8) << "Age"
                 << setw(15) << "Income"
                 << setw(15) << "Expenses"
                 << setw(15) << "Savings" << endl;
            cout << "---------------------------------------------------------------------\n";

            // Assuming the client data is on the following lines in a known format:
            string clientNameFromFile;
            int age = 0;
            double income = 0, expenses = 0, savings = 0;

            // Retrieve client data (name, age, income, expenses, and savings) from the file
            clientNameFromFile = clientName;  // Name is already found

            // Read the next line for Age
            getline(inFile, line);
            try
            {
                age = stoi(line.substr(line.find(": ") + 2));  // Extracting age
            } catch (const std::invalid_argument&) {
                cout << "Error: Invalid data for Age.\n";
                return;
            }

            // Read the next line for Income
            getline(inFile, line);
            try
            {
                // Remove the "R" symbol and convert the rest to double
                string incomeStr = line.substr(line.find(": R") + 3);  // Extracting numeric part after "R"
                income = stod(incomeStr);
            } catch (const std::invalid_argument&) {
                cout << "Error: Invalid data for Income.\n";
                return;
            }

            // Read the next line for Expenses
            getline(inFile, line);
            try
            {
                // Remove the "R" symbol and convert the rest to double
                string expensesStr = line.substr(line.find(": R") + 3);  // Extracting numeric part after "R"
                expenses = stod(expensesStr);
            } catch (const std::invalid_argument&) {
                cout << "Error: Invalid data for Expenses.\n";
                return;
            }

            // Read the next line for Savings
            getline(inFile, line);
            try
            {
                // Remove the "R" symbol and convert the rest to double
                string savingsStr = line.substr(line.find(": R") + 3);  // Extracting numeric part after "R"
                savings = stod(savingsStr);
            } catch (const std::invalid_argument&) {
                cout << "Error: Invalid data for Savings.\n";
                return;
            }

            // Display the client financial info in a table
            cout << left << setw(20) << clientNameFromFile
                 << setw(8)  << age
                 << "R" << setw(12) << fixed << setprecision(2) << income
                 << "R" <<setw(13) << fixed << setprecision(2) << expenses
                 << "R" <<setw(13) << fixed << setprecision(2) << savings
                 << endl;

            // Now, continue to find and display investment recommendations in a tabular form
            cout << "\nInvestment Recommendations:\n";
            cout << "============================================================\n";
            cout << left << setw(30) << "Investment Strategy"
                 << setw(20) << "Allocation" << endl;
            cout << "------------------------------------------------------------\n";

            while (getline(inFile, line)) {
                if (line.find("Risk Profile:") != string::npos)
                {
                    // Display the Risk Profile
                    cout << line << endl;
                }
                else if (line.find("Recommended Investment Strategy") != string::npos)
                {
                    // Display the recommended strategies
                    while (getline(inFile, line) && line.substr(0, 2) == "- ") {
                        cout << left << setw(30) << line << setw(20) << "" << endl;
                    }
                    break;  // Stop after reading investment recommendations
                }
            }

            break; // Stop after finding and displaying the entire client's report
        }
    }

    if (!clientFound)
    {
        cout << "Client not found in the report.\n";
    }

    inFile.close();
}

//a void function to display the terms and conditions
//it is void since it will execute and terminate
void ShowTermsAndConditions()
{
    cout << "Terms and Conditions\n";
    cout << "===============================================================================================================================================\n";
    cout << endl;
    cout << "   By using this program, you agree to the following terms...\n";
    cout << endl;

    cout << "1. The Program provides budgeting tools, risk assessment, and investment recommendations based on user input for informational purposes only\n";
    cout << "2. The system does not offer professional financial, investment, or legal advice.\n";
    cout << "3. he developers of the Program are not liable for any damages, including financial losses or property damage, resulting from its use.\n";
    cout << "4. The Program stores user financial data, won't share it without consent unless required by law, but users assume the risk as no system\n.";
    cout << "================================================================================================================================================\n";

    cout << "\nDo you accept the terms and conditions? (y/n): ";
}

//function to cheeck if the user accepted the terms and condirions
//the function is bool function since it will return true or false
//return true if the user accepted the terms and conditions otherwise return false
bool AcceptTermsAndConditions()
{
    char response;
    ShowTermsAndConditions();//calling the function to display the terms and conditions
    cin >> response;

    if (response == 'y' || response == 'Y')
    {
        return true;
    }
    else
    {
        cout << "You must accept the terms and conditions to use this program.\n";
        return false;
    }
}


int main()
{
    //declaration and initialization of my variables
    int choice;
    int riskScore = 0;
    string clientName;
    char addAnotherClient;
    char clientType;  // New or Existing client

    if (!AcceptTermsAndConditions())
    {
        return 0;  // Exit the program if terms are not accepted
    }

    cout << "==============================================================================================" << endl;
    cout << "WELCOME TO THE FINANCIAL ADVISOR PROGRAM !!!! " << endl;
    cout << "==============================================================================================" << endl;
    cout << endl;

    do {
        // Ask if the user is a new client or an existing client
        cout << "Are you a new client or existing client? (n for new, e for existing): ";
        cin >> clientType;

        //unique_ptr is a smart pointer provided by the C++ Standard Library,
        //specifically designed to manage the lifetime of dynamically allocated objects.
        //client is a class in my program holding the user financial information
        //such as users name,age,income and expenses
        unique_ptr<Client> client;


        //using an if statement to cheeck users choice
        if (clientType == 'n' || clientType == 'N')
        {
            //get financial information if the user is new client
            client = EnterClientDetails();
        }
        else if (clientType == 'e' || clientType == 'E')
        {
            // Existing client ask for the client's name
            cout << "Enter your name to retrieve your information: ";
            cin.ignore();
            getline(cin, clientName);//using getline to capture the spaces


            cout << "Welcome back, " << clientName << "!" << endl;
            cout << endl;
        }
        else
        {
            cout << "Invalid option. Please choose 'n' for new client or 'e' for existing client." << endl;
            continue;  // Re-prompt the client type if invalid input
        }

        do {
            // Display the main menu
            cout << "MAIN MENU!!" << endl;
            cout << endl;
            cout << "1. Calculate Budget" << endl;
            cout << "2. Assess Risk" << endl;
            cout << "3. Generate Investment Recommendations" << endl;
            cout << "4. View Report" << endl;
            cout << "5. Exit" << endl;
            cout << endl;
            cout << "Please choose from the menu above: ";
            cin >> choice;
            cout << endl;

            //using a swicth statement to evaluate users choice from the menu

            switch (choice)
            {
            case 1:
                // Calculate the budget for the client
                //skip if no client is not found
                if (client)
                {
                    CalculateBudget(client);
                }
                else
                {
                    cout << "No financial details available for this client.\n";
                }
                cout << endl;
                break;
            case 2:
                //assess risk score using the Assess risk function
                //and display appropriate message if the client details are not captured in a file
                if (client)
                {
                    riskScore = AssessRisk(client);
                }
                else
                {
                    cout << "No financial details available for this client.\n";
                }
                cout << endl;
                break;
            case 3:
                // Generate investment recommendations based on the risk score
                //and save them in a file
                if (client)
                {
                    GenerateInvestmentRecommendation(client, riskScore);
                }
                else
                {
                    cout << "No financial details available for this client.\n";
                }
                cout << endl;
                break;
            case 4:
                //prompt the user to search for a specific client by name or press enter to view all clients information
                cout << "Enter client name to view the report, or press Enter to view all reports: ";
                cin.ignore();
                getline(cin, clientName);

                if (!clientName.empty())
                {
                    ViewReport(clientName);  // View report for a specific client
                }
                else
                {
                    ViewReport();  // View report for all clients
                }
                cout << endl;
                break;
            case 5:
                // Exit the program, break the loop
                cout << "Exiting the program!!" << endl;
                cout << endl;
                addAnotherClient = 'n';  // Set to 'n' to ensure the outer loop also ends

                break;
            default:
                cout << "Invalid choice, please choose from 1-5." << endl;
                cout << endl;
                break;
            }

            // Break the inner loop if the user selects option 5
            if (choice == 5)
            {
                break;  // Exit the inner menu loop
            }

            // Ask if the user wants to return to the menu for the same client
            if (choice != 5)
            {
                cout << "Do you want to choose another option from the menu for this client? (y/n): ";
                cin >> addAnotherClient;
            }

        }
        while (addAnotherClient == 'y' || addAnotherClient == 'Y');  // Loop for menu options

        // Ask if the user wants to add another client only if option 5 was not chosen
        if (choice != 5)
        {
            cout << "Do you want to add another client? (y/n): ";
            cin >> addAnotherClient;
            cout << endl;
        }

    } while (addAnotherClient == 'y' || addAnotherClient == 'Y');  // Loop for adding new clients

    cout << "THANK YOU FOR TRUSTING OUR FINANCIAL PROGRAM. WE HOPE YOU HAD THE BEST EXPERIENCE!" << endl;//displaying the message at the end of the program
    cout << "EVERYTHING FOR THE CUSTOMERS!! NOTHING AGAINST THEM!!" << endl;

    return 0;//the en of the program
}



