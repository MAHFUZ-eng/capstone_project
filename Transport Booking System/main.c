#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

// file
#define VEHICLE_FILE "data/dat/vehicles.dat"
#define ROUTE_FILE "data/dat/routes.dat"
#define TRIP_FILE "data/dat/trips.dat"
#define BOOKING_FILE "data/dat/bookings.dat"
#define TRANSACTION_FILE "data/text/transactions.txt"
#define VEHICLES_CSV_FILE "data/csv/vehicles.csv"
#define ROUTES_CSV_FILE "data/csv/routes.csv"
#define TRIPS_CSV_FILE "data/csv/trips.csv"
#define BOOKINGS_CSV_FILE "data/csv/bookings.csv"

// defining max values for each
#define MAX_VEHICLES 100
#define MAX_ROUTES 100
#define MAX_TRIPS 500
#define MAX_BOOKINGS 2000

struct Vehicle
{
    int Vehicle_id;
    char Vehicle_name[50];
    char Vehicle_type[100];
    int totalseats;

};
struct Route 
{
    int Route_id;
    char source[100];
    char destination[100];
    float distance;
    float fpk; // fare per kilometer
};
struct Trip{
    int Trip_id;
    int Route_id;
    int Vehicle_id;
    char date[12];
    char time[10];
    int booked_seats;
    int cancelled;
};

struct Booking
{
    int Booking_id;
    int Trip_id;
    char passenger_name[50];
    char phone[20];
    int seats;
    float fare;
    int cancelled;
};

// GLOBAL VARIABLES
 

struct Vehicle vehicles[MAX_VEHICLES];
struct Route routes[MAX_ROUTES];
struct Trip trips[MAX_TRIPS];
struct Booking bookings[MAX_BOOKINGS];

int vehicle_count =0;
int route_count = 0;
int trip_count=0;
int booking_count=0;






void ensure_files_exists(void){ //VEHICLE_FILE, ROUTE_FILE, TRIP_FILE, BOOKING_FILE, TRANSACTION_FILE
    FILE *file;
    file=fopen(VEHICLE_FILE,"ab");
    if(file!= NULL){
        fclose(file);
    }
     
    file = fopen(ROUTE_FILE,"ab");
    if(file!=NULL){
        fclose(file);
    }

    file =fopen(TRIP_FILE,"ab");
    if(file!=NULL){
        fclose(file);
    }

    file = fopen(BOOKING_FILE,"ab");
    if(file!=NULL){
        fclose(file);
    }

    file=fopen(TRANSACTION_FILE,"a");
    if(file!=NULL){
        fclose(file);
    }
}





 void clear_input(void){
 int ch;
 while ((ch=getchar()) !='\n' && ch!=EOF) // to remove /n from buffer so that it do not get sztuck in scanf or fegts also eof is end of file it will run until \n
 {
 }
 }





void read_line(char *text,int size){
    if(fgets(text,size,stdin)!=NULL)//size and sizeof is 2 different things size is variable now but sizeof calculase how much memory is consumed 
    {
        size_t length=strlen(text);
        if(length>0 && text[length - 1] == '\n')
        {
            text[length -1]='\0';
        }
        else{
            clear_input();
        }
    } // to remove the new line character \n when we click enter c gets the \n so we have to remove it and replace it by \0 then we are checking it using length and length -1 then replaing it wirth /0
}





int read_int(const char *message){
    int value;
    for(;;) // using infinite loop so that user can input infinte
    {
        printf("%s",message);
        if(scanf("%d",&value)==1) // checking
        {
            clear_input();
            return value;
        }
        clear_input();
        printf("Invalid input. Please enter a number\n");
    }
}






float read_float(const char *message){ // what message will user see but cant change the message as it is const
    float value;
    for(;;){
        printf("%s",message);
        if(scanf("%f",&value)==1){ // samne as read_int
            clear_input(); // if something goes worng will be cleared
            return value; // returning the value to read_float
        }
        clear_input();
        printf("Invalid input. Please enter a number\n");
    }
}



// rb = read binary

void load_data(void){ // this section loads the data from the memory it will open the file the will read data with rb
    FILE *file;
    file= fopen(VEHICLE_FILE,"rb"); // rb = read binary read the file
    if(file!=NULL)
    {
        vehicle_count = (int)fread( // fread vehicle data vehcile array te rakhe
            vehicles,
            sizeof(struct Vehicle),
            MAX_VEHICLES,
            file
        );
        fclose(file);
    }
    file = fopen(ROUTE_FILE, "rb");

    if (file != NULL)
    {
        route_count = (int)fread( // data rakhche route array te
            routes,
            sizeof(struct Route),
            MAX_ROUTES,
            file
        );
        fclose(file);   
    }
    file =fopen(TRIP_FILE,"rb");
    
    if(file!= NULL)
    {
        trip_count=(int)fread( // data rakhche trip array te
            trips,
            sizeof(struct Trip),
            MAX_TRIPS,
            file
        );
    fclose(file);
    }
    file= fopen(BOOKING_FILE,"rb");
    if(file!=NULL)
    {
booking_count=(int)fread( // data rakhe booking e
bookings,
sizeof(struct Booking),
MAX_BOOKINGS,
file
);
    
    fclose(file);
}
}

// wb = write binary
//fread() file থেকে memory-তে data আনে।

// fwrite() memory থেকে file-এ data পাঠায়।


void save_vehicles(void)
{
    FILE *file =fopen(VEHICLE_FILE,"wb");
    if(file==NULL){
        printf("Could not save vehicles in vehicles.dat\n");
        return;
    }
    fwrite(
        vehicles,
        sizeof(struct Vehicle),
        vehicle_count,
        file
    );
    fclose(file);
}



void save_routes(void){
    FILE *file=fopen(ROUTE_FILE,"wb");
    if(file==NULL){
        printf("Could not save route in routes.dat\n");
        return;
    }
        fwrite(
            routes,
            sizeof(struct Route),
            route_count,
            file
        );
        fclose(file);
}



void save_trips(void){
    FILE *file=fopen(TRIP_FILE,"wb");
    if(file==NULL){
        printf("Could not save trips in trips.data");
        return;
    }
    fwrite(
        trips,
        sizeof(struct Trip),
        trip_count,
        file
    );
    fclose(file);
}



void save_bookings(void){
    FILE *file =fopen(BOOKING_FILE,"wb");
    if(file==NULL){
        printf("Could not save booking in booking.data\n");
        return;
    }
    fwrite(
        bookings,
        sizeof(struct Booking),
        booking_count,
        file
    );
    fclose(file);
}

//Admin Panel

/* Forward declarations for existing search functions */
struct Vehicle *find_vehicle(int id);
struct Route *find_route(int id);
struct Trip *find_trip(int id);
struct Booking *find_booking(int id);
int next_vehicle_id(void);

void log_transaction(const char *action, int id, float amount)
{
    FILE *file = fopen(TRANSACTION_FILE, "a");
    if(file == NULL){ printf("Could not write transaction log.\n"); return; }
    time_t now = time(NULL);
    fprintf(file, "%ld | %s | ID: %d | Amount: %.2f\n", (long)now, action, id, amount);
    fclose(file);
}

void add_vehicle(void)
{
    if(vehicle_count >= MAX_VEHICLES){ printf("Vehicle limit reached.\n"); return; }
    struct Vehicle v = {0};
    v.Vehicle_id = next_vehicle_id();
    printf("Vehicle name: "); read_line(v.Vehicle_name, sizeof(v.Vehicle_name));
    printf("Vehicle type: "); read_line(v.Vehicle_type, sizeof(v.Vehicle_type));
    v.totalseats = read_int("Total seats: ");
    if(v.totalseats <= 0){ printf("Invalid seats.\n"); return; }
    vehicles[vehicle_count++] = v;
    save_vehicles();
    printf("Vehicle added. ID: %d\n", v.Vehicle_id);
}
void view_vehicles(void)
{
    if(vehicle_count == 0) printf("No vehicles found.\n");
    for(int i=0;i<vehicle_count;i++)
        printf("ID: %d | %s | %s | Seats: %d\n", vehicles[i].Vehicle_id, vehicles[i].Vehicle_name, vehicles[i].Vehicle_type, vehicles[i].totalseats);
}
void update_vehicle(void)
{
    view_vehicles();
    struct Vehicle *v = find_vehicle(read_int("Vehicle ID: "));
    if(v == NULL){ printf("Vehicle not found.\n"); return; }
    struct Vehicle updated = *v;
    printf("New name: "); read_line(updated.Vehicle_name, sizeof(updated.Vehicle_name));
    printf("New type: "); read_line(updated.Vehicle_type, sizeof(updated.Vehicle_type));
    updated.totalseats = read_int("New total seats: ");
    if(updated.totalseats <= 0){ printf("Invalid seats.\n"); return; }
    for(int i=0;i<trip_count;i++)
        if(!trips[i].cancelled && trips[i].Vehicle_id == v->Vehicle_id && trips[i].booked_seats > updated.totalseats){ printf("Seats cannot be fewer than existing bookings.\n"); return; }
    *v = updated; save_vehicles(); printf("Vehicle updated.\n");
}
void add_route(void)
{
    if(route_count >= MAX_ROUTES){ printf("Route limit reached.\n"); return; }
    struct Route r = {0};
    r.Route_id = 1; while(find_route(r.Route_id) != NULL) r.Route_id++;
    printf("Source: "); read_line(r.source, sizeof(r.source));
    printf("Destination: "); read_line(r.destination, sizeof(r.destination));
    r.distance = read_float("Distance (km): ");
    r.fpk = read_float("Fare per kilometer: ");
    if(!(r.distance > 0 && r.fpk > 0)){ printf("Invalid distance or fare.\n"); return; }
    routes[route_count++] = r; save_routes(); printf("Route added. ID: %d\n", r.Route_id);
}
void view_routes(void)
{
    if(route_count == 0) printf("No routes found.\n");
    for(int i=0;i<route_count;i++)
        printf("ID: %d | %s to %s | %.2f km | Fare/km: %.2f\n", routes[i].Route_id, routes[i].source, routes[i].destination, routes[i].distance, routes[i].fpk);
}
void update_route(void)
{
    view_routes();
    struct Route *r = find_route(read_int("Route ID: "));
    if(r == NULL){ printf("Route not found.\n"); return; }
    for(int i=0;i<trip_count;i++) if(!trips[i].cancelled && trips[i].Route_id == r->Route_id && trips[i].booked_seats > 0){ printf("Cannot update a route with active bookings.\n"); return; }
    struct Route updated = *r;
    printf("New source: "); read_line(updated.source, sizeof(updated.source));
    printf("New destination: "); read_line(updated.destination, sizeof(updated.destination));
    updated.distance = read_float("New distance: "); updated.fpk = read_float("New fare per kilometer: ");
    if(!(updated.distance > 0 && updated.fpk > 0)){ printf("Invalid distance or fare.\n"); return; }
    *r = updated; save_routes(); printf("Route updated.\n");
}
void schedule_trip(void)
{
    if(trip_count >= MAX_TRIPS){ printf("Trip limit reached.\n"); return; }
    struct Trip t = {0};
    view_routes(); t.Route_id = read_int("Route ID: ");
    view_vehicles(); t.Vehicle_id = read_int("Vehicle ID: ");
    if(!find_route(t.Route_id) || !find_vehicle(t.Vehicle_id)){ printf("Invalid route or vehicle.\n"); return; }
    printf("Date (DD/MM/YYYY): "); read_line(t.date, sizeof(t.date));
    printf("Time (HH:MM): "); read_line(t.time, sizeof(t.time));
    for(int i=0;i<trip_count;i++) if(!trips[i].cancelled && trips[i].Vehicle_id == t.Vehicle_id && strcmp(trips[i].date,t.date)==0 && strcmp(trips[i].time,t.time)==0){ printf("Vehicle already scheduled at this time.\n"); return; }
    t.Trip_id = 1; while(find_trip(t.Trip_id)) t.Trip_id++;
    trips[trip_count++] = t; save_trips(); printf("Trip scheduled. ID: %d\n", t.Trip_id);
}
void display_trips(int active_only)
{
    int found = 0;
    for(int i=0;i<trip_count;i++){
        struct Trip *t = &trips[i];
        struct Route *r = find_route(t->Route_id);
        struct Vehicle *v = find_vehicle(t->Vehicle_id);
        if(!r || !v || (active_only && t->cancelled)) continue;
        found = 1;
        printf("Trip ID: %d | %s to %s | %s | %s %s | Available: %d | Fare: %.2f | %s\n", t->Trip_id,r->source,r->destination,v->Vehicle_name,t->date,t->time,t->cancelled ? 0 : v->totalseats-t->booked_seats,r->distance*r->fpk,t->cancelled?"Cancelled":"Active");
    }
    if(!found) printf("No trips found.\n");
}
void cancel_trip(void)
{
    display_trips(1);
    struct Trip *t = find_trip(read_int("Trip ID: "));
    if(!t || t->cancelled){ printf("Invalid or cancelled trip.\n"); return; }
    t->cancelled = 1;
    for(int i=0;i<booking_count;i++) if(bookings[i].Trip_id == t->Trip_id && !bookings[i].cancelled){
        bookings[i].cancelled = 1; log_transaction("Trip cancellation refund recorded",bookings[i].Booking_id,-bookings[i].fare);
    }
    t->booked_seats = 0; save_trips(); save_bookings(); printf("Trip and associated bookings cancelled.\n");
}
void view_all_bookings(void)
{
    if(!booking_count) printf("No bookings found.\n");
    for(int i=0;i<booking_count;i++){
        struct Booking *b = &bookings[i];
        printf("Booking ID: %d | Trip: %d | %s | %s | Seats: %d | Fare: %.2f | %s\n",b->Booking_id,b->Trip_id,b->passenger_name,b->phone,b->seats,b->fare,b->cancelled?"Cancelled":"Active");
    }
}
void view_reports(void)
{
    int active=0, seats=0, cancelled=0; float revenue=0;
    for(int i=0;i<booking_count;i++) if(!bookings[i].cancelled){active++; seats+=bookings[i].seats; revenue+=bookings[i].fare;} else cancelled++;
    printf("\n===== REPORTS =====\nVehicles: %d\nRoutes: %d\nTrips: %d\nActive bookings: %d\nCancelled bookings: %d\nBooked seats: %d\nNet recorded fare: %.2f\n",vehicle_count,route_count,trip_count,active,cancelled,seats,revenue);
}
void view_transaction_log(void)
{
    FILE *file=fopen(TRANSACTION_FILE,"r");
    if(!file){printf("Could not open transaction log.\n");return;}
    char line[256]; int found=0;
    while(fgets(line,sizeof(line),file)){printf("%s",line);found=1;}
    if(!found) printf("No transactions found.\n");
    fclose(file);
}

// ================= CSV EXPORT SYSTEM =================

void csv_write_field(FILE *file, const char *text)
{
    fputc('"', file);
    while(*text != '\0'){
        if(*text == '"') fputc('"', file);
        fputc(*text, file);
        text++;
    }
    fputc('"', file);
}

int export_vehicles_csv(void)
{
    FILE *file = fopen(VEHICLES_CSV_FILE, "w");
    if(file == NULL){
        printf("Could not create vehicles.csv\n");
        return 0;
    }
    fprintf(file, "Vehicle ID,Vehicle Name,Vehicle Type,Total Seats\n");
    for(int i = 0; i < vehicle_count; i++){
        fprintf(file, "%d,", vehicles[i].Vehicle_id);
        csv_write_field(file, vehicles[i].Vehicle_name);
        fputc(',', file);
        csv_write_field(file, vehicles[i].Vehicle_type);
        fprintf(file, ",%d\n", vehicles[i].totalseats);
    }
    int error = ferror(file);
    if(fclose(file) != 0) error = 1;
    return !error;
}

int export_routes_csv(void)
{
    FILE *file = fopen(ROUTES_CSV_FILE, "w");
    if(file == NULL){
        printf("Could not create routes.csv\n");
        return 0;
    }
    fprintf(file, "Route ID,Source,Destination,Distance (KM),Fare Per KM\n");
    for(int i = 0; i < route_count; i++){
        fprintf(file, "%d,", routes[i].Route_id);
        csv_write_field(file, routes[i].source);
        fputc(',', file);
        csv_write_field(file, routes[i].destination);
        fprintf(file, ",%.2f,%.2f\n", routes[i].distance, routes[i].fpk);
    }
    int error = ferror(file);
    if(fclose(file) != 0) error = 1;
    return !error;
}

int export_trips_csv(void)
{
    FILE *file = fopen(TRIPS_CSV_FILE, "w");
    if(file == NULL){
        printf("Could not create trips.csv\n");
        return 0;
    }
    fprintf(file,
            "Trip ID,Route ID,Source,Destination,Vehicle ID,"
            "Vehicle Name,Date,Time,Booked Seats,Available Seats,"
            "Fare Per Seat,Status\n");
    for(int i = 0; i < trip_count; i++){
        struct Trip *t = &trips[i];
        struct Route *r = find_route(t->Route_id);
        struct Vehicle *v = find_vehicle(t->Vehicle_id);
        int available_seats = 0;
        if(v != NULL && !t->cancelled)
            available_seats = v->totalseats - t->booked_seats;
        float fare = r != NULL ? r->distance * r->fpk : 0;

        fprintf(file, "%d,%d,", t->Trip_id, t->Route_id);
        csv_write_field(file, r ? r->source : "");
        fputc(',', file);
        csv_write_field(file, r ? r->destination : "");
        fprintf(file, ",%d,", t->Vehicle_id);
        csv_write_field(file, v ? v->Vehicle_name : "");
        fputc(',', file);
        csv_write_field(file, t->date);
        fputc(',', file);
        csv_write_field(file, t->time);
        fprintf(file, ",%d,%d,%.2f,", t->booked_seats,
                available_seats, fare);
        csv_write_field(file, t->cancelled ? "Cancelled" : "Active");
        fputc('\n', file);
    }
    int error = ferror(file);
    if(fclose(file) != 0) error = 1;
    return !error;
}

int export_bookings_csv(void)
{
    FILE *file = fopen(BOOKINGS_CSV_FILE, "w");
    if(file == NULL){
        printf("Could not create bookings.csv\n");
        return 0;
    }
    fprintf(file,
            "Booking ID,Trip ID,Source,Destination,"
            "Passenger Name,Phone,Seats,Total Fare,Status\n");
    for(int i = 0; i < booking_count; i++){
        struct Booking *b = &bookings[i];
        struct Trip *t = find_trip(b->Trip_id);
        struct Route *r = t ? find_route(t->Route_id) : NULL;
        fprintf(file, "%d,%d,", b->Booking_id, b->Trip_id);
        csv_write_field(file, r ? r->source : "");
        fputc(',', file);
        csv_write_field(file, r ? r->destination : "");
        fputc(',', file);
        csv_write_field(file, b->passenger_name);
        fputc(',', file);
        csv_write_field(file, b->phone);
        fprintf(file, ",%d,%.2f,", b->seats, b->fare);
        csv_write_field(file, b->cancelled ? "Cancelled" : "Active");
        fputc('\n', file);
    }
    int error = ferror(file);
    if(fclose(file) != 0) error = 1;
    return !error;
}

void export_database_reports(void)
{
    printf("\n===== EXPORTING DATABASE REPORTS =====\n");
    int success = 0;
    if(export_vehicles_csv()){
        printf("Vehicles CSV exported successfully.\n");
        success++;
    }
    if(export_routes_csv()){
        printf("Routes CSV exported successfully.\n");
        success++;
    }
    if(export_trips_csv()){
        printf("Trips CSV exported successfully.\n");
        success++;
    }
    if(export_bookings_csv()){
        printf("Bookings CSV exported successfully.\n");
        success++;
    }
    printf("\nExport Result: %d out of 4 files created.\n", success);
}

void book_ticket(void)
{
    if(booking_count >= MAX_BOOKINGS){printf("Booking limit reached.\n");return;}
    display_trips(1);
    struct Trip *t=find_trip(read_int("Trip ID: "));
    if(!t || t->cancelled){printf("Invalid trip.\n");return;}
    struct Vehicle *v=find_vehicle(t->Vehicle_id); struct Route *r=find_route(t->Route_id);
    if(!v || !r){printf("Trip data unavailable.\n");return;}
    struct Booking b={0};
    b.seats=read_int("Number of seats: ");
    if(b.seats<=0 || b.seats>v->totalseats-t->booked_seats){printf("Invalid or unavailable seats.\n");return;}
    printf("Passenger name: ");read_line(b.passenger_name,sizeof(b.passenger_name));
    printf("Phone: ");read_line(b.phone,sizeof(b.phone));
    if(!b.passenger_name[0] || !b.phone[0]){printf("Name and phone are required.\n");return;}
    b.Booking_id=1;while(find_booking(b.Booking_id)) b.Booking_id++;
    b.Trip_id=t->Trip_id;b.fare=r->distance*r->fpk*b.seats;
    printf("Total fare: %.2f\n",b.fare);
    if(read_int("Confirm booking (1=Yes, 0=No): ")!=1){printf("Booking not completed.\n");return;}
    bookings[booking_count++]=b;t->booked_seats+=b.seats;
    save_bookings();save_trips();log_transaction("Booking",b.Booking_id,b.fare);
    printf("Booking successful! Booking ID: %d\n",b.Booking_id);
}
void cancel_booking(void)
{
    struct Booking *b=find_booking(read_int("Booking ID: "));
    if(!b || b->cancelled){printf("Invalid or cancelled booking.\n");return;}
    char phone[20]={0};printf("Booking phone number: ");read_line(phone,sizeof(phone));
    if(strcmp(phone,b->phone)!=0){printf("Phone number does not match.\n");return;}
    struct Trip *t=find_trip(b->Trip_id);
    if(!t || t->cancelled || t->booked_seats<b->seats){printf("Inconsistent trip data.\n");return;}
    b->cancelled=1;t->booked_seats-=b->seats;
    save_bookings();save_trips();log_transaction("Booking cancellation refund recorded",b->Booking_id,-b->fare);
    printf("Booking cancelled. Recorded refund: %.2f\n",b->fare);
}
int admin_login(void)
{
    for(int attempts=3;attempts>0;attempts--){
        char username[50]={0}, password[50]={0};
        printf("\n===== ADMIN LOGIN =====\nEnter Username: ");read_line(username,sizeof(username));
        printf("Enter Password: ");read_line(password,sizeof(password));
        if(strcmp(username,"admin")==0 && strcmp(password,"1234")==0){printf("Login Successful!\nWelcome, Admin!\n");return 1;}
        printf("Invalid username or password. Remaining attempts: %d\n",attempts-1);
    }
    printf("Access denied. Returning to Main Menu.\n");return 0;
}



void admin_menu(void)
{
    if(!admin_login()) return;
    for(;;){
    printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Vehicle\n");
        printf("2. View Vehicles\n");
        printf("3. Update Vehicle\n");
        printf("4. Add Route\n");
        printf("5. View Routes\n");
        printf("6. Update Route\n");
        printf("7. Schedule Trip\n");
        printf("8. View Trips\n");
        printf("9. Cancel Trip\n");
        printf("10. View All Bookings\n");
        printf("11. View Reports\n");
        printf("12. View Transaction Log\n");
        printf("13. Export Database to CSV\n");
        printf("0. Back to Main Menu\n");

        int choice = read_int("Choose an option: ");

        switch (choice)
        {
            case 1:
            add_vehicle();
            break;
            case 2:
            view_vehicles();
            break;
            case 3:
            update_vehicle();
            break;
            case 4:
            add_route();
            break;
            case 5:
            view_routes();
            break;
            case 6:
            update_route();
            break;
            case 7:
            schedule_trip();
            break;
            case 8:
            display_trips(0);
            break;
            case 9:
            cancel_trip();
            break;
            case 10:
            view_all_bookings();
            break;
            case 11:
            view_reports();
            break;
            case 12:
            view_transaction_log();
            break;
            case 13:
            export_database_reports();
            break;
            case 0:
            printf("Thank you for using this system.\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void passenger_menu(void)
{
    for (;;)
    {
        printf("\n===== PASSENGER MENU =====\n");
        printf("1. Browse Trips\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Booking\n");
        printf("0. Back to Main Menu\n");

        int choice = read_int("Choose an option: ");

        switch (choice)
        {
            case 1:
                display_trips(1);
                break;
            case 2:
                book_ticket();
                break;
            case 3:
                cancel_booking();
                break;

            case 0:
                return;

            default:
                printf("Invalid choice.\n");
        }
    }
}




//End 
















struct Vehicle *find_vehicle(int id){ // finding vechile with id with the help of the cound and vehcile[i]
    for(int i=0;i<vehicle_count;i++){
        if(vehicles[i].Vehicle_id == id){
            return &vehicles[i];
        }
    }
    return NULL;
 }
  int next_vehicle_id(void)
  {
    int id=1;
    while(find_vehicle(id) != NULL){ // will find the id if not null then will add 1 but initial it is 1
        id++;
    }
    return id;
  }

struct Route *find_route(int id)
{
    for(int i=0;i<route_count;i++){
        if(routes[i].Route_id==id){
            return & routes[i];
        }
    }
    return NULL;
}

struct Trip *find_trip(int id)
{
    for(int i=0;i<trip_count;i++){
        if(trips[i].Trip_id==id){
            return & trips[i];
        }
    }
    return NULL;
}
  struct Booking *find_booking(int id)
  {
   for(int i=0;i<booking_count;i++){
    if(bookings[i].Booking_id==id){
        return & bookings[i];
    }
   }
   return NULL;
  }
  

//Misakt.........staera












 int main(void){
    ensure_files_exists();
    load_data();
        printf("========================================\n");
    printf("      TRANSPORT BOOKING SYSTEM\n");
    printf("========================================\n");
    for(;;){
        printf("\n===== MAIN MENU =====\n");
        printf("1. Admin Login\n");
        printf("2. Passenger Menu\n");
        printf("0. Exit\n");
        int choice = read_int("Choose an option: ");
        switch (choice)
        {
            case 1:
            admin_menu();
            break;
            case 2:
           passenger_menu();
            break;
            case 0:
            printf("Thank you for using the system.\n");
            return 0;
            default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
 }
