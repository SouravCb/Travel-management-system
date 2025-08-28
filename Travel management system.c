#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[30];
    int age;
    char gender;
    char destination[20];
    char flightName[30];
    float departureTime;
    char timePeriod[3];
    char hotelName[30];
    int cost;
    int checkInDay, checkInMonth, checkInYear;
    int checkOutDay, checkOutMonth, checkOutYear;
} Traveller;

typedef struct Node {
    Traveller traveller;
    struct Node *next;
} Node;

typedef struct StackNode {
    Traveller cancelledTraveller;
    struct StackNode *next;
} StackNode;

Node *head = NULL;
StackNode *canceledStack = NULL;

void displayMenu();
void selectDestination();
void bookTravel(int choice);
void inputTravellerDetails(int count, char *destination);
void bookFlight(Traveller *t);
void bookHotel(Traveller *t);
void calculateCheckoutDate(Traveller *t);
Node *addTraveller(Node *head, Traveller t);
void printTickets(Node *head);
void viewTravellerDetails();
Node *cancelTicket(Node *head, int id);
void displayTraveller(Traveller t);
void push(StackNode **top, Traveller t);
Traveller pop(StackNode **top);
void viewCanceledTickets();
void adminLogin();
void viewAvailableSeats();
void viewAvailableHotelSeats();
void saveToFile(Node *head);
Node *readFromFile();

int main() {
    system("color 8E");
    head = readFromFile();
    while (1) {
        displayMenu();
    }
    return 0;
}

void displayMenu() {
    system("cls");
    int choice;
    while(1){
    printf("\n\n\t\t\t\t\t------------------------------");
      printf("\n\t\t\t\t\t|WELCOME TO AIR TRAVEL AGENCY|\n");
        printf("\t\t\t\t\t------------------------------\n");
    printf("\n\t\t\t\t\t=== MAIN MENU ===\n");
    printf("\n\t\t\t\t\t1. BOOK A TICKET\n");
    printf("\t\t\t\t\t2. VIEW YOUR TICKET\n");
    printf("\t\t\t\t\t3. CANCEL YOUR TICKET\n");
    printf("\t\t\t\t\t4. ADMIN LOGIN\n");
    printf("\t\t\t\t\t5. SEE AVAILABLE SEATS OF FLIGHTS\n");
    printf("\t\t\t\t\t6. SEE AVAILABLE SEATS OF HOTELS\n");
    printf("\t\t\t\t\t7. EXIT\n");
    printf("\n\t\t\t\t\tENTER YOUR CHOICE: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            selectDestination();
            break;
        case 2:
            viewTravellerDetails();
            break;
        case 3: {
            int id;
            printf("\n\n\t\t\t\t\tENTER TRAVELLER ID TO CANCEL TICKET: ");
            scanf("%d", &id);
            head = cancelTicket(head, id);
            break;
        }
        case 4:
            adminLogin();
            break;
        case 5:
            viewAvailableSeats();
            break;
        case 6:
            viewAvailableHotelSeats();
            break;
        case 7:
            printf("\n\n\t\t\t\t\tEXITING THE PROGRAM, HAVE A GOOD DAY!");
            exit(0);
        default:
            printf("\n\n\t\t\t\t\tINVALID CHOICE, TRY AGAIN");
    }
    }
}

void selectDestination() {
    system("cls");
    int choice;
    printf("\n\n\t\t\t\t\t=== DESTINATIONS ===\n\n");
    printf("\t\t\t\t\t1. ITALY\n");
    printf("\t\t\t\t\t2. FRANCE\n");
    printf("\t\t\t\t\t3. LONDON\n");
    printf("\t\t\t\t\t4. SYDNEY\n");
    printf("\t\t\t\t\t5. NEW YORK\n");
    printf("\t\t\t\t\t6. TOKYO\n");
    printf("\t\t\t\t\t7. SHIMLA\n");
    printf("\n\t\t\t\t\tENTER YOUR CHOICE: ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= 7) {
        bookTravel(choice);
    } else {
        printf("\n\n\t\t\t\t\tINVALID CHOICE, TRY AGAIN");
    }
}

#define TOTAL_SEATS 100  
int flightSeats[5] = {TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS}; 

void viewAvailableSeats() {
    system("cls");
    printf("\n\n\t\t\t\t\t=== AVAILABLE SEATS ===\n\n");
    printf("\t\t\t\t\t1. LUFTHANSA:     %d seats\n", flightSeats[0]);
    printf("\t\t\t\t\t2. JET AIRWAYS:   %d seats\n", flightSeats[1]);
    printf("\t\t\t\t\t3. QATAR AIRWAYS: %d seats\n", flightSeats[2]);
    printf("\t\t\t\t\t4. EMIRATES:      %d seats\n", flightSeats[3]);
    printf("\t\t\t\t\t5. AIR ASIA:      %d seats\n", flightSeats[4]);
}

void bookFlight(Traveller *t) {
    system("cls");
    printf("\n\n\t\t\t\t\t=== AVAILABLE FLIGHTS ===\n\n");
    printf("\t\t\t\t\t1. LUFTHANSA     (6:00 AM, 6,8000)   %d seats\n", flightSeats[0]);
    printf("\t\t\t\t\t2. JET AIRWAYS   (9:00 AM, 4,0000)   %d seats\n", flightSeats[1]);
    printf("\t\t\t\t\t3. QATAR AIRWAYS (1:00 PM, 5,5000)   %d seats\n", flightSeats[2]);
    printf("\t\t\t\t\t4. EMIRATES      (5:00 PM, 7,5000)   %d seats\n", flightSeats[3]);
    printf("\t\t\t\t\t5. AIR ASIA      (9:00 PM, 4,2000)   %d seats\n", flightSeats[4]);
    printf("\n\n\t\t\t\t\tENTER YOUR CHOICE: ");
    int choice;
    scanf("%d", &choice);

    if (choice < 1 || choice > 5) {
        printf("\n\t\t\t\t\tINVALID CHOICE, PLEASE CHOOSE A VALID FLIGHT\n");
        bookFlight(t);
        return;
    }

    if (flightSeats[choice - 1] > 0) { 
        flightSeats[choice - 1]--; 
        switch (choice) {
            case 1: t->cost += 68000; strcpy(t->flightName, "LUFTHANSA"); t->departureTime = 6.00; strcpy(t->timePeriod, "AM"); break;
            case 2: t->cost += 40000; strcpy(t->flightName, "JET AIRWAYS"); t->departureTime = 9.00; strcpy(t->timePeriod, "AM"); break;
            case 3: t->cost += 55000; strcpy(t->flightName, "QATAR AIRWAYS"); t->departureTime = 1.00; strcpy(t->timePeriod, "PM"); break;
            case 4: t->cost += 75000; strcpy(t->flightName, "EMIRATES"); t->departureTime = 5.00; strcpy(t->timePeriod, "PM"); break;
            case 5: t->cost += 42000; strcpy(t->flightName, "AIR ASIA"); t->departureTime = 9.00; strcpy(t->timePeriod, "PM"); break;
        }
    } else {
        printf("\n\t\t\t\t\tSORRY, NO SEATS AVAILABLE FOR THIS FLIGHT\n");
        bookFlight(t); 
    }
}

void bookTravel(int choice) {
    system("cls");
    char *destinations[] = {"ITALY", "FRANCE", "LONDON", "SYDNEY", "NEW YORK", "TOKYO", "SHIMLA"};
    char destination[20];
    int count;

    strcpy(destination, destinations[choice - 1]);
    printf("\n\t\t\t\t\tBOOKING FOR %s", destination);
    printf("\n\t\t\t\t\tENTER NUMBER OF TRAVELLER: ");
    scanf("%d", &count);

    inputTravellerDetails(count, destination);

    saveToFile(head);
}

void inputTravellerDetails(int count, char *destination) {
    system("cls");
    for (int i = 0; i < count; i++) {
        Traveller t;
        printf("\n\t\t\t\t\tTRAVELLER %d DETAILS:\n", i + 1);
        printf("\n\t\t\t\t\tENTER ID: ");
        scanf("%d", &t.id);
        printf("\n\t\t\t\t\tENTER NAME: ");
        scanf("%s", t.name);
        printf("\n\t\t\t\t\tENTER AGE: ");
        scanf("%d", &t.age);
        printf("\n\t\t\t\t\tENTER GENDER (M/F): ");
        scanf(" %c", &t.gender);
        strcpy(t.destination, destination);

        bookFlight(&t);
        bookHotel(&t);
        calculateCheckoutDate(&t);

        head = addTraveller(head, t);
        printf("\n\t\t\t\t\tTICKET SUCCESSFULLY BOOKED!\n");
        displayTraveller(t);
    }
}
#define TOTAL_SEATS 100  
int seats[5] = {TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS, TOTAL_SEATS}; 

void viewAvailableHotelSeats() {
    system("cls");
    printf("\n\n\t\t\t\t\t=== AVAILABLE SEATS ===\n\n");
    printf("\t\t\t\t\t1. EMIRATES PALACE        %d seats\n", seats[0]);
    printf("\t\t\t\t\t2. BURJ AL ARAB           %d seats\n", seats[1]);
    printf("\t\t\t\t\t3. TOWN HOUSE GALLERIA    %d seats\n", seats[2]);
    printf("\t\t\t\t\t4. HOTEL ROSE GARDEN      %d seats\n", seats[3]);
    printf("\t\t\t\t\t5. HOTEL ROSE VALLEY      %d seats\n", seats[4]);
}

void bookHotel(Traveller *t) {
    system("cls");
    void viewAvailableHotelSeats();

    int choice, days;

    printf("\n\n\t\t\t\t\t=== AVAILABLE HOTELS ===\n\n");
    printf("\t\t\t\t\t1. EMIRATES PALACE     (20,000/day) - Available Seats: %d\n", seats[0]);
    printf("\t\t\t\t\t2. BURJ AL ARAB        (19,500/day) - Available Seats: %d\n", seats[1]);
    printf("\t\t\t\t\t3. TOWN HOUSE GALLERIA (17,000/day) - Available Seats: %d\n", seats[2]);
    printf("\t\t\t\t\t4. HOTEL ROSE GARDEN   (18,000/day) - Available Seats: %d\n", seats[3]);
    printf("\t\t\t\t\t5. HOTEL ROSE VALLEY   (21,000/day) - Available Seats: %d\n", seats[4]);
    printf("\t\t\t\t\tENTER YOUR CHOICE: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 5) {
        printf("\n\t\t\t\t\tINVALID CHOICE! Please try again.\n");
        return;
    }

    if (seats[choice - 1] <= 0) {
        printf("\n\t\t\t\t\tSORRY, NO SEATS AVAILABLE FOR THIS HOTEL.\n");
        return;
    }

    printf("\n\n\t\t\t\t\tENTER NUMBER OF DAYS: ");
    scanf("%d", &days);

    t->cost += days * (choice == 1 ? 20000 : choice == 2 ? 19500 : choice == 3 ? 17000 : choice == 4 ? 18000 : 21000);
    strcpy(t->hotelName, choice == 1 ? "EMIRATES PALACE" : choice == 2 ? "BURJ AL ARAB" : choice == 3 ? "TOWN HOUSE GALLERIA" : choice == 4 ? "HOTEL ROSE GARDEN" : "HOTEL ROSE VALLEY");

    seats[choice - 1]--;
}


void calculateCheckoutDate(Traveller *t) {
    system("cls");
    printf("\n\t\t\t\t\tENTER CHECH-IN DATE (DD MM YYYY): ");
    scanf("%d %d %d", &t->checkInDay, &t->checkInMonth, &t->checkInYear);

    int days;
    printf("\n\t\t\t\t\tENTER THE NUMBER OF DAY TO STAY: ");
    scanf("%d", &days);

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((t->checkInYear % 4 == 0 && t->checkInYear % 100 != 0) || (t->checkInYear % 400 == 0)) {
        daysInMonth[1] = 29;
    }

    t->checkOutDay = t->checkInDay + days;
    int checkOutMonth = t->checkInMonth;
    int checkOutYear = t->checkInYear;

    while (t->checkOutDay > daysInMonth[checkOutMonth - 1]) {
        t->checkOutDay -= daysInMonth[checkOutMonth - 1];
        checkOutMonth++;
        if (checkOutMonth > 12) {
            checkOutMonth = 1;
            checkOutYear++;
        }
    }

    t->checkOutMonth = checkOutMonth;
    t->checkOutYear = checkOutYear;
}

Node *addTraveller(Node *head, Traveller t) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->traveller = t;
    newNode->next = head;
    return newNode;
}

void viewTravellerDetails() {
    system("cls");
    if (!head) {
        printf("\n\t\t\t\t\tNO TRAVELLER HAVE BEEN BOOKED YET\n");
        return;
    }

    int id;
    printf("\n\t\t\t\t\tENTER TRAVELLER ID TO SEARCH: ");
    scanf("%d", &id);

    Node *temp = head;
    while (temp) {
        if (temp->traveller.id == id) {
            displayTraveller(temp->traveller);
            return;
        }
        temp = temp->next;
    }

    printf("\n\t\t\t\t\tTRAVELLER WITH ID %d NOT FOUND\n", id);
}

Node *cancelTicket(Node *head, int id) {
    Node *temp = head, *prev = NULL;

    while (temp) {
        if (temp->traveller.id == id) {
            
            if (prev) {
                prev->next = temp->next;
            } else {
                head = temp->next; 
            }

            push(&canceledStack, temp->traveller);

            if (strcmp(temp->traveller.flightName, "LUFTHANSA") == 0) {
                flightSeats[0]++;
            } else if (strcmp(temp->traveller.flightName, "JET AIRWAYS") == 0) {
                flightSeats[1]++;
            } else if (strcmp(temp->traveller.flightName, "QATAR AIRWAYS") == 0) {
                flightSeats[2]++;
            } else if (strcmp(temp->traveller.flightName, "EMIRATES") == 0) {
                flightSeats[3]++;
            } else if (strcmp(temp->traveller.flightName, "AIR ASIA") == 0) {
                flightSeats[4]++;
            }

            if (strcmp(temp->traveller.hotelName, "EMIRATES PALACE") == 0) {
                seats[0]++;
            } else if (strcmp(temp->traveller.hotelName, "BURJ AL ARAB") == 0) {
                seats[1]++;
            } else if (strcmp(temp->traveller.hotelName, "TOWN HOUSE GALLERIA") == 0) {
                seats[2]++;
            } else if (strcmp(temp->traveller.hotelName, "HOTEL ROSE GARDEN") == 0) {
                seats[3]++;
            } else if (strcmp(temp->traveller.hotelName, "HOTEL ROSE VALLEY") == 0) {
                seats[4]++;
            }

            free(temp);

            printf("\n\t\t\t\t\tTICKETS CANCELED SUCCESSFULLY.\n");
            return head;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\n\t\t\t\t\tTRAVELLER WITH ID %d NOT FOUND.\n", id);
    return head;
}


void displayTraveller(Traveller t) {
    printf("\n\n\t\t\t\t\t=== TRAVELLER DETAILS ===\n");
    printf("\t\t\t\t\tID: %d\n", t.id);
    printf("\t\t\t\t\tNAME: %s\n", t.name);
    printf("\t\t\t\t\tAGE: %d\n", t.age);
    printf("\t\t\t\t\tGENDER: %c\n", t.gender);
    printf("\t\t\t\t\tDESTINATION: %s\n", t.destination);
    printf("\t\t\t\t\tFLIGHT: %s at %.2f %s\n", t.flightName, t.departureTime, t.timePeriod);
    printf("\t\t\t\t\tHOTEL: %s\n", t.hotelName);
    printf("\t\t\t\t\tCHECK-IN DATE: %02d/%02d/%04d\n", t.checkInDay, t.checkInMonth, t.checkInYear);
    printf("\t\t\t\t\tCHECK-OUT DATE: %02d/%02d/%04d\n", t.checkOutDay, t.checkOutMonth, t.checkOutYear);
    printf("\t\t\t\t\tTOTAL COST: %d\n", t.cost);
}

void push(StackNode **top, Traveller t) {
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
    newNode->cancelledTraveller = t;
    newNode->next = *top;
    *top = newNode;
}

Traveller pop(StackNode **top) {
    if (!*top) {
        printf("\t\t\t\t\tNO CANCELED TICKETS.\n");
        Traveller empty;
        empty.id = -1;
        return empty;
    }

    StackNode *temp = *top;
    Traveller t = temp->cancelledTraveller;
    *top = temp->next;
    free(temp);
    return t;
}

void viewCanceledTickets() {
    system("cls");
    if (!canceledStack) {
        printf("\t\t\t\t\tNO TICKETS HAVE BEEN CANCELED YET.\n");
        return;
    }

    StackNode *temp = canceledStack;
    printf("\n\n\t\t\t\t\t=== CANCELED TICKETS ===\n");
    while (temp) {
        displayTraveller(temp->cancelledTraveller);
        temp = temp->next;
    }
}

void adminLogin() {
    system("cls");
    char username[20], password[20];
    printf("\n\t\t\t\t\tENTER ADMIN USERNAME: ");
    scanf("%s", username);
    printf("\n\t\t\t\t\tENTER ADMIN PASSWORD: ");
    scanf("%s", password);
    while(1){
    if (strcmp(username, "admin") == 0 && strcmp(password, "admin") == 0) {
        printf("\n\n\t\t\t\t\t=== ADMIN PANEL ===\n\n");
        printf("\t\t\t\t\t1. VIEW ALL BOOKED TICKETS\n");
        printf("\t\t\t\t\t2. VIEW ALL CANCELED TICKETS\n");
        printf("\t\t\t\t\t3. VIEW REMAINING SEATS OF FLIGHT\n");
        printf("\t\t\t\t\t4. VIEW REMAINING SEATS OF HOTEL\n");
        printf("\t\t\t\t\t5. BACK TO MAIN MENU\n");
        printf("\n\t\t\t\t\tENTER YOUR CHOICE: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printTickets(head);
                break;
            case 2:
                viewCanceledTickets();
                break;
            case 3:
                viewAvailableSeats();
                break;
            case 4:
                viewAvailableHotelSeats();
                break;
            case 5:
                displayMenu();
                break;
            default:
                printf("\t\t\t\t\tINVALID CHOICE, TRY AGAIN\n");
        }
    } else {
        printf("\t\t\t\t\tINVALID ADMIN CREDENTIAL\n");
    }
    }
}

void printTickets(Node *head) {
    if (!head) {
        printf("\t\t\t\t\tNO TICKETS BOOKED YET\n");
        return;
    }

    Node *temp = head;
    printf("\n\n\t\t\t\t\t=== ALL BOOKED TICKETS ===\n");
    while (temp) {
        displayTraveller(temp->traveller);
        temp = temp->next;
    }
}

void saveToFile(Node *head) {
    FILE *file = fopen("travellers.dat", "ab"); 
    if (!file) {
        printf("\t\t\t\t\tERROR SAVING DATA TO FILE\n");
        return;
    }

    Node *temp = head;
    while (temp) {
        fwrite(&temp->traveller, sizeof(Traveller), 1, file);
        temp = temp->next;
    }

    fclose(file);
}

Node *readFromFile() {
    FILE *file = fopen("travellers.dat", "rb"); 
    if (!file) {
        printf("\t\t\t\t\tNO PREVIOUS DATA FOUND. STARTING REFRESH\n");
        return NULL;
    }

    Traveller t;
    Node *head = NULL;

    while (fread(&t, sizeof(Traveller), 1, file)) {
        head = addTraveller(head, t);
    }

    fclose(file);
    return head;
}