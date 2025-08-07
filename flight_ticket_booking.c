
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLIGHTS 100
#define MAX_BOOKINGS 500
#define MAX_NAME_LEN 50

// Bangladesh Airport Codes
const char* airports[][2] = {
    {"DAC", "Dhaka"},
    {"CGP", "Chittagong"},
    {"ZYL", "Sylhet"},
    {"JSR", "Jessore"},
    {"RJH", "Rajshahi"},
    {"SPD", "Saidpur"}
};
int airport_count = 6;

// Flight structure
typedef struct {
    int id;
    char from[5];
    char to[5];
    char date[11]; // format: yyyy-mm-dd
    char time[6];  // format: hh:mm
    int seats;
    float price;
} Flight;

// Booking structure
typedef struct {
    int booking_id;
    int flight_id;
    char passenger_name[MAX_NAME_LEN];
    int seats_booked;
} Booking;

// Global arrays
Flight flights[MAX_FLIGHTS];
Booking bookings[MAX_BOOKINGS];
int flight_count = 0;
int booking_count = 0;

// Function prototypes
void addFlight(char*, char*, char*, char*, int, float);
void listFlights();
void bookTicket();
void cancelTicket();
void showBookings();
int generateBookingID();
Flight* findFlightById(int id);
void seedData();
void searchFlights();
void showAirports();

// Main menu
int main() {
    int choice;
    seedData();
    while (1) {
        printf("\n==== BanglaAir Ticket Booking System ====\n");
        printf("1. Show Available Airports\n");
        printf("2. Search Flights\n");
        printf("3. Book Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. View Bookings\n");
        printf("6. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: showAirports(); break;
            case 2: searchFlights(); break;
            case 3: bookTicket(); break;
            case 4: cancelTicket(); break;
            case 5: showBookings(); break;
            case 6: printf("Thank you for using BanglaAir!\n"); exit(0);
            default: printf("Invalid option.\n");
        }
    }
    return 0;
}

// Add a new flight (used in seed)
void addFlight(char* from, char* to, char* date, char* time, int seats, float price) {
    Flight f;
    f.id = flight_count + 1;
    strcpy(f.from, from);
    strcpy(f.to, to);
    strcpy(f.date, date);
    strcpy(f.time, time);
    f.seats = seats;
    f.price = price;
    flights[flight_count++] = f;
}

// Seed flight data
void seedData() {
    addFlight("DAC", "CGP", "2025-08-09", "08:00", 100, 3500.0);
    addFlight("DAC", "ZYL", "2025-08-10", "14:30", 60, 3200.0);
    addFlight("CGP", "DAC", "2025-08-11", "17:00", 50, 3400.0);
    addFlight("DAC", "RJH", "2025-08-12", "09:15", 80, 3000.0);
}

// Show all airports
void showAirports() {
    printf("\n--- Airports in Bangladesh ---\n");
    for (int i = 0; i < airport_count; i++) {
        printf("%s - %s\n", airports[i][0], airports[i][1]);
    }
}

// List all flights
void listFlights() {
    printf("\n--- Available Flights ---\n");
    for (int i = 0; i < flight_count; i++) {
        printf("ID: %d | %s -> %s | Date: %s | Time: %s | Seats: %d | Price: %.2f BDT\n",
            flights[i].id, flights[i].from, flights[i].to,
            flights[i].date, flights[i].time,
            flights[i].seats, flights[i].price);
    }
}

// Search flights
void searchFlights() {
    char from[5], to[5];
    printf("Enter From (Airport Code): ");
    scanf("%s", from);
    printf("Enter To (Airport Code): ");
    scanf("%s", to);
    printf("\n--- Matching Flights ---\n");
    for (int i = 0; i < flight_count; i++) {
        if (strcmp(flights[i].from, from) == 0 && strcmp(flights[i].to, to) == 0) {
            printf("ID: %d | Date: %s | Time: %s | Seats: %d | Price: %.2f BDT\n",
                flights[i].id, flights[i].date, flights[i].time,
                flights[i].seats, flights[i].price);
        }
    }
}

// Book ticket
void bookTicket() {
    int flight_id, seats;
    char name[MAX_NAME_LEN];
    listFlights();
    printf("Enter Flight ID to Book: ");
    scanf("%d", &flight_id);
    Flight* f = findFlightById(flight_id);
    if (!f) {
        printf("Flight not found.\n");
        return;
    }
    printf("Enter Your Name: ");
    getchar(); // flush newline
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0; // remove newline

    printf("Seats to Book: ");
    scanf("%d", &seats);
    if (seats > f->seats || seats <= 0) {
        printf("Not enough seats available.\n");
        return;
    }
    f->seats -= seats;

    Booking b;
    b.booking_id = generateBookingID();
    b.flight_id = flight_id;
    strcpy(b.passenger_name, name);
    b.seats_booked = seats;
    bookings[booking_count++] = b;

    printf("Booking Successful! Your Booking ID is %d\n", b.booking_id);
}

// Cancel ticket
void cancelTicket() {
    int id;
    printf("Enter Booking ID to Cancel: ");
    scanf("%d", &id);
    for (int i = 0; i < booking_count; i++) {
        if (bookings[i].booking_id == id) {
            Flight* f = findFlightById(bookings[i].flight_id);
            if (f) f->seats += bookings[i].seats_booked;
            printf("Booking by %s canceled. %d seat(s) refunded.\n",
                bookings[i].passenger_name, bookings[i].seats_booked);
            for (int j = i; j < booking_count - 1; j++) {
                bookings[j] = bookings[j + 1];
            }
            booking_count--;
            return;
        }
    }
    printf("Booking ID not found.\n");
}

// Show bookings
void showBookings() {
    printf("\n--- All Bookings ---\n");
    for (int i = 0; i < booking_count; i++) {
        Flight* f = findFlightById(bookings[i].flight_id);
        if (f) {
            printf("Booking ID: %d | Name: %s | Flight: %s -> %s | Date: %s | Seats: %d\n",
                bookings[i].booking_id, bookings[i].passenger_name,
                f->from, f->to, f->date, bookings[i].seats_booked);
        }
    }
}

// Find flight by ID
Flight* findFlightById(int id) {
    for (int i = 0; i < flight_count; i++) {
        if (flights[i].id == id) return &flights[i];
    }
    return NULL;
}

// Generate unique booking ID
int generateBookingID() {
    return 1000 + booking_count;
}
