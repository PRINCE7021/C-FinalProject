#include <cctype>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

/**
 * Calculates the total electricity bill (in INR) using tiered tariff slabs:
 *   0 - 100 units    : Rs 5 / unit
 *   101 - 200 units  : Rs 7 / unit
 *   201 - 300 units  : Rs 10 / unit
 *   Above 300 units  : Rs 12 / unit
 */
double calculateElectricityBill(long long units) {
    if (units <= 0) {
        return 0.0;
    }
    if (units <= 100) {
        return static_cast<double>(units) * 5.0;
    }
    if (units <= 200) {
        return (100.0 * 5.0) + (static_cast<double>(units - 100) * 7.0);
    }
    if (units <= 300) {
        return (100.0 * 5.0) + (100.0 * 7.0) + (static_cast<double>(units - 200) * 10.0);
    }
    return (100.0 * 5.0) + (100.0 * 7.0) + (100.0 * 10.0) + (static_cast<double>(units - 300) * 12.0);
}

/**
 * Reads a full line from stdin and parses a validated base-10 integer >= minValue.
 * Returns false only on EOF so piped/closed stdin terminates cleanly without looping.
 */
bool readValidatedInteger(const string& prompt, long long& outValue, long long minValue, const string& rangeError) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }

        size_t start = 0;
        while (start < line.size() && isspace(static_cast<unsigned char>(line[start]))) {
            ++start;
        }
        size_t end = line.size();
        while (end > start && isspace(static_cast<unsigned char>(line[end - 1]))) {
            --end;
        }

        string trimmed = line.substr(start, end - start);
        if (trimmed.empty()) {
            cout << "Invalid input! Please enter a valid integer.\n";
            continue;
        }

        try {
            size_t parsedChars = 0;
            long long parsed = stoll(trimmed, &parsedChars, 10);
            if (parsedChars != trimmed.size()) {
                cout << "Invalid input! Please enter digits only.\n";
                continue;
            }
            if (parsed < minValue) {
                cout << rangeError << '\n';
                continue;
            }
            outValue = parsed;
            return true;
        } catch (const invalid_argument&) {
            cout << "Invalid input! Please enter a valid integer.\n";
        } catch (const out_of_range&) {
            cout << "Number is out of supported range! Please enter a smaller value.\n";
        }
    }
}

int main() {
    long long choice = 0;
    long long consumerNumber = 0;
    long long units = 0;

    do {
        cout << "\n===== Electricity Billing System =====";
        cout << "\n1. Generate Bill";
        cout << "\n2. Exit";

        if (!readValidatedInteger("\nEnter your choice: ", choice, 1, "Invalid Choice! Please enter 1 or 2.")) {
            cout << "\nInput stream closed. Exiting Program...\n";
            break;
        }

        switch (choice) {
            case 1: {
                if (!readValidatedInteger("\nEnter Consumer Number: ", consumerNumber, 1,
                                          "Invalid Consumer Number! Must be a positive integer.")) {
                    cout << "\nInput stream closed. Exiting Program...\n";
                    return 0;
                }

                if (!readValidatedInteger("Enter Units Consumed: ", units, 0,
                                          "Invalid Units! Units consumed cannot be negative.")) {
                    cout << "\nInput stream closed. Exiting Program...\n";
                    return 0;
                }

                double bill = calculateElectricityBill(units);

                cout << "\nConsumer Number: " << consumerNumber;
                cout << "\nUnits Consumed: " << units;
                cout << fixed << setprecision(2);
                cout << "\nTotal Bill Amount: Rs " << bill << endl;
                break;
            }

            case 2:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice! Please enter 1 or 2.\n";
                break;
        }
    } while (choice != 2);

    return 0;
}
