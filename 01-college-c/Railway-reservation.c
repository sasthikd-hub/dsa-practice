#include <stdio.h>
#include <string.h>

#define CANCELLED 0
#define CONFIRMED 1
#define WAITING 2

#define LOWER 1
#define MIDDLE 2
#define UPPER 3
#define SIDE_LOWER 4
#define SIDE_UPPER 5

#define MAX_TRAINS 5
#define MAX_RESERVATIONS 100
#define MAX_BERTHS 16
#define MAX_STATIONS 8
#define MAX_NAME 50

char stations[MAX_STATIONS][30] = {
    "Chennai",
    "Tambaram",
    "Chengalpattu",
    "Villupuram",
    "Vriddhachalam",
    "Ariyalur",
    "Trichy",
    "Madurai"
};

typedef struct {
    char name[50];
    int age;
    int concessionFlags;
} Passenger;

typedef struct {
    int seatNo;
    int type;
    int occupied;
} Berth;

typedef struct {
    int trainNo;
    char trainName[50];
    int source;
    int destination;
    char departure[10];
    int totalBerths;
    Berth berths[16];
} Train;

typedef struct {
    int pnr;
    int trainNo;
    Passenger passenger;
    int seatNo;
    int status;
    float fare;
} Reservation;

Train trains[MAX_TRAINS];
Reservation reservations[MAX_RESERVATIONS];

int trainCount = 0;
int reservationCount = 0;

void initializeTrains(void);
void displayTrains(void);
void searchTrain(void);
void viewTrainDetails(void);
void checkAvailability(void);

int findTrainIndex(int trainNo);

void bookTicket(void);
void viewReservation(void);
void cancelReservation(void);
void searchPassenger(void);
void displayReservations(void);

int generatePNR(void);
int findReservationIndex(int pnr);

int findAvailableBerth(Train *train, int preferredType);
void promoteWaitingPassenger(int trainNo);
int getWaitingPosition(int trainNo, int pnr);

int recursiveFare(int hops);
float calculateFare(int source, int destination,int concessionFlags);

void sortAndSearchReservations(void);
void railwayAnalytics(void);

void displayMenu(void);
int readInt(void);

int main(void) {
    int choice;

    initializeTrains();

    do {
        displayMenu();

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {

            case 1:
                displayTrains();
                break;

            case 2:
                searchTrain();
                break;
            case 3:
                viewTrainDetails();
                break;
            
            case 13:
                printf("\nThank you for using the Railway Reservation System!\n");
                break;

            default:
                printf("\nFeature not implemented yet.\n");
        }

    } while (choice != 13);

    return 0;
}



int generatePNR() {
    static int nextPNR = 100001;
    return nextPNR++;
}

void initializeTrains(void) {

    int i, j;
    int position;

    int numbers[5] = {
        12001, 12002, 12003, 12004, 12005
    };

    char names[5][50] = {
        "Cholan Express",
        "Rockfort Express",
        "Pandian Express",
        "Vaigai Express",
        "Nellai Express"
    };

    int sources[5] = {0, 0, 0, 0, 0};
    int destinations[5] = {6, 6, 7, 7, 7};

    char times[5][10] = {
        "08:00", "10:00", "12:00", "14:00", "18:00"
    };

    for (i = 0; i < MAX_TRAINS; i++) {

        trains[i].trainNo = numbers[i];

        strcpy(trains[i].trainName, names[i]);

        trains[i].source = sources[i];
        trains[i].destination = destinations[i];

        strcpy(trains[i].departure, times[i]);

        trains[i].totalBerths = MAX_BERTHS;

        for (j = 0; j < MAX_BERTHS; j++) {

            trains[i].berths[j].seatNo = j + 1;

            position = j % 8;

            if (position < 6)
                trains[i].berths[j].type = position % 3 + 1;
            else
                trains[i].berths[j].type = position - 2;

            trains[i].berths[j].occupied = 0;
        }
    }

    trainCount = MAX_TRAINS;
}

void displayMenu(void) {
    printf("\n========================================\n");
    printf("       RAILWAY RESERVATION SYSTEM\n");
    printf("========================================\n");

    printf("1.  Display Trains and Routes\n");
    printf("2.  Search Train\n");
    printf("3.  View Train Details\n");
    printf("4.  Book Ticket\n");
    printf("5.  View Reservation\n");
    printf("6.  Cancel Reservation\n");
    printf("7.  Check Berth Availability\n");
    printf("8.  Search Passenger\n");
    printf("9.  Display All Reservations\n");
    printf("10. Fare Calculator\n");
    printf("11. Sort and Search Reservations\n");
    printf("12. Railway Analytics\n");
    printf("13. Exit\n");

    printf("========================================\n");
}


void displayTrains(void) {
    int i;

    printf("\n========== AVAILABLE TRAINS ==========\n");

    printf("%-10s %-20s %-15s %-15s %-10s\n",
           "Train No", "Train Name", "Source",
           "Destination", "Departure");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < trainCount; i++) {
        printf("%-10d %-20s %-15s %-15s %-10s\n",
               trains[i].trainNo,
               trains[i].trainName,
               stations[trains[i].source],
               stations[trains[i].destination],
               trains[i].departure);
    }
}


void searchTrain(void) {
    int choice, number, source, destination;
    int i, found = 0;

    printf("\n========== SEARCH TRAIN ==========\n");
    printf("1. Search by Train Number\n");
    printf("2. Search by Source and Destination\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {

        printf("Enter train number: ");
        scanf("%d", &number);

        for (i = 0; i < trainCount; i++) {

            if (trains[i].trainNo == number) {

                printf("\n========== TRAIN FOUND ==========\n");
                printf("Train Number : %d\n", trains[i].trainNo);
                printf("Train Name   : %s\n", trains[i].trainName);
                printf("Source       : %s\n",
                       stations[trains[i].source]);
                printf("Destination  : %s\n",
                       stations[trains[i].destination]);
                printf("Departure    : %s\n", trains[i].departure);

                found = 1;
                break;
            }
        }

    } else if (choice == 2) {

        printf("\n========== AVAILABLE STATIONS ==========\n");

        for (i = 0; i < MAX_STATIONS; i++) {
            printf("%d. %s\n", i + 1, stations[i]);
        }

        printf("\nEnter source station number: ");
        scanf("%d", &source);

        printf("Enter destination station number: ");
        scanf("%d", &destination);

        // Validate user input before converting to indexes
        if (source < 1 || source > MAX_STATIONS ||
            destination < 1 || destination > MAX_STATIONS ||
            source >= destination) {

            printf("\nInvalid station selection!\n");
            return;
        }

        // Convert user numbers to array indexes
        source--;
        destination--;

        printf("\n========== SEARCH RESULTS ==========\n");

        for (i = 0; i < trainCount; i++) {

            if (trains[i].source <= source &&
                trains[i].destination >= destination) {

                printf("\n%d - %s\n",
                       trains[i].trainNo,
                       trains[i].trainName);

                printf("Route: %s to %s\n",
                       stations[source],
                       stations[destination]);

                found = 1;
            }
        }

    } else {
        printf("\nInvalid search choice!\n");
        return;
    }

    if (!found) {
        printf("\nNo matching trains found!\n");
    }
}

int findTrainIndex(int trainNo) {
    int i;

    for (i = 0; i < trainCount; i++) {
        if (trains[i].trainNo == trainNo) {
            return i;
        }
    }

    return -1;
}


void viewTrainDetails(void) {
    int number, index;
    int i, occupied = 0, available;
    char *berthType;

    printf("\n========== TRAIN DETAILS ==========\n");

    printf("Enter Train Number: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid train number!\n");
        return;
    }

    index = findTrainIndex(number);

    if (index == -1) {
        printf("\nTrain not found!\n");
        return;
    }

    Train *t = &trains[index];

    for (i = 0; i < t->totalBerths; i++) {
        if (t->berths[i].occupied == 1) {
            occupied++;
        }
    }

    available = t->totalBerths - occupied;

    printf("\nTrain Number      : %d", t->trainNo);
    printf("\nTrain Name        : %s", t->trainName);
    printf("\nSource            : %s", stations[t->source]);
    printf("\nDestination       : %s", stations[t->destination]);
    printf("\nDeparture         : %s", t->departure);
    printf("\nTotal Berths      : %d", t->totalBerths);
    printf("\nAvailable Berths  : %d", available);
    printf("\nOccupied Berths   : %d\n", occupied);

    printf("\n========== BERTH DETAILS ==========\n");

    printf("%-10s %-15s %-12s\n",
           "Seat No.", "Berth Type", "Status");

    printf("----------------------------------------\n");

    for (i = 0; i < t->totalBerths; i++) {

        switch (t->berths[i].type) {
            case LOWER:
                berthType = "Lower";
                break;
            case MIDDLE:
                berthType = "Middle";
                break;
            case UPPER:
                berthType = "Upper";
                break;
            case SIDE_LOWER:
                berthType = "Side Lower";
                break;
            case SIDE_UPPER:
                berthType = "Side Upper";
                break;
            default:
                berthType = "Unknown";
        }

        printf("%-10d %-15s %-12s\n",
               t->berths[i].seatNo,
               berthType,
               t->berths[i].occupied
                   ? "Occupied" : "Available");
    }
}
















