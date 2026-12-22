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
void customerIdentification(customer &cust);
void registerMember();
bool loginMember(customer &cust);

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
		case 3: //member2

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

bool loginMember(customer &cust) {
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
