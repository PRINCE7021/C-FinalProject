#include <iostream>
using namespace std;

int main() {

    int choice;            // Variable to store menu choice
    int consumerNumber;    // Variable to store consumer number
    int units;             // Variable to store units consumed
    float bill = 0;        // Variable to store calculated bill amount

    // Menu-driven program using do-while loop
    do {
        cout << "\n===== Electricity Billing System =====";
        cout << "\n1. Generate Bill";
        cout << "\n2. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                // Taking consumer details as input
                cout << "\nEnter Consumer Number: ";
                cin >> consumerNumber;

                cout << "Enter Units Consumed: ";
                cin >> units;

                // Applying tariff slab conditions to calculate bill
                if(units <= 100) {
                    bill = units * 5;  // ₹5 per unit for first 100 units
                }
                else if(units <= 200) {
                    // ₹5 for first 100 units + ₹7 for remaining units
                    bill = (100 * 5) + ((units - 100) * 7);
                }
                else if(units <= 300) {
                    // ₹5 for first 100 + ₹7 for next 100 + ₹10 for remaining
                    bill = (100 * 5) + (100 * 7) + ((units - 200) * 10);
                }
                else {
                    // ₹5 for first 100 + ₹7 for next 100 + ₹10 for next 100 + ₹12 above 300
                    bill = (100 * 5) + (100 * 7) + (100 * 10) + ((units - 300) * 12);
                }

                // Displaying bill details
                cout << "\nConsumer Number: " << consumerNumber;
                cout << "\nUnits Consumed: " << units;
                cout << "\nTotal Bill Amount: Rs " << bill << endl;

                break;

            case 2:
                // Exit message
                cout << "\nExiting Program...";
                break;

            default:
                // If user enters invalid choice
                cout << "\nInvalid Choice!";
        }

    } while(choice != 2);  // Loop continues until user chooses Exit

    return 0;  // End of program
}