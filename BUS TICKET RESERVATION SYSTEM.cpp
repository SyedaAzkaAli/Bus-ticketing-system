#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <sstream>

using namespace std;
int nextTicketID = 100;
// Function to convert string to integer
int stringToInt(const string& str) {
    stringstream ss(str);
    int num;
    ss >> num;
    return num;
}
// Class for passenger details
class Passenger {
public:
    int ticketID;
    string name;
    string destination;
    int age;
    double amountPaid;
    Passenger* next;
    Passenger(int id, string n, string dest, int a, double amount)
        : ticketID(id), name(n), destination(dest), age(a), amountPaid(amount), next(NULL) {}
};

// Class for the Bus Ticket Reservation System
class BusTicketSystem {
private:
    Passenger* head;
    queue<string> bookingQueue;
    stack<int> canceledTickets;
public:
    BusTicketSystem() : head(NULL) {}
    void addToQueue(string name) {
        bookingQueue.push(name);
        cout << name << " has been added to the booking queue.\n";
    }
    bool isValidDate(const string& date) {
        if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
        int year = stringToInt(date.substr(0, 4));
        int month = stringToInt(date.substr(5, 2));
        int day = stringToInt(date.substr(8, 2));

        if (year < 1900 || year > 2100) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > 31) return false;
        if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) return false;
        if (month == 2) {
            bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeapYear && day > 29) return false;
            if (!isLeapYear && day > 28) return false;
        }
        return true;
    }
    void bookTicket(string destination, int age) {
        if (bookingQueue.empty()) {
            cout << "No passengers in the booking queue.\n";
            return;
        }
        string name = bookingQueue.front();
        bookingQueue.pop();
        cout << "Available Routes:\n";
        cout << "1. City Islamabad to City Lahore\n";
        cout << "2. City Peshawar to City Islamabad\n";
        cout << "3. City Abbottabad to City Islamabad\n";
        int routeChoice;
        while (true) {
            cout << "Select a route (1-3): ";
            cin >> routeChoice;
            switch (routeChoice) {
                case 1:
                    destination = "City Islamabad to City Lahore";
                    break;
                case 2:
                    destination = "City Peshawar to City Islamabad";
                    break;
                case 3:
                    destination = "City Abbottabad to City Islamabad";
                    break;
                default:
                    cout << "Invalid choice. Please select a valid route.\n";
                    continue;
            }
            break;
        }
        while (age <= 18) {
            cout << "Sorry, the age must be greater than 18. Please enter a valid age: ";
            cin >> age;
        }
        string bookingDate;
        while (true) {
            cout << "Enter the booking date (YYYY-MM-DD): ";
            cin >> bookingDate;
            if (isValidDate(bookingDate)) break;
            cout << "Invalid date format. Please try again.\n";
        }
        double ticketPrice = 2000.0;
        cout << "Ticket price for destination \"" << destination << "\" is: $" << ticketPrice << ".\n";
        double amountPaid;
        cout << "Enter payment amount: $";
        cin >> amountPaid;
        if (amountPaid < ticketPrice) {
            cout << "Insufficient payment. Ticket not booked.\n";
            return;
        }
        double change = amountPaid - ticketPrice;
        if (change > 0) {
            cout << "Payment successful. Your change is: $" << change << ".\n";
        } else {
            cout << "Payment successful. No change is due.\n";
        }
        int ticketID;
        if (!canceledTickets.empty()) {
            ticketID = canceledTickets.top();
            canceledTickets.pop();
        } else {
            ticketID = nextTicketID++;
        }
        Passenger* newPassenger = new Passenger(ticketID, name, destination, age, ticketPrice);
        newPassenger->next = head;
        head = newPassenger;
        cout << "Ticket booked for " << name << " (Age: " << age << ") to " << destination
             << " on " << bookingDate << ". Ticket ID: " << ticketID << "\n";
    }
    void cancelTicket(int ticketID) {
        Passenger* temp = head;
        Passenger* prev = NULL;
        while (temp != NULL && temp->ticketID != ticketID) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Ticket ID " << ticketID << " not found.\n";
            return;
        }
        if (prev == NULL) {
            head = temp->next;
        } else {
            prev->next = temp->next;
        }
        canceledTickets.push(ticketID);
        delete temp;
        cout << "Ticket ID " << ticketID << " has been canceled.\n";
    }
    void displayTickets() {
        if (head == NULL) {
            cout << "No tickets booked.\n";
            return;
        }
        Passenger* temp = head;
        cout << "Booked Tickets:\n";
        while (temp != NULL) {
            cout << "Ticket ID: " << temp->ticketID << ", Name: " << temp->name
                 << ", Age: " << temp->age << ", Destination: " << temp->destination
                 << ", Amount Paid: $" << temp->amountPaid << "\n";
            temp = temp->next;
        }
    }
    void displayRoutes() {
        cout << "Available Routes:\n";
        cout << "1. City Islamabad to City Lahore\n";
        cout << "2. City Peshawar to City Islamabad\n";
        cout << "3. City Abbottabad to City Islamabad\n";
    }
};
int main() {
    BusTicketSystem busSystem;
    int choice;
    while (true) {
        system("cls");
        cout << "\n\t*** Welcome to Bus Ticket Reservation System ***\n\n";
        cout << "1. Add Passenger to Booking Queue\n";
        cout << "2. Book Ticket\n";
        cout << "3. Cancel Ticket\n";
        cout << "4. View Booked Tickets\n";
        cout << "5. View Available Routes\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                string name;
                cout << "Enter Passenger Name: ";
                cin >> name;
                busSystem.addToQueue(name);
                break;
            }
            case 2: {
                string destination;
                int age;
                cout << "Enter Age: ";
                cin >> age;
                busSystem.bookTicket(destination, age);
                break;
            }
            case 3: {
                int ticketID;
                cout << "Enter Ticket ID to Cancel: ";
                cin >> ticketID;
                busSystem.cancelTicket(ticketID);
                break;
            }
            case 4:
                busSystem.displayTickets();
                break;
            case 5:
                busSystem.displayRoutes();
                break;
            case 6:
                cout << "Thank you for using the Bus Ticket Reservation System. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
    }
}

