#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

void displaySchedule(); //module 1 function prototype

int main()
{
	int choice = 0;

	do {
		cout << "=====================================" << endl;
		cout << "       CINEMA TICKETING SYSTEM       " << endl;
		cout << "=====================================" << endl;
		cout << "1. Display Movie Schedule" << endl;
		cout << "2. Reserve Seats" << endl;
		cout << "3. Calculate Ticket Price" << endl;
		cout << "4. Generate Receipt & Save Sales " << endl;
		cout << "5. Exit Program" << endl;
		cout << "\nEnter your choice (1-5): ";
		cin >> choice;

		switch (choice) {
		case 1: displaySchedule();
			break;
		case 2: //member2 
			
			break;
		case 3: //member3

			break;
		case 4: //member4

			break;
		case 5:
			cout << "Thank you! Goodbye!" << endl;
			break;
		default:
			cout << "Invalid choice! Please enter 1-5" << endl;
		}


	} while (choice != 5);

	return 0;

}

//Module 1 function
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