#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

//struct to store customer details
struct customer {
	string name = "Guest";
	string phone = "-";
	bool isMember = false;
};

void displaySchedule(); //module 1 function prototype
void customerIdentification(customer& cust);
void registerMember();
bool loginMember(customer& cust);

/* ============================
     SEATING MODULE - ALIYA
============================ */
const int SEAT_ROW = 10, SEAT_COL = 10, MAX_PAX = 20;

struct SEAT {
    char row;
    int col;
};

void seatingModule();
void seatsReadWriteFile(string action, int selectedMovie, int seatsAvailability[][SEAT_COL]);
void displaySeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax);
bool chooseSeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax);
int confirmSeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax, int selectedMovie);
// ================================

int main()
{
	int choice = 0;
	customer currentCustomer; //store current customer info

	do {
		cout << "=====================================" << endl;
		cout << "       CINEMA TICKETING SYSTEM       " << endl;
		cout << "=====================================" << endl;
		cout << "Current User: " << currentCustomer.name
			<< (currentCustomer.isMember ? " (Member)" : " (Guest)") << endl;
		cout << "-------------------------------------" << endl;
		cout << "1. Display Movie Schedule" << endl;
		cout << "2. Select Customer" << endl;
		cout << "3. Reserve Seats" << endl;
		cout << "4. Calculate Ticket Price" << endl;
		cout << "5. Generate Receipt & Save Sales " << endl;
		cout << "6. Exit Program" << endl;
		cout << "\nEnter your choice (1-6): ";
		cin >> choice;

		switch (choice) {
		case 1: displaySchedule();
			break;
		case 2:
			customerIdentification(currentCustomer);
			break;
        case 3: seatingModule();
            break;

			break;
		case 4: //member3

			break;
		case 5://member4

			break;
		case 6:
			cout << "Thank you! Goodbye!" << endl;
			break;
		default:
			cout << "Invalid choice! Please enter 1-5" << endl;
		}


	} while (choice != 5);

	return 0;

}

//Module 1 function: Display schedule from text file
void displaySchedule() {
	ifstream inFile("movie_schedule.txt");
	if (!inFile) {
		cout << "Error opening movie_schedule.txt!" << endl;
		return;
	}

	string title, time;
	double price;

	cout << "-------------------------------------" << endl;
	cout << setw(15) << "Movie" << setw(12) << "Time" << setw(10) << "Price" << endl;
	cout << "-------------------------------------" << endl;

	while (inFile >> title >> time >> price) {
		cout << setw(15) << title << setw(12) << time << setw(10) << price << endl;
	}
	cout << "-------------------------------------" << endl;

	inFile.close();
}

//Module 1 function: Menu for login/register/guest
void customerIdentification(customer& cust) {
	int option = 0;
	cout << "-------------------------------------" << endl;
	cout << "       CUSTOMER IDENTIFICATION       " << endl;
	cout << "-------------------------------------" << endl;
	cout << "1. Login Existing Member" << endl;
	cout << "2. Register New Member" << endl;
	cout << "3. Continue as Guest" << endl;
	cout << "\nEnter choice (1-3): ";
	cin >> option;

	if (option == 1) {
		if (loginMember(cust)) {
			cout << "\nWelcome back, " << cust.name << "!" << endl;
		}
		else {
			cout << "\nMember record not found! Continuing as Guest" << endl;
			cust.name = "Guest";
			cust.phone = "-";
			cust.isMember = false;
		}
	}
	else if (option == 2) {
		registerMember();
		cout << "\nRegistration successful! Please login as Member" << endl;
	}
	else {
		cust.name = "Guest";
		cust.phone = "-";
		cust.isMember = false;
		cout << "Continuing as Guest" << endl;

	}
}

//Save new member into members.txt
void registerMember() {
	ofstream outFile("members.txt", ios::app);
	string name, phone;
	cout << "Enter Name: ";
	cin >> name;
	cout << "Enter phone number: ";
	cin >> phone;

	outFile << name << " " << phone << endl;
	outFile.close();
}

bool loginMember(customer& cust) {
	ifstream inFile("members.txt");
	if (!inFile) return false;

	string searchPhone, name, phone;
	cout << "Enter Registered Phone Number: ";
	cin >> searchPhone;

	while (inFile >> name >> phone) {
		if (phone == searchPhone) {
			cust.name = name;
			cust.phone = phone;
			cust.isMember = true;
			inFile.close();
			return true;
		}
	}
	inFile.close();
	return false;
}

/* ============================
     SEATING MODULE - ALIYA
============================ */

void seatingModule() {
    int seatsAvailability[SEAT_ROW][SEAT_COL] = { 0 }; // 0 = available, 1 = booked
    SEAT selectedSeats[MAX_PAX];
    int selectedMovie = 1; // test only, replace with actual movie selection later
    int pax = 2; // test only, replace with actual pax later

    seatsReadWriteFile("read", selectedMovie, seatsAvailability);

    int status = 0; // 0 = back to menu, 1 = confirmed, 2 = retry selection
    do {
        displaySeating(seatsAvailability, selectedSeats, 0);

        bool completed = chooseSeating(seatsAvailability, selectedSeats, pax);
        if (!completed) {
            system("cls");
            cout << "Returning to main menu..." << endl;
            return;
        }

        status = confirmSeating(seatsAvailability, selectedSeats, pax, selectedMovie);

    } while (status == 2);
}

void seatsReadWriteFile(string action, int selectedMovie, int seatsAvailability[][SEAT_COL]) {
    string filename = "txt/seats_M0" + to_string(selectedMovie) + ".txt";

    if (action == "read") {
        ifstream inFile(filename);
        if (!inFile) {
            cout << "\033[31mError: Could not open " << filename << "!\033[0m\n";
            return;
        }
        for (int row = 0; row < SEAT_ROW; row++) {
            for (int col = 0; col < SEAT_COL; col++) {
                inFile >> seatsAvailability[row][col];
            }
        }
        inFile.close();
    }
    else if (action == "write") {
        ofstream outFile(filename);
        if (!outFile) {
            cout << "\033[31mError: Could not open " << filename << "!\033[0m\n";
            return;
        }
        for (int row = 0; row < SEAT_ROW; row++) {
            for (int col = 0; col < SEAT_COL; col++) {
                outFile << seatsAvailability[row][col] << " ";
            }
            outFile << endl;
        }
        outFile.close();
    }
}

void displaySeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax) {
    system("cls");

    // screen
    cout << setfill(' ') << setw(17) << "" << setfill('=') << setw(39) << "" << endl;
    cout << setfill(' ') << setw(44) << "( S C R E E N )" << endl;
    cout << setfill(' ') << setw(17) << "" << setfill('=') << setw(39) << "" << endl << endl;
    cout << setfill(' ');

    // display col list
    for (int i = 0; i < SEAT_COL; i++) {
        if (i == 2 || i == 8)
            cout << setw(4) << "";
        cout << setw(6) << i + 1;
    }
    cout << endl;

    // display seating grid
    for (int row = 0; row < SEAT_ROW; row++) {
        char rowLabel = static_cast<char>(row + 'A'); // convert row index (0-9) to letter (A-J) using ASCII
        cout << rowLabel;

        for (int col = 0; col < SEAT_COL; col++) {
            if (col == 2 || col == 8)
                cout << setw(4) << "";

            // check if this seat is currently selected by the user
            bool isSelected = false;
            for (int i = 0; i < pax; i++) {
                if (selectedSeats[i].row == rowLabel && selectedSeats[i].col == (col + 1)) {
                    isSelected = true;
                    break;
                }
            }

            if (isSelected)
                cout << "\033[33m" << setw(6) << "[S]" << "\033[0m"; // Yellow: Selected
            else if (seatsAvailability[row][col] == 0)
                cout << "\033[32m" << setw(6) << "[ ]" << "\033[0m"; // Green: Available
            else
                cout << "\033[31m" << setw(6) << "[X]" << "\033[0m"; // Red: Booked
        }
        cout << setw(4) << rowLabel << endl;
    }

    cout << endl;
    cout << setw(75) << setfill('-') << "" << endl;
    cout << setw(56) << setfill(' ') << "[ ] = Available | [X] = Booked | [S] = Selected" << endl;
    cout << setw(75) << setfill('-') << "" << endl;
    cout << "\033[3mEnter 0 to return to main menu.\033[0m" << endl;
    cout << setw(75) << setfill('-') << "" << setfill(' ') << endl;
}

bool chooseSeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax) {
    string input;
    bool seatSelected[SEAT_ROW][SEAT_COL] = { false };

    for (int index = 0; index < pax; index++) {
        // Enter Row
        cout << "\nSeat " << index + 1 << " - Enter Row (A-J) : ";
        cin >> input;

        if (input == "0")
            return false;

        input[0] = toupper(input[0]);

        while (!(input.length() == 1 && input[0] >= 'A' && input[0] <= 'J')) {
            cout << "\033[31mInvalid row!\033[0m Please enter again (A-J only): ";
            cin >> input;
            if (input == "0")
                return false;
            input[0] = toupper(input[0]);
        }

        char row = input[0];

        // Enter Column
        cout << "Seat " << index + 1 << " - Enter Col (1-10) : ";
        cin >> input;

        if (input == "0")
            return false;

        while (!(input == "10" || (input.length() == 1 && input[0] >= '1' && input[0] <= '9'))) {
            cout << "\033[31mInvalid column!\033[0m Please enter again (1-10 only): ";
            cin >> input;
            if (input == "0")
                return false;
        }

        int col = (input == "10") ? 10 : (input[0] - '0');

        // Convert 'A'-'J' to 0-9 and 1-10 to 0-9
        int rowIndex = row - 'A';
        int colIndex = col - 1;

        // Check if already booked in file
        if (seatsAvailability[rowIndex][colIndex] == 1) {
            cout << "\033[31mSeat " << row << col << " is already booked! Please choose a different seat.\033[0m\n";
            index--;
            continue;
        }

        // Check if already selected during this session
        if (seatSelected[rowIndex][colIndex]) {
            cout << "\033[31mYou already selected seat " << row << col << "! Please choose a different seat.\033[0m\n";
            index--;
            continue;
        }

        seatSelected[rowIndex][colIndex] = true;
        selectedSeats[index].row = row;
        selectedSeats[index].col = col;
    }

    return true;
}

int confirmSeating(int seatsAvailability[][SEAT_COL], SEAT selectedSeats[], int pax, int selectedMovie) {
    string confirm;

    displaySeating(seatsAvailability, selectedSeats, pax);

    cout << "\nYou have selected the following seats:\n";
    for (int i = 0; i < pax; i++) {
        cout << "Seat " << i + 1 << ": \033[33m" << selectedSeats[i].row << selectedSeats[i].col << "\033[0m" << endl;
    }

    cout << "\nConfirm booking? (1 = Yes, 2 = No): ";
    cin >> confirm;

    while (confirm != "1" && confirm != "2" && confirm != "0") {
        cout << "\033[31mInvalid input!\033[0m Please enter again (1 = Yes, 2 = No): ";
        cin >> confirm;
    }

    if (confirm == "0") {
        system("cls");
        cout << "Returning to main menu..." << endl;
        return 0;
    }

    if (confirm == "2") {
        cout << "\033[33mSelection cancelled.\033[0m\n" << endl;
        system("pause");
        return 2; // retry selection
    }

    // Save booked seats to array and file
    for (int i = 0; i < pax; i++) {
        int rowId = selectedSeats[i].row - 'A';
        int colId = selectedSeats[i].col - 1;
        seatsAvailability[rowId][colId] = 1;
    }

    seatsReadWriteFile("write", selectedMovie, seatsAvailability);
    displaySeating(seatsAvailability, selectedSeats, 0);

    cout << "\033[32mBooking confirmed!\033[0m\n" << endl;
    system("pause");
    system("cls");
    return 1;
}