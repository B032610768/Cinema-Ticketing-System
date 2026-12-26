#include <iostream>
#include <limits>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;


/* ============================
     MAIN MODULE - SEN YU
============================ */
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
     PAYMENT MODULE - MIRA
============================ */

struct PricingInfo {
    double subtotal = 0.0;
    double final_total = 0.0;
    int student_discount = 0;
};

struct Booking {
    string name;
    int selectedMovie = 0;
    int pax = 0;
    int kid = 0;
    int adult = 0;
    int senior = 0;
    int student_pax = 0;
    PricingInfo pricing;
};

void customerdetail(Booking& booking, const customer& cust);
void star();
double ticket_type(Booking& booking, bool isMember, int timeInput);
int student(Booking& booking, double& discount_std, int timeInput);
double membership(bool isMember, int student_discount, double before_discount, double after_discount, string customerName);
double peak_hour_surcharge(int currenthour, double total);

/* ============================
     SEATING MODULE - ALIYA
============================ */
const int SEAT_ROW = 10, SEAT_COL = 10;

struct SEAT {
    char row;
    int col;
};

void seatingModule(Booking& booking);
bool selectMovieAndTicket(int& selectedMovie, int& pax);
void seatsReadWriteFile(string action, int selectedMovie, int seatsAvailability[][SEAT_COL]);
void displaySeating(int seatsAvailability[][SEAT_COL]);
bool chooseSeating(int seatsAvailability[][SEAT_COL], SEAT* selectedSeats, int pax);
int confirmSeating(int seatsAvailability[][SEAT_COL], SEAT* selectedSeats, int pax, int selectedMovie);

/* ===================================
     RECEIPT & SALES MODULE -   DANIA
====================================== */

void saveMovieSchedule();
void generateReceipt(const Booking& booking, const customer& cust);
void saveTransaction(const Booking& booking, const customer& cust);
void salesSummary();

int main()
{
    int choice = 0;
    customer currentCustomer; //store current customer info
    Booking booking;
    saveMovieSchedule();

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
        case 3: seatingModule(booking);

            break;
        case 4:
            if (booking.selectedMovie == 0 || booking.pax == 0)
            {
                cout << "Please choose your movie and seats first before proceeding to payment !\n\n";
                break;
            }
            if (booking.selectedMovie != 0 && booking.pax > 0)
            {
                customerdetail(booking, currentCustomer);
            }
            else
            {
                cout << "Booking incomplete. Returning to main menu.\n";
            }
            break;
        case 5: // Module 4
            if (booking.selectedMovie == 0 || booking.pax == 0 ||
                booking.pricing.final_total <= 0)
            {
                cout << "Please complete your booking and payment first!\n";
            }
            else
            {
                generateReceipt(booking, currentCustomer);
                saveTransaction(booking, currentCustomer);
                salesSummary();
                booking = {}; // clear booking values so that old data won't be reused
            }
            break;
        case 6:
            cout << "Thank you! Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice! Please enter 1-6" << endl;
        }


    } while (choice != 6);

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

    cout << "-----------------------------------------------" << endl;
    cout << setw(15) << "Movie" << setw(12) << "Time" << setw(10) << "Price" << endl;
    cout << "-----------------------------------------------" << endl;

    while (inFile >> title >> time >> price) {
        cout << setw(23) << title
            << setw(12) << time
            << setw(12) << fixed << setprecision(2) << price << endl;
    }
    cout << "-----------------------------------------------" << endl;

    inFile.close();
}

void saveMovieSchedule()
{
    ofstream outFile("movie_schedule.txt");

    if (!outFile)
    {
        cout << "Error creating movie_schedule.txt!" << endl;
        return;
    }

    outFile << "La_La_Land 12:00PM 12.00" << endl;
    outFile << "Avengers_Doomsday 01:30PM 16.00" << endl;
    outFile << "Angry_Birds_3 03:00PM 14.00" << endl;
    outFile << "SpiderMan_Brand_New_Day 05:00PM 15.00" << endl;

    outFile.close();

    cout << "Movie schedule saved successfully!" << endl;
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
            ;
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

void seatingModule(Booking& booking) {
    int seatsAvailability[SEAT_ROW][SEAT_COL] = { 0 };
    int selectedMovie, pax;
    bool completed;

    int status = 0; // 0 = back to menu, 1 = confirmed, 2 = retry selection
    do {
        completed = selectMovieAndTicket(selectedMovie, pax);
        if (!completed) {
            system("cls");
            cout << "Returning to main menu..." << endl;
            return;
        }

        SEAT* selectedSeats = new SEAT[pax];

        seatsReadWriteFile("read", selectedMovie, seatsAvailability);

        displaySeating(seatsAvailability);

        completed = chooseSeating(seatsAvailability, selectedSeats, pax);
        if (!completed) {
            delete[] selectedSeats;
            system("cls");
            cout << "Returning to main menu..." << endl;
            return;
        }

        status = confirmSeating(seatsAvailability, selectedSeats, pax, selectedMovie);
        if (status == 1) { // confirmed
            booking.selectedMovie = selectedMovie;
            booking.pax = pax;
        }

        delete[] selectedSeats;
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

bool selectMovieAndTicket(int& selectedMovie, int& pax) {
    int input;
    system("cls");
    displaySchedule();
    cout << setw(47) << setfill('-') << "" << endl;
    cout << "\033[3mEnter 0 to return to main menu.\033[0m" << endl;
    cout << setw(47) << setfill('-') << "" << setfill(' ') << endl;
    cout << "Enter movie title (1-4): ";
    cin >> input;
    while (input != 0 && (input < 1 || input > 4)) {
        cout << "\033[31mInvalid input!\033[0m Please enter again (1-4 only): ";
        cin >> input;
    }
    if (input == 0)
        return false;
    selectedMovie = input;

    cout << "Enter number of tickets: ";
    cin >> input;
    while (input != 0 && input < 1) {
        cout << "\033[31mInvalid input!\033[0m Please enter again (at least 1 ticket): ";
        cin >> input;
    }
    if (input == 0)
        return false;
    pax = input;

    return true;
}

void displaySeating(int seatsAvailability[][SEAT_COL]) {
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

            if (seatsAvailability[row][col] == 2)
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

bool chooseSeating(int seatsAvailability[][SEAT_COL], SEAT* selectedSeats, int pax) {
    string input;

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
        int* seat = &seatsAvailability[rowIndex][colIndex];

        // Check if already booked in file
        if (*seat == 1) {
            cout << "\033[31mSeat " << row << col << " is already booked! Please choose a different seat.\033[0m\n";
            index--;
            continue;
        }

        // Check if already selected during this session
        if (*seat == 2) {
            cout << "\033[31mYou already selected seat " << row << col << "! Please choose a different seat.\033[0m\n";
            index--;
            continue;
        }

        *seat = 2;
        selectedSeats[index].row = row;
        selectedSeats[index].col = col;
    }

    return true;
}

int confirmSeating(int seatsAvailability[][SEAT_COL], SEAT* selectedSeats, int pax, int selectedMovie) {
    string confirm;

    displaySeating(seatsAvailability);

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
    displaySeating(seatsAvailability);

    cout << "\033[32mBooking confirmed!\033[0m\n" << endl;
    system("pause");
    system("cls");
    return 1;
}

/* ============================
     PAYMENT MODULE - MIRA
============================ */

void star()
{
    cout << "**************************************************************************" << endl;
}
void customerdetail(Booking& booking, const customer& cust)
{
    star();
    cout << "\t\t\tCustomer Booking Details" << endl;
    star();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    booking.name = cust.name;
    cout << "Registered Customer Name: " << cust.name << endl << endl;

    int timeInput = 0;
    cout << "Enter showtime in 24-hour format (e.g. 1000, 1430, 1900): ";
    cin >> timeInput;

    double prev_subtotal = booking.pricing.subtotal;
    double prev_total = booking.pricing.final_total;
    booking.pricing.subtotal = ticket_type(booking, cust.isMember, timeInput);
    if (booking.pricing.final_total == prev_total && booking.pricing.subtotal == prev_subtotal)
    {
        return;
    }
    cout << "Total amount: RM " << booking.pricing.final_total << endl;
}

double ticket_type(Booking& booking, bool isMember, int timeInput)
{
    int ticket = 0;
    double price1 = 0.0;
    double price2 = 0.0;
    double price3 = 0.0;
    int chosen_ticket = 0;

    // Movie ticket prices: Kid, Adult, Senior
    double kidPrice = 0.0;
    double adultPrice = 0.0;
    double seniorPrice = 0.0;

    if (booking.selectedMovie == 1) {
        kidPrice = 10.0;
        adultPrice = 17.0;
        seniorPrice = 12.0;
    }
    else if (booking.selectedMovie == 2) {
        kidPrice = 11.0;
        adultPrice = 18.0;
        seniorPrice = 15.0;
    }
    else if (booking.selectedMovie == 3) {
        kidPrice = 12.0;
        adultPrice = 19.0;
        seniorPrice = 10.0;
    }
    else if (booking.selectedMovie == 4) {
        kidPrice = 11.0;
        adultPrice = 16.0;
        seniorPrice = 13.0;
    }

    while (true)
    {
        star();
        cout << "Please select a ticket category from the options below (Movie " << booking.selectedMovie << "):" << endl;
        star();
        cout << "1. Kid     - RM " << fixed << setprecision(2) << kidPrice << endl;
        cout << "2. Adult   - RM " << fixed << setprecision(2) << adultPrice << endl;
        cout << "3. Senior  - RM " << fixed << setprecision(2) << seniorPrice << endl;
        cout << "4. Finish selection and proceed to discounts" << endl;
        cout << "5. Exit Program" << endl;
        cout << "Enter Your Choice (1-5) :";
        cin >> ticket;
        if (ticket < 1 || ticket > 5)
        {
            cout << "Invalid input. Please enter a number from 1 to 5." << endl;
            continue;
        }

        switch (ticket)
        {
        case 4:
        {
            if (chosen_ticket == 0)
            {
                cout << "Choose Ticket First To Proceed To Discount" << endl;
                break;
            }
            double before_discount = booking.pricing.subtotal;
            double discount_std = booking.pricing.subtotal;
            cout << "Ticket subtotal (before discounts): RM " << booking.pricing.subtotal << endl;
            booking.pricing.student_discount = student(booking, discount_std, timeInput);
            double after_membership = membership(isMember, booking.pricing.student_discount, before_discount, discount_std, booking.name);

            booking.pricing.final_total = peak_hour_surcharge(timeInput, after_membership);
            return booking.pricing.subtotal;
        }
        case 1:
        {
            int pax = 0;
            cout << "Please enter the number of Kid tickets: ";
            cin >> pax;
            chosen_ticket = 1;
            booking.kid += pax;
            price1 = kidPrice * pax;
            booking.pricing.subtotal += price1;
            break;
        }
        case 2:
        {
            int pax = 0;
            cout << "Please enter the number of Adult tickets: ";
            cin >> pax;
            chosen_ticket = 1;
            booking.adult += pax;
            price2 = adultPrice * pax;
            booking.pricing.subtotal += price2;
            break;
        }
        case 3:
        {
            int pax = 0;
            cout << "Please enter the number of Senior tickets: ";
            cin >> pax;
            chosen_ticket = 1;
            booking.senior += pax;
            price3 = seniorPrice * pax;
            booking.pricing.subtotal += price3;
            break;
        }
        case 5:
        {
            return booking.pricing.subtotal;
        }
        default:
            cout << "Invalid selection. Please enter a number from 1 to 5." << endl;
            break;
        }
    }
}

int student(Booking& booking, double& discount_std, int timeInput)
{
    int std_pax = 0;
    double before_discount = booking.pricing.subtotal;
    int student_discount = 0;
    char isStudent = 'n';

    if (timeInput >= 1000 && timeInput <= 1700)
    {
        cout << "Student Discount Verification (valid 1000 - 1700): " << endl;
        cout << "Are you a student or not? (y/n): ";
        cin >> isStudent;

        if (isStudent == 'y' || isStudent == 'Y')
        {
            cout << "How many students are there?: ";
            cin >> std_pax;
            booking.student_pax = std_pax;

            if (std_pax > 0)
            {
                discount_std = booking.pricing.subtotal - (0.30 * booking.pricing.subtotal);
                booking.pricing.subtotal = discount_std;
                student_discount = 1;
            }
            else
            {
                discount_std = booking.pricing.subtotal;
            }
        }
        else
        {
            booking.student_pax = 0;
            discount_std = booking.pricing.subtotal;
        }
    }
    else
    {
        cout << "Not Eligible To Student Discount Outside 1000 - 1700" << endl;
        booking.student_pax = 0;
        discount_std = booking.pricing.subtotal;
    }

    cout << " Amount before student discount: RM " << before_discount << endl;
    cout << " Amount after student discount: RM " << discount_std << endl;

    return student_discount;
}

// receives 'isMember' automatically from Module 1
double membership(bool isMember, int student_discount, double before_discount, double after_discount, string customerName)
{
    double membership_point = 0.0;
    double membership_price = after_discount;
    bool found = false;

    ifstream inFile;
    inFile.open("members.txt");
    if (inFile)
    {
        string name;
        string phone;
        double points;

        while (inFile >> name >> phone >> points)
        {
            if (name == customerName)
            {
                membership_point = points;
                found = true;
            }
        }
        inFile.close();
    }

    if (isMember && found)
    {
        if (student_discount == 1)
        {
            cout << "\nNotice: Only one promotional discount may be applied per booking. Membership discount is not applicable." << endl;
        }
        else if (student_discount == 0)
        {
            if (membership_point > 0 && membership_point <= 1245)
            {
                membership_price = before_discount - (before_discount * 0.15);
            }
            else if (membership_point > 1245 && membership_point <= 4990)
            {
                membership_price = before_discount - (before_discount * 0.35);
            }
            else if (membership_point > 4990)
            {
                membership_price = before_discount - (before_discount * 0.55);
            }
            cout << " Amount after membership discount: RM " << membership_price << endl << endl;
        }
    }
    else if (isMember && !found)
    {
        cout << "\nNo membership discount applied." << endl << endl;
    }
    else
    {
        cout << "\nNo membership discount applied (Customer is Guest)." << endl << endl;
    }
    return membership_price;
}

double peak_hour_surcharge(int currenthour, double total)
{
    if (currenthour >= 1700 && currenthour <= 2100)
    {
        double surcharge = total * 0.05;
        cout << " Peak-hour surcharge (5%): RM " << surcharge << endl;
        return total + surcharge;
    }
    return total;
}

/* ============================
     MODULE 4 - RECEIPT & SALES
============================ */

// Function 1: Generate customer receipt
void generateReceipt(const Booking& booking, const customer& cust)
{
    cout << fixed << setprecision(2);

    cout << "\n========================================\n";
    cout << "           CINEMA RECEIPT\n";
    cout << "========================================\n";

    cout << "Customer Name : " << cust.name << endl;
    cout << "Phone Number  : " << cust.phone << endl;
    cout << "Member Status : "
        << (cust.isMember ? "Member" : "Guest") << endl;

    cout << "----------------------------------------\n";

    cout << "Movie Number  : " << booking.selectedMovie << endl;
    cout << "Total Tickets : " << booking.pax << endl;

    cout << "Kid Tickets   : " << booking.kid << endl;
    cout << "Adult Tickets : " << booking.adult << endl;
    cout << "Senior Tickets: " << booking.senior << endl;
    cout << "Student Count : " << booking.student_pax << endl;

    cout << "----------------------------------------\n";

    cout << "Subtotal      : RM "
        << booking.pricing.subtotal << endl;

    cout << "Final Total   : RM "
        << booking.pricing.final_total << endl;

    cout << "========================================\n";
    cout << "       THANK YOU FOR BOOKING!\n";
    cout << "========================================\n";
}


// Function 2: Save completed transaction
void saveTransaction(const Booking& booking, const customer& cust)
{
    ofstream outFile("sales.txt", ios::app);

    if (!outFile)
    {
        cout << "Error opening sales.txt!\n";
        return;
    }

    outFile << fixed << setprecision(2);

    outFile << cust.name << " "
        << cust.phone << " "
        << booking.selectedMovie << " "
        << booking.pax << " "
        << booking.kid << " "
        << booking.adult << " "
        << booking.senior << " "
        << booking.student_pax << " "
        << booking.pricing.subtotal << " "
        << booking.pricing.final_total << endl;

    outFile.close();

    cout << "\nTransaction saved successfully!\n";
}


// Function 3: Generate total sales summary
void salesSummary()
{
    ifstream inFile("sales.txt");

    if (!inFile)
    {
        cout << "Error opening sales.txt!\n";
        return;
    }

    string name, phone;
    int movie, pax, kid, adult, senior, student;
    double subtotal, total;

    int totalBookings = 0;
    int totalTickets = 0;
    double totalSales = 0.0;

    while (inFile >> name >> phone
        >> movie >> pax
        >> kid >> adult >> senior >> student
        >> subtotal >> total)
    {
        totalBookings++;
        totalTickets += pax;
        totalSales += total;
    }

    inFile.close();

    cout << fixed << setprecision(2);

    cout << "\n========================================\n";
    cout << "          TOTAL SALES SUMMARY\n";
    cout << "========================================\n";

    cout << "Total Bookings : " << totalBookings << endl;
    cout << "Total Tickets  : " << totalTickets << endl;
    cout << "Total Sales    : RM " << totalSales << endl;

    cout << "========================================\n";
}