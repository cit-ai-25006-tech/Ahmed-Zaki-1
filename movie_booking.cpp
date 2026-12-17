#include <iostream>
#include <string>
using namespace std;

class Movie {
protected:
    string title;
    double pricePerTicket;

public:
    Movie(const string& title, double pricePerTicket)
        : title(title), pricePerTicket(pricePerTicket) {}

    virtual ~Movie() {
        cout << "Movie object destroyed." << endl;
    }

    double getTotal(int count) const {
        return pricePerTicket * count;
    }

    double getTotal(int count, double discount) const {
        return getTotal(count) - discount;
    }

    virtual void showInfo() const {
        cout << "Movie: " << title << endl;
        cout << "Ticket Price: $" << pricePerTicket << endl;
    }
};

class Booking : public Movie {
private:
    string buyerName;
    int ticketCount;

public:
    Booking(const string& title, double pricePerTicket,
            const string& buyerName, int ticketCount)
        : Movie(title, pricePerTicket),
          buyerName(buyerName),
          ticketCount(ticketCount) {}

    ~Booking() override {
        cout << "Booking object destroyed." << endl;
    }

    void showInfo() const override {
        cout << "\n===== Booking Details =====" << endl;
        cout << "Customer: " << buyerName << endl;
        Movie::showInfo();
        cout << "Tickets: " << ticketCount << endl;
        cout << "Total: $" << getTotal(ticketCount) << endl;
    }

    int getTicketCount() const {
        return ticketCount;
    }
};

int main() {
    const double DISCOUNT = 5.0;

    string title, buyerName;
    double pricePerTicket;
    int ticketCount;

    cout << "===== Movie Ticket Booking System =====" << endl;

    cout << "Movie name: ";
    getline(cin, title);

    cout << "Ticket price: ";
    cin >> pricePerTicket;
    cin.ignore();

    cout << "Customer name: ";
    getline(cin, buyerName);

    cout << "Number of tickets: ";
    cin >> ticketCount;

    Booking booking(title, pricePerTicket, buyerName, ticketCount);

    Movie* movie = &booking;
    movie->showInfo();

    cout << "\nTotal after $" << DISCOUNT << " discount: $"
         << booking.getTotal(booking.getTicketCount(), DISCOUNT) << endl;

    cout << "\nThank you for booking!" << endl;

    return 0;
}
