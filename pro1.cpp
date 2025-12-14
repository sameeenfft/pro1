#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <ctime>
#include <stdexcept>

using namespace std;

struct Vehicle {
    string plate;
    string entryTime;
    string exitTime;
    string duration;
    string cost;
};
const int MAX_VEHICLES = 1000;
Vehicle car[MAX_VEHICLES];
int currentCount = 0;
int count = 0;
int capacity = 1000;
double hourlyRate = 10.0;

void menu() {
    cout << "\n--- Parking Management System ---\n";
    cout << "1. Entry the vehicle\n";
    cout << "2. Exit the vehicle\n";
    cout << "3. Show the parking status\n";
    cout << "4. Search vehicle\n";
    cout << "5. List of vehicles in parking\n";
    cout << "6. Reporting\n";
    cout << "7. Settings\n";
    cout << "0. Exit program\n";
    cout << "Enter the desired option: ";
}

bool isValidPlate(string& plate) {
    if (plate.length() != 6) return false;
    if (!isdigit(plate[0]) || !isdigit(plate[1]) || !isalpha(plate[2])
        || !isdigit(plate[3]) || !isdigit(plate[4]) || !isdigit(plate[5])) {
        return false;
    }
    return true;
}

string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);

    tm localTime;
    localtime_r(&timeNow, &localTime);

    char buffer[100];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);
    return string(buffer);
}


string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

void loadData() {
    ifstream file("parking.txt");
    if (!file) {
        cout << "Unable to open file for reading!" << endl;
        return;
    }

    currentCount = 0; // Reset currentCount before loading
    string line;

    while (getline(file, line) && currentCount < MAX_VEHICLES) {
        istringstream iss(line);
        string plate, entryTime, exitTime, duration, cost;

        getline(iss, plate, ';');
        getline(iss, entryTime, ';');
        getline(iss, exitTime, ';');
        getline(iss, duration, ';');
        getline(iss, cost, ';');

        car[currentCount++] = { plate, entryTime, exitTime, duration, cost };
    }

    file.close();
}

void saveEntry( string& plate) {
    if (currentCount >= MAX_VEHICLES) {
        cout << "Parking is full!\n";
        return;
    }

    string entryTime = getCurrentTime();
    car[currentCount] = { plate, entryTime, "", "", "" };

    ofstream file("parking.txt", ios::app);
    file << plate << ";" << entryTime << ";;;;\n";
    file.close();
    currentCount++;

     // Increment count after saving
    cout << "Vehicle entered at: " << entryTime << endl;
}

void saveExit(string& plate) {
    bool vehicleFound = false;
    plate = trim(plate);

    loadData(); // Load data from file

    for (int i = 0; i < currentCount; i++) {
        if (car[i].plate == plate && car[i].exitTime.empty()) {
            vehicleFound = true;

            string exitTime = getCurrentTime();
            car[i].exitTime = exitTime;

            struct tm tmEntry = {}, tmExit = {};
            istringstream(car[i].entryTime) >> get_time(&tmEntry, "%Y-%m-%d %H:%M:%S");
            istringstream(exitTime) >> get_time(&tmExit, "%Y-%m-%d %H:%M:%S");

            auto duration = chrono::duration_cast<chrono::hours>(
                chrono::system_clock::from_time_t(mktime(&tmExit)) -
                chrono::system_clock::from_time_t(mktime(&tmEntry))
            );

            car[i].duration = to_string(duration.count()) + " hours";

            double totalCost = (duration.count() <= 1) ? hourlyRate : hourlyRate + (duration.count() - 1) * hourlyRate;
            car[i].cost = to_string(totalCost);

            // Update the file with the new information
            ofstream file("parking.txt");
            for (int j = 0; j < currentCount; j++) {
                file << car[j].plate << ";" << car[j].entryTime << ";"
                    << car[j].exitTime << ";" << car[j].duration << ";"
                    << car[j].cost << ";\n";
            }
            file.close();

            cout << "Vehicle exited at: " << exitTime << endl;
            cout << "Total cost: " << totalCost << endl;
            return;
        }
    }

    if (!vehicleFound) {
        cout << "Vehicle not found or already exited!" << endl;
    }
}

void showParkingStatus() {
    loadData();

    if (currentCount == 0) {
        cout << "No vehicles in parking.\n";
        return;
    }

   
    for (int i = 0; i < currentCount; i++) {
        cout << left << setw(15) << car[i].plate
            << setw(20) << car[i].entryTime
            << setw(20) << car[i].exitTime
            << setw(20) << car[i].duration
            << setw(10) << car[i].cost
            << endl;
    }
}

void searchVehicle( string& plate) {
    loadData();


    for (int i = 0; i < currentCount; i++) {
        if (car[i].plate == plate) {
            cout << "Vehicle found: \n";
            cout << "Plate: " << car[i].plate
                << ", Entry Time: " << car[i].entryTime
                << ", Exit Time: " << car[i].exitTime
                << ", Duration: " << car[i].duration
                << ", Cost: " << car[i].cost
                << endl;
            return;
        }
    }

    cout << "Vehicle not found!\n";
}

/*void listVehicles() {
    loadData();

    if (currentCount == 0) {
        cout << "No vehicles in parking.\n";
        return;
    }

    cout << "List of vehicles in parking:\n";

    for (int i = 0; i < currentCount; i++) {
        cout << car[i].plate << endl;
    }
}*/

void listVehicles() {
    loadData();

    if (currentCount == 0) {
        cout << "No vehicles in parking.\n";
        return;
    }


    cout << "List of vehicles in parking:\n";

    for (int i = 0; i < currentCount; i++)
    {
        if (car[i].exitTime.empty())
            cout << car[i].plate <<car[i].entryTime<< endl;    }
}




void loadSettings() {
    ifstream settingsFile("settings.txt");
    if (!settingsFile)
    {
        cout << "Unable to open file for reading!" << endl;
        return;
    }


    string line;
    while (getline(settingsFile, line)) {
        if (line.find("Capacity:") != string::npos) {
            capacity = stoi(line.substr(line.find(":") + 1));
        }
        else if (line.find("Hourly Rate:") != string::npos) {
            hourlyRate = stod(line.substr(line.find(":") + 1));
        }
    }
    settingsFile.close();
}
void settings() {
    cout << "Enter parking capacity: ";
    cin >> capacity;

    cout << "Enter hourly rate: ";
    cin >> hourlyRate;

    ofstream settingsFile("settings.txt");
    settingsFile << "Capacity: " << capacity << "\n";
    settingsFile << "Hourly Rate: " << hourlyRate << "\n";
    settingsFile.close();

    cout << "Settings saved.\n";
}

void reportingmenu()
{
    cout << "1.daily reports" << endl;
    cout << "2.weekly reports" << endl;
    cout << "3.monthly reports" << endl;
    cout << "4.traveled vehicles" << endl;
}


int main() {
    while (true) {


        menu();
        string choice;
        getline(cin >> ws, choice);


        while (true) {

            try {

                int option = stoi(choice);
                if (option >= 0 && option <= 7) {
                    switch (option) {


                    case 0:
                        cout << "Exiting program. Goodbye!\n";
                        return 0;



                    case 1: {
                        string plate;
                        cout << "Enter vehicle plate: ";
                        getline(cin >> ws, plate);
                        if (isValidPlate(plate)) {
                            saveEntry(plate);
                        }
                        else {
                            cout << "Invalid plate format!\n";
                        }
                        break;
                    }



                    case 2: {
                        string plate;
                        cout << "Enter vehicle plate to exit: ";
                        getline(cin >> ws, plate);
                        if (isValidPlate(plate)) {
                            saveExit(plate);
                        }
                        else {
                            cout << "Invalid plate format!\n";
                        }
                        break;
                    }


                    case 3:
                        showParkingStatus();
                        break;



                    case 4: {
                        string plate;
                        cout << "Enter vehicle plate to search: ";
                        getline(cin >> ws, plate);
                        searchVehicle(plate);
                        break;
                    }


                    case 5:
                        listVehicles();
                        break;


                    case 6:
                    {
                        string choice1;
                        reportingmenu();
                        getline(cin >> ws, choice1);
                        int option1 = stoi(choice1);
                        if (option1 > 0 && option1 <= 4) {
                            switch (option1) {
                            case 1:
                            {
                            }
                            case 2:
                            {
                            }
                            case 3:
                            {
                            }
                            case 4:
                            {
                            }
                            }
                        }
                        else
                        {
                            cout << "Invalid choice! Please enter a number between 0 and 7.\n";
                            cout << "Enter the desired option: ";
                            getline(cin >> ws, choice);
                        }





                        } break;
                    case 7:
                        settings();
                        break;
                    }
                    break;
                }
                else {
                    cout << "Invalid choice! Please enter a number between 0 and 7.\n";
                    cout << "Enter the desired option: ";
                    getline(cin >> ws, choice);
                }
            }
            catch (invalid_argument&) {
                cout << "Invalid input! Please enter a number.\n";
                cout << "Enter the desired option: ";
                getline(cin >> ws, choice);
            }
        }
    }
}
