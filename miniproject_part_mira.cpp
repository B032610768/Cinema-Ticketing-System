#include <iostream>
#include <string>
#include <ctime>
#include <limits>
using namespace std;

struct PricingInfo {
	double subtotal = 0.0;
	double final_total = 0.0;
	int student_discount = 0;
};

struct Booking {
	string name;
	int kid = 0;
	int adult = 0;
	int senior = 0;
	int student_pax = 0;
	PricingInfo pricing;
};

void customerdetail(Booking& booking);
void star();
string customer_name();
double ticket_type(Booking& booking);
int student(Booking& booking, double& discount_std);
double membership(int student_discount, double before_discount, double after_discount);
double peak_hour_surcharge(int currenthour, double total);

int main()
{
	Booking booking;
	customerdetail(booking);
	cout << endl;
	return 0;
}

void star()
{
	cout << "**************************************************************************" << endl;
}
void customerdetail(Booking& booking)
{
	star();
	cout << "\t\t\tCustomer Booking Details" << endl;
	star();
	cout << "\nPlease enter the customer's full name: ";
	booking.name = customer_name();
	cout << "Registered customer name: " << booking.name << endl << endl;
	booking.pricing.subtotal = ticket_type(booking);
	cout << "Total amount: RM " << booking.pricing.final_total << endl;
}

string customer_name()
{
	string name;
	getline(cin, name);
	return name;
}

double ticket_type(Booking& booking)
{
	int ticket = 0;
	double price1 = 0.0;
	double price2 = 0.0;
	double price3 = 0.0;

	while (true)
	{
		cout << "Please select a ticket category from the options below:" << endl;
		cout << "1. Kid" << endl << "2. Adult" << endl << "3. Senior" << endl << "4. Finish selection and proceed to discounts" << endl;
		if (!(cin >> ticket))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid input. Please enter a number from 1 to 4." << endl;
			continue;
		}

		switch (ticket)
		{
		case 4:
		{
			double before_discount = booking.pricing.subtotal;
			double discount_std = booking.pricing.subtotal;
			cout << "Ticket subtotal (before discounts): RM " << booking.pricing.subtotal << endl;
			booking.pricing.student_discount = student(booking, discount_std);
			double after_membership = membership(booking.pricing.student_discount, before_discount, discount_std);

			time_t now = time(0);
			tm localtime;
			localtime_s(&localtime, &now);
			int currenthour = localtime.tm_hour;
			currenthour = 18;

			booking.pricing.final_total = peak_hour_surcharge(currenthour, after_membership);
			return booking.pricing.subtotal;
		}
		case 1:
		{
			int pax = 0;
			cout << "Please enter the number of Kid tickets: ";
			cin >> pax;
			booking.kid += pax;
			price1 = 9.0 * pax;
			booking.pricing.subtotal += price1;
			break;
		}
		case 2:
		{
			int pax = 0;
			cout << "Please enter the number of Adult tickets: ";
			cin >> pax;
			booking.adult += pax;
			price2 = 12.0 * pax;
			booking.pricing.subtotal += price2;
			break;
		}
		case 3:
		{
			int pax = 0;
			cout << "Please enter the number of Senior tickets: ";
			cin >> pax;
			booking.senior += pax;
			price3 = 10.0 * pax;
			booking.pricing.subtotal += price3;
			break;
		}
		default:
			cout << "Invalid selection. Please enter a number from 1 to 4." << endl;
			break;
		}
	}
}

int student(Booking& booking, double& discount_std)
{
	int std_pax = 0;
	double before_discount = booking.pricing.subtotal;
	int student_discount = 0;
	time_t now = time(0);

	tm localtime;
	localtime_s(&localtime, &now);
	int currenthour = localtime.tm_hour;
	currenthour = 14;

	cout << "Student Discount Verification (valid 10:00 AM - 6:00 PM): " << endl << "Enter the number of student customer" << endl;
	cout << "Enter 0 to skip the student discount." << endl;

	cin >> std_pax;
	booking.student_pax = std_pax;
	if (std_pax > 0 && (currenthour >= 10 && currenthour < 18))
	{
		discount_std = booking.pricing.subtotal - (0.30 * booking.pricing.subtotal);
		booking.pricing.subtotal = discount_std;
		student_discount = 1;
	}
	else
	{
		discount_std = booking.pricing.subtotal;
	}

	cout << " Amount before student discount: RM " << before_discount << endl;
	cout << " Amount after student discount: RM " << discount_std << endl;

	return student_discount;
}

double membership(int student_discount, double before_discount, double after_discount)
{
	double membership_point = 1234.5;
	double membership_price = after_discount;
	char yes_no;

	cout << endl << "Is the customer a registered member? Enter Y for Yes or N for No: ";
	cin >> yes_no;

	if (yes_no == 'Y' || yes_no == 'y')
	{
		if (student_discount == 1)
		{
			cout << "Notice: Only one promotional discount may be applied per booking. Membership discount is not applicable." << endl;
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
	else if (yes_no == 'N' || yes_no == 'n')
	{
		cout << "No membership discount was applied." << endl << endl;
	}
	return membership_price;
}

double peak_hour_surcharge(int currenthour, double total)
{
	if (currenthour >= 17 && currenthour <= 21)
	{
		double surcharge = total * 0.05;
		cout << " Peak-hour surcharge (5%): RM " << surcharge << endl;
		return total + surcharge;
	}
	return total;
}