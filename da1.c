#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>   // for Sleep()

// COLORS
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define CYAN    "\033[36m"
#define YELLOW  "\033[33m"
#define BOLD    "\033[1m"

#define ROUTES 3
#define MAX_SEATS 30

// STRUCTS
struct Route {
    int routeID;
    char source[30];
    char destination[30];
    float fare;
};

struct Booking {
    int ticketID;
    int routeID;
    char passengerName[50];
    int seatNumber;
    float amount;
};

// ROUTES DATA
struct Route routes[ROUTES] = {
    {1, "Chennai", "Bangalore", 500},
    {2, "Chennai", "Coimbatore", 450},
    {3, "Chennai", "Madurai", 400}
};

int seats[ROUTES][MAX_SEATS + 1] = {0};

// ---------- UI ----------

void line() {
    printf(CYAN "============================================\n" RESET);
}

void separator() {
    printf("\n--------------------------------------------\n\n");
}

void title() {
    line();
    printf(BOLD CYAN "        BUS RESERVATION SYSTEM\n" RESET);
    line();
}

// ---------- ANIMATIONS ----------

void loadingSpinner(const char *msg) {
    char spin[] = {'|','/','-','\\'};
    printf("\n%s ", msg);

    for (int i = 0; i < 15; i++) {
        printf("%c", spin[i % 4]);
        fflush(stdout);
        Sleep(100);
        printf("\b");
    }

    printf(GREEN "Done!\n" RESET);
}

void progressBar(const char *msg) {
    printf("\n%s\n[", msg);

    for (int i = 0; i < 30; i++) printf(" ");
    printf("]\r[");

    for (int i = 0; i < 30; i++) {
        printf(GREEN "#" RESET);
        fflush(stdout);
        Sleep(40);
    }

    printf("] Done!\n");
}

// ---------- CORE ----------

void loadSeatData() {
    FILE *fp = fopen("bookings.txt", "r");
    if (!fp) return;

    struct Booking b;
    while (fscanf(fp, "%d %d %s %d %f",
        &b.ticketID, &b.routeID,
        b.passengerName,
        &b.seatNumber,
        &b.amount) != EOF) {

        seats[b.routeID - 1][b.seatNumber] = 1;
    }
    fclose(fp);
}

int generateTicketID() {
    FILE *fp = fopen("bookings.txt", "r");
    int maxID = 1000;

    if (!fp) return 1001;

    struct Booking b;
    while (fscanf(fp, "%d %d %s %d %f",
        &b.ticketID, &b.routeID,
        b.passengerName,
        &b.seatNumber,
        &b.amount) != EOF) {

        if (b.ticketID > maxID)
            maxID = b.ticketID;
    }

    fclose(fp);
    return maxID + 1;
}

// ---------- MENU ----------

void menu() {
    title();

    printf(GREEN " [1] View Routes\n");
    printf(" [2] View Seats\n");
    printf(" [3] Book Ticket\n");
    printf(" [4] Cancel Ticket\n");
    printf(" [5] Search Ticket\n");
    printf(" [6] Report\n");
    printf(" [0] Exit\n" RESET);

    line();
}

// ---------- ROUTES ----------

void displayRoutes() {
    separator();
    title();

    for (int i = 0; i < ROUTES; i++) {
        printf(CYAN " [%d] " RESET "%s -> %s | Rs. %.2f\n",
               routes[i].routeID,
               routes[i].source,
               routes[i].destination,
               routes[i].fare);
    }
}

// ---------- BUS LAYOUT ----------

void displayAvailableSeats() {
    int route;
    printf("Enter Route ID: ");
    scanf("%d", &route);

    if (route < 1 || route > ROUTES) {
        printf("Invalid route!\n");
        return;
    }

    separator();
    title();

    printf(BOLD "BUS SEAT LAYOUT (XX = Booked)\n\n" RESET);

    printf(YELLOW "        [ DRIVER ]\n" RESET);
    printf("   -------------------------\n");

    int seat = 1;

    for (int row = 0; row < MAX_SEATS / 4; row++) {

        for (int i = 0; i < 2; i++) {
            if (seats[route - 1][seat] == 0)
                printf(GREEN "[%2d]" RESET, seat);
            else
                printf(RED "[XX]" RESET);
            seat++;
        }

        printf("   ");

        for (int i = 0; i < 2; i++) {
            if (seats[route - 1][seat] == 0)
                printf(GREEN "[%2d]" RESET, seat);
            else
                printf(RED "[XX]" RESET);
            seat++;
        }

        printf("\n");
    }
}

// ---------- BOOK ----------

void bookTicket() {
    struct Booking b;

    separator();
    title();

    printf("Name: ");
    scanf("%s", b.passengerName);

    printf("Route ID: ");
    scanf("%d", &b.routeID);

    printf("Seat: ");
    scanf("%d", &b.seatNumber);

    if (seats[b.routeID - 1][b.seatNumber]) {
        printf(RED "\nSeat already booked!\n" RESET);
        return;
    }

    loadingSpinner("Processing booking...");

    b.ticketID = generateTicketID();
    b.amount = routes[b.routeID - 1].fare;

    FILE *fp = fopen("bookings.txt", "a");

    fprintf(fp, "%d %d %s %d %.2f\n",
            b.ticketID, b.routeID,
            b.passengerName,
            b.seatNumber,
            b.amount);

    fclose(fp);

    seats[b.routeID - 1][b.seatNumber] = 1;

    printf(GREEN "\n=========== TICKET ===========\n");
    printf("ID   : %d\n", b.ticketID);
    printf("Name : %s\n", b.passengerName);
    printf("Seat : %d\n", b.seatNumber);
    printf("Fare : Rs. %.2f\n", b.amount);
    printf("==============================\n" RESET);
}

// ---------- CANCEL ----------

void cancelTicket() {
    int id, found = 0;

    printf("Enter Ticket ID: ");
    scanf("%d", &id);

    loadingSpinner("Cancelling ticket...");

    FILE *fp = fopen("bookings.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Booking b;

    while (fscanf(fp, "%d %d %s %d %f",
        &b.ticketID, &b.routeID,
        b.passengerName,
        &b.seatNumber,
        &b.amount) != EOF) {

        if (b.ticketID == id) {
            found = 1;
            seats[b.routeID - 1][b.seatNumber] = 0;
        } else {
            fprintf(temp, "%d %d %s %d %.2f\n",
                    b.ticketID, b.routeID,
                    b.passengerName,
                    b.seatNumber,
                    b.amount);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    if (found)
        printf(GREEN "Ticket Cancelled\n" RESET);
    else
        printf(RED "Ticket Not Found\n" RESET);
}

// ---------- SEARCH ----------

void searchTicket() {
    int id, found = 0;

    printf("Enter Ticket ID: ");
    scanf("%d", &id);

    loadingSpinner("Searching ticket...");

    FILE *fp = fopen("bookings.txt", "r");
    struct Booking b;

    while (fscanf(fp, "%d %d %s %d %f",
        &b.ticketID, &b.routeID,
        b.passengerName,
        &b.seatNumber,
        &b.amount) != EOF) {

        if (b.ticketID == id) {
            found = 1;

            printf(GREEN "\nTicket Found\n");
            printf("Name : %s\n", b.passengerName);
            printf("Route: %s -> %s\n",
                   routes[b.routeID - 1].source,
                   routes[b.routeID - 1].destination);
            printf("Seat : %d\n", b.seatNumber);
            printf("Fare : Rs. %.2f\n" RESET, b.amount);
        }
    }

    fclose(fp);

    if (!found)
        printf(RED "Ticket Not Found\n" RESET);
}

// ---------- REPORT ----------

void dailyReport() {
    int tickets[ROUTES] = {0};
    float revenue[ROUTES] = {0};

    progressBar("Generating report...");

    FILE *fp = fopen("bookings.txt", "r");
    struct Booking b;

    while (fscanf(fp, "%d %d %s %d %f",
        &b.ticketID, &b.routeID,
        b.passengerName,
        &b.seatNumber,
        &b.amount) != EOF) {

        tickets[b.routeID - 1]++;
        revenue[b.routeID - 1] += b.amount;
    }

    fclose(fp);

    separator();
    title();

    for (int i = 0; i < ROUTES; i++) {
        printf(CYAN "Route %d (%s -> %s)\n" RESET,
               routes[i].routeID,
               routes[i].source,
               routes[i].destination);

        printf("Tickets : %d\n", tickets[i]);
        printf("Revenue : Rs. %.2f\n\n", revenue[i]);
    }
}

// ---------- MAIN ----------

int main() {
    int choice;
    loadSeatData();

    while (1) {
        menu();

        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayRoutes(); break;
            case 2: displayAvailableSeats(); break;
            case 3: bookTicket(); break;
            case 4: cancelTicket(); break;
            case 5: searchTicket(); break;
            case 6: dailyReport(); break;
            case 0: exit(0);
            default: printf("Invalid choice!\n");
        }

        printf("\nPress Enter to continue...");
        getchar(); getchar();
    }
}