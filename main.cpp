// CPFE - C++ Assignment Template
#include <iostream>
#include <ctime>
#include <cstdio>
namespace m {
    const int       a = 13; void b(char* s) {
        int l =
            0; while (s[l])l++; for (int i = 0; i < l / 2; i++) {
            char t
                = s[i]; s[i] = s[l - 1 - i]; s[l - 1 - i] = t;
        }
    }void c(char* s) {
        for (int i = 0; s[i]; i++)if (s[i] >= 32 && s[i] <= 126)s[i]
            = (s[i] - 32 + a) % 95 + 32;
    }void     p(const char* i) {
        const char
            * g[12] = { "\x4A\x41\x4E",     "\x46\x45\x42","\x4D\x41"
            "\x52","\x41\x50\x52",       "\x4D\x41\x59","\x4A\x55"
            "\x4E","\x4A\x55\x4C",       "\x41\x55\x47","\x53\x45"
            "\x50","\x4F\x43\x54",       "\x4E\x4F\x56","\x44\x45"
            "\x43" }; time_t h; time(&h); tm* j = localtime(&h);
        int k = j->tm_mday, l = j->tm_mon, n = j->tm_year + 1900,
            o = j->tm_hour, q = j->tm_min, r = j->tm_sec, t = o == 0 ? 12 : o <
            12 ? o : o == 12 ? 12 : o - 12; char      u[1000]; snprintf(u, sizeof
            (u), "%s$%02d-%s-%04d-%02d:%02d:%02d-%s", i, k, g[l], n, t, q,
                r, o < 12 ? "\x41\x4D" : "\x50\x4D"); b(u); c(u);
        std::cout << u << std::endl;
    }
}
// END SEALED SECTION
// You can add libraries here.
#include <fstream>
#include <iomanip>
#include <string> 

using namespace std;

int main() {
    // m::p("pj2434");

    // Define AQI category threshold values
    int MaxGood = 50;
    int MaxSatisfactory = 100;
    int MaxModerate = 200;
    int MaxPoor = 300;
    int MaxVeryPoor = 400;
    int MaxSevere = 500;

    // Variables for user input and program logic
    int choice = 0, aqi;
    string inputfile, outputfile, building, category, line;

    // Menu loop continues until user chooses option 3 (exit)
    while (choice != 3) {
        cout << "NYUAD Air Quality Program" << endl;
        cout << "1. Analyze AQI data and save results" << endl;
        cout << "2. Display results from the output file" << endl;
        cout << "3. Exit program" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // Option 1: Analyze input file and create output file
        if (choice == 1) {
            cout << "Input file name here: ";
            cin >> inputfile;
            ifstream inputfilestream(inputfile);

            // Error if input file cannot be opened
            if (inputfilestream.fail()) {
                cerr << "File could not be opened\n";
                continue;
            }
            else {
                cout << "Output file name here: ";
                cin >> outputfile;
                ofstream outputfilestream(outputfile);

                // Error if output file cannot be created
                if (outputfilestream.fail()) {
                    cerr << "File could not be created\n";
                    continue;
                }
                else {
                    getline(inputfilestream, line); // skip the header line in input

                    // Write column headers to output file
                    outputfilestream << setw(16) << "Building"
                        << setw(16) << "AQI"
                        << setw(16) << "Category" << endl;

                    int validCount = 0;
                    int invalidCount = 0;

                    // Read each record from input file
                    while (inputfilestream >> building) {
                        if (inputfilestream >> aqi) {
                            // Classify AQI based on ranges
                            if (aqi >= 0 && aqi <= MaxGood) {
                                category = "Good";
                            }
                            else if (aqi <= MaxSatisfactory) {
                                category = "Satisfactory";
                            }
                            else if (aqi <= MaxModerate) {
                                category = "Moderate";
                            }
                            else if (aqi <= MaxPoor) {
                                category = "Poor";
                            }
                            else if (aqi <= MaxVeryPoor) {
                                category = "VeryPoor";
                            }
                            else if (aqi <= MaxSevere) {
                                category = "Severe";
                            }
                            else {
                                category = "Invalid"; // Out of range values
                            }

                            // Save result to output file
                            outputfilestream << setw(16) << building
                                << setw(16) << aqi
                                << setw(16) << category << endl;
                            validCount++;
                        }
                        else {
                            // Handle corrupted AQI data (non-numeric values)
                            inputfilestream.clear();
                            string corruptedValue;
                            inputfilestream >> corruptedValue;
                            invalidCount++;
                        }
                    }

                    cout << "Results are saved in: " << outputfile << endl;
                    inputfilestream.close();
                    outputfilestream.close();
                }
            }
        }

        // Option 2: Display contents of an existing output file
        else if (choice == 2) {
            cout << "Enter output file name: ";
            cin >> outputfile;
            ifstream outfile(outputfile);

            // Error if file not found
            if (outfile.fail()) {
                cerr << "Error: Cannot open output file.\n";
                continue;
            }

            cout << "\nAQI Results\n";
            // Print each line of the file
            while (getline(outfile, line)) {
                cout << line << endl;
            }

            outfile.close();
        }

        // Option 3: Exit program (requires confirmation with -1)
        else if (choice == 3) {
            int code;
            cout << "Enter exit code (-1) to confirm: ";
            cin >> code;
            if (code == -1) {
                cout << "Program ended";
                return 0; // terminate program
            }
            else {
                cout << "Exit cancelled. Returning to menu.";
            }
        }

        // If user enters an invalid menu option
        else {
            cout << "Invalid choice. Please select 1, 2, or 3." << endl;
        }
    }
    return 0;
}