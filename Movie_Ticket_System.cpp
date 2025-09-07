#include <bits/stdc++.h>
using namespace std;

static const int ROWS = 10;
static const int COLS = 12;  

struct Show {
    string day;    
    string time;  
    double basePrice; 
    vector<vector<char>> seats; 

    Show(string d = "Fri", string t = "19:30", double p = 200.0)
        : day(move(d)), time(move(t)), basePrice(p), seats(ROWS, vector<char>(COLS, 'O')) {}
};

struct Movie {
    string title;
    vector<Show> shows;

    Movie(string t = "") : title(move(t)) {}
};

struct CinemaDB {
    vector<Movie> movies;

    void seedSample() {
        Movie m1("Interstellar");
        m1.shows.emplace_back("Fri", "18:00", 250.0);
        m1.shows.emplace_back("Sat", "21:00", 300.0);
        movies.push_back(m1);

        Movie m2("Inception");
        m2.shows.emplace_back("Sat", "17:30", 220.0);
        m2.shows.emplace_back("Sun", "20:15", 280.0);
        movies.push_back(m2);

        Movie m3("3 Idiots");
        m3.shows.emplace_back("Sun", "16:00", 180.0);
        movies.push_back(m3);
    }
};

static inline string trim(const string &s){
    size_t a = s.find_first_not_of(" \t\r\n");
    if(a==string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b-a+1);
}

string toUpper(string s){ for(char &c:s) c = toupper((unsigned char)c); return s; }

int askInt(const string &prompt, int lo, int hi){
    while(true){
        cout << prompt;
        string line; getline(cin, line);
        line = trim(line);
        try{
            int x = stoi(line);
            if(x < lo || x > hi) throw out_of_range("range");
            return x;
        }catch(...){
            cout << "\nInvalid input. Enter a number between " << lo << " and " << hi << ".\n";
        }
    }
}

bool confirm(const string &q){
    while(true){
        cout << q << " (y/n): ";
        string s; getline(cin, s);
        s = trim(s);
        if(!s.empty() && (s[0]=='y' || s[0]=='Y')) return true;
        if(!s.empty() && (s[0]=='n' || s[0]=='N')) return false;
        cout << "Please enter 'y' or 'n'.\n";
    }
}

void drawSeatMap(const Show &show){
    cout << "\n============= SCREEN =============\n\n";
    cout << "    ";
    for(int c=1;c<=COLS;c++) cout << setw(2) << c << ' ';
    cout << "\n";
    for(int r=0;r<ROWS;r++){
        char rowLabel = 'A' + r;
        cout << " " << rowLabel << "  ";
        for(int c=0;c<COLS;c++){
            cout << ' ' << show.seats[r][c] << ' ';
        }
        cout << "\n";
    }
    cout << "\nLegend: O = Available, X = Booked\n";
}

void listMovies(const CinemaDB &db){
    if(db.movies.empty()){ cout << "\nNo movies available.\n"; return; }
    cout << "\n===== Movies & Shows =====\n";
    for(size_t i=0;i<db.movies.size();++i){
        cout << i+1 << ") " << db.movies[i].title << "\n";
        if(db.movies[i].shows.empty()){
            cout << "    (No shows configured)\n";
            continue;
        }
        for(size_t j=0;j<db.movies[i].shows.size();++j){
            const Show &s = db.movies[i].shows[j];
            cout << "    - Show " << j+1 << ": Day=" << s.day
                 << ", Time=" << s.time << ", Base Fare=" << fixed << setprecision(2) << s.basePrice << "\n";
        }
    }
}

void adminAddMovie(CinemaDB &db){
    cout << "\nEnter new movie title: ";
    string t; getline(cin, t);
    t = trim(t);
    if(t.empty()){ cout << "Title cannot be empty.\n"; return; }
    db.movies.emplace_back(t);
    cout << "Added movie: " << t << "\n";
}

void adminRemoveMovie(CinemaDB &db){
    if(db.movies.empty()){ cout << "No movies to remove.\n"; return; }
    listMovies(db);
    int idx = askInt("Select movie number to remove: ", 1, (int)db.movies.size());
    cout << "Removed movie: " << db.movies[idx-1].title << "\n";
    db.movies.erase(db.movies.begin()+ (idx-1));
}

void adminAddShow(CinemaDB &db){
    if(db.movies.empty()){ cout << "Add a movie first.\n"; return; }
    listMovies(db);
    int m = askInt("Select movie to add a show to: ", 1, (int)db.movies.size());
    string day, time; double price;
    cout << "Day (e.g., Mon/Tue or a date): "; getline(cin, day); day = trim(day);
    cout << "Time (e.g., 19:30): "; getline(cin, time); time = trim(time);
    cout << "Base Fare (adult): ";
    while(!(cin>>price) || price<=0){
        cout << "Enter a positive number: ";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    db.movies[m-1].shows.emplace_back(day, time, price);
    cout << "Show added.\n";
}

void adminRemoveShow(CinemaDB &db){
    if(db.movies.empty()){ cout << "No movies available.\n"; return; }
    listMovies(db);
    int m = askInt("Select movie: ", 1, (int)db.movies.size());
    if(db.movies[m-1].shows.empty()){ cout << "No shows to remove.\n"; return; }
    int s = askInt("Select show number to remove: ", 1, (int)db.movies[m-1].shows.size());
    db.movies[m-1].shows.erase(db.movies[m-1].shows.begin() + (s-1));
    cout << "Show removed.\n";
}

void adminEditFare(CinemaDB &db){
    if(db.movies.empty()){ cout << "No movies available.\n"; return; }
    listMovies(db);
    int m = askInt("Select movie: ", 1, (int)db.movies.size());
    if(db.movies[m-1].shows.empty()){ cout << "No shows to edit.\n"; return; }
    int s = askInt("Select show number: ", 1, (int)db.movies[m-1].shows.size());
    double p;
    cout << "New base fare (adult): ";
    while(!(cin>>p) || p<=0){ cout << "Enter a positive number: "; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    db.movies[m-1].shows[s-1].basePrice = p;
    cout << "Fare updated.\n";
}

void adminEditTime(CinemaDB &db){
    if(db.movies.empty()){ cout << "No movies available.\n"; return; }
    listMovies(db);
    int m = askInt("Select movie: ", 1, (int)db.movies.size());
    if(db.movies[m-1].shows.empty()){ cout << "No shows to edit.\n"; return; }
    int s = askInt("Select show number: ", 1, (int)db.movies[m-1].shows.size());
    cout << "New time (e.g., 20:45): ";
    string t; getline(cin, t); t = trim(t);
    db.movies[m-1].shows[s-1].time = t;
    cout << "Time updated.\n";
}

void adminEditDay(CinemaDB &db){
    if(db.movies.empty()){ cout << "No movies available.\n"; return; }
    listMovies(db);
    int m = askInt("Select movie: ", 1, (int)db.movies.size());
    if(db.movies[m-1].shows.empty()){ cout << "No shows to edit.\n"; return; }
    int s = askInt("Select show number: ", 1, (int)db.movies[m-1].shows.size());
    cout << "New day (e.g., Sun): ";
    string d; getline(cin, d); d = trim(d);
    db.movies[m-1].shows[s-1].day = d;
    cout << "Day updated.\n";
}

struct Promo {
    string code;
    double percentOff;
};

vector<Promo> getPromos(){
    return {
        {"PROMO10", 10.0},
        {"SAVE20", 20.0},
        {"WOW15", 15.0}
    };
}

bool validatePromo(const string &input, Promo &out){
    string u = toUpper(trim(input));
    for(const auto &p : getPromos()){
        if(u == p.code){
            out = p;
            return true;
        }
    }
    return false;
}

void listMoviesUser(const CinemaDB &db){
    if(db.movies.empty()){ cout << "\nNo movies right now. Please check back later.\n"; return; }
    cout << "\n===== Available Movies =====\n";
    for(size_t i=0;i<db.movies.size();++i){
        cout << i+1 << ") " << db.movies[i].title << " (" << db.movies[i].shows.size() << " shows)\n";
    }
}

void listShowsForMovie(const CinemaDB &db, int movieIndex){
    const Movie &mv = db.movies[movieIndex];
    cout << "\n-- Shows for: " << mv.title << " --\n";
    for(size_t j=0;j<mv.shows.size();++j){
        const Show &s = mv.shows[j];
        cout << j+1 << ") Day=" << s.day << ", Time=" << s.time
             << ", Base Fare=" << fixed << setprecision(2) << s.basePrice << "\n";
    }
}

bool isSeatValidFree(const Show &show, char rowChar, int col){
    int r = toupper((unsigned char)rowChar) - 'A';
    int c = col - 1;
    if(r<0 || r>=ROWS || c<0 || c>=COLS) return false;
    return show.seats[r][c] == 'O';
}

void occupySeat(Show &show, char rowChar, int col){
    int r = toupper((unsigned char)rowChar) - 'A';
    int c = col - 1;
    if(r>=0 && r<ROWS && c>=0 && c<COLS) show.seats[r][c] = 'X';
}

struct Ticket { char row; int col; bool isChild; double price; };

bool parseSeatInput(const string &in, char &outRow, int &outCol){
    string s = trim(in);
    if(s.size() < 2) return false;
    char r = s[0];
    if(!isalpha((unsigned char)r)) return false;
    string rest = s.substr(1);
    rest = trim(rest);

    for(char ch: rest) if(!isdigit((unsigned char)ch)) return false;
    try{
        int col = stoi(rest);
        outRow = toupper((unsigned char)r);
        outCol = col;
        return true;
    }catch(...){
        return false;
    }
}

void userBooking(CinemaDB &db){
    if(db.movies.empty()){ cout << "\nNo movies available.\n"; return; }
    listMoviesUser(db);
    int m = askInt("Select a movie: ", 1, (int)db.movies.size()) - 1;
    if(db.movies[m].shows.empty()){ cout << "No shows for this movie yet.\n"; return; }
    listShowsForMovie(db, m);
    int s = askInt("Select a show: ", 1, (int)db.movies[m].shows.size()) - 1;

    Show &show = db.movies[m].shows[s];

    drawSeatMap(show);

    int nTickets = askInt("How many tickets do you want to book? ", 1, 100);

    vector<Ticket> tickets;
    tickets.reserve(nTickets);

    for(int i=0;i<nTickets;i++){
        cout << "\nSelecting seat #" << (i+1) << "\n";
        while(true){
            cout << "Enter seat (e.g., B7). Row letter A-" << char('A'+ROWS-1) << ", column 1-" << COLS << ": ";
            string seat; getline(cin, seat);
            seat = trim(seat);
            char row = 0;
            int col = 0;
            if(!parseSeatInput(seat, row, col)){
                cout << "Invalid format. Try again (examples: B7, a07, C12).\n"; continue;
            }

            if(!isSeatValidFree(show, row, col)){
                cout << "Seat not available or invalid. Choose another.\n"; continue;
            }

            bool isChild = false;
            {
                int age = askInt("Age of passenger for this seat? ", 0, 120);
                isChild = (age < 10);
            }

            double price = isChild ? (show.basePrice * 0.5) : show.basePrice;

            tickets.push_back({(char)toupper((unsigned char)row), col, isChild, price});
            occupySeat(show, row, col);
            cout << "Seat " << (char)toupper((unsigned char)row) << col << " locked.\n";
            break;
        }
        drawSeatMap(show);
    }

    cout << "\nEnter promocode (or press ENTER to skip): ";
    string promoInput; getline(cin, promoInput);
    Promo promo;
    bool hasPromo = validatePromo(promoInput, promo);

    double subtotal = 0.0;
    for(const auto &t : tickets) subtotal += t.price;

    double discount = 0.0;
    if(hasPromo){
        discount = subtotal * (promo.percentOff / 100.0);
    }
    double total = subtotal - discount;



    cout << "\n=========== BOOKING SUMMARY ===========\n";
    cout << "Movie: " << db.movies[m].title << "\n";
    cout << "Day: " << show.day << "  Time: " << show.time << "\n";
    cout << "Base Fare (Adult): " << fixed << setprecision(2) << show.basePrice << "\n";
    cout << "---------------------------------------\n";
    cout << left << setw(8) << "Seat" << setw(12) << "Type" << right << setw(10) << "Price" << "\n";
    cout << "---------------------------------------\n";
    for(const auto &t : tickets){
        string type = t.isChild ? "Child" : "Adult";
        string seatLabel = string(1, t.row) + to_string(t.col);
        cout << left << setw(8) << seatLabel << setw(12) << type << right << setw(10) << fixed << setprecision(2) << t.price << "\n";
    }
    cout << "---------------------------------------\n";
    cout << left << setw(20) << "Subtotal:" << right << setw(10) << fixed << setprecision(2) << subtotal << "\n";
    if(hasPromo){
        cout << left << setw(20) << ("Promo (" + promo.code + "):")
             << right << setw(10) << fixed << setprecision(2) << (-discount) << "\n";
    }
    cout << left << setw(20) << "Total:" << right << setw(10) << fixed << setprecision(2) << total << "\n";
    cout << "=======================================\n";

    cout << "\nBooking confirmed! Enjoy the show.\n";
}

void adminPanel(CinemaDB &db){
    while(true){
        cout << "\n===== ADMIN PANEL =====\n";
        cout << "1) List movies & shows\n";
        cout << "2) Add movie\n";
        cout << "3) Remove movie\n";
        cout << "4) Add show\n";
        cout << "5) Remove show\n";
        cout << "6) Change ticket base fare\n";
        cout << "7) Change show time\n";
        cout << "8) Change show day\n";
        cout << "9) Back\n";
        int ch = askInt("Choose: ", 1, 9);
        switch(ch){
            case 1: listMovies(db); break;
            case 2: adminAddMovie(db); break;
            case 3: adminRemoveMovie(db); break;
            case 4: adminAddShow(db); break;
            case 5: adminRemoveShow(db); break;
            case 6: adminEditFare(db); break;
            case 7: adminEditTime(db); break;
            case 8: adminEditDay(db); break;
            case 9: return;
        }
    }
}

bool adminLogin(){
    cout << "\nEnter admin password: ";
    string pass; getline(cin, pass);
    return pass == "admin@123";
}

int main(){
    ios::sync_with_stdio(false);
    CinemaDB db; db.seedSample();
    while(true){
        cout << "\n==============================\n";
        cout << "  MOVIE TICKET BOOKING SYSTEM\n";
        cout << "==============================\n";
        cout << "1) User\n";
        cout << "2) Admin\n";
        cout << "3) Exit\n";
        int choice = askInt("Choose: ", 1, 3);
        if(choice == 1){
            userBooking(db);
        } else if(choice == 2){
            if(adminLogin()){
                cout << "Access granted.\n";
                adminPanel(db);
            } else {
                cout << "Incorrect password. Access denied.\n";
            }
        } else {
            cout << "Goodbye!\n"; break;
        }
    }
    return 0;
}
