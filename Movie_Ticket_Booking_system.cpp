#include<bits/stdc++.h>
using namespace std;

struct Movie{
    string movie_name;
    string screen_type;
    double price;
    int noOfseats;
};

class Movie_Catalogue{
private:
    unordered_map<string , Movie>movies{
        {"S1" , {"Interstellar" , "Standard" , 200 , 40}},
        {"S2" , {"Inception" , "Premium" , 350 , 25}},
        {"S3" , {"Dune" , "Standard" , 250 , 30}}
    };

public:
    int availableSeats(string showID){
        return movies[showID].noOfseats;
    }

    void displayMovieCatalogue(){
        cout << "\nListed Movies Now\n";
        for(auto& it : movies){
            cout << it.first << "  " << it.second.movie_name << "    " << it.second.screen_type << "    " << it.second.price << "    " << availableSeats(it.first);
            cout << endl;
        }
    }

    string getScreenType(string showID){
        return movies[showID].screen_type;
    }

    void addMovies(string showID , string movie_name , string screen_type , double price , int seats){
        if(movies.count(showID) || price <= 0 || seats <= 0){
            throw invalid_argument("\nInvalid Enteries Entered\n");
        }
        movies.insert({showID , {movie_name , screen_type , price , seats}});
        cout << "\nMovie Listed Successfully.\n";
    }

    void setSeats(string showID , int purchased_tickets){
        movies[showID].noOfseats -= purchased_tickets;
    }

    double getPrice(string showID , int noOftickets){
        if(!movies.count(showID) || noOftickets <= 0){
            throw invalid_argument("\nEnter correct Show ID or No. of tickets.\n");
        }
        if(noOftickets > availableSeats(showID)){
            throw invalid_argument(to_string(noOftickets) + " are not availabl.");
        }
        return movies[showID].price * noOftickets;
    }
};

struct Extras{
    string chargeType;
    double cost;
};

class AdditionalServices{
private:
    unordered_map<string , Extras>AddonsCost{
        {"Popcorn" , {"Per ticket" , 100}},
        {"Cold Drink" , {"Per ticket" , 60}},
        {"Parking" , {"Per booking" , 80}},
        {"Recliner Upgrade" , {"Per ticket" , 120}}
    };

public:

    void displayExtraServices(){
        cout << "\nOptional Services are:\n";
        for(auto& it : AddonsCost){
            cout << it.first << "             " << it.second.chargeType << "      " << it.second.cost << endl;
        }
    }

    double OptionalServicesAmount(string service_name , int noOfTickets){
        if(!AddonsCost.count(service_name)) throw invalid_argument("\nNo Service available with this name\n");
        
        if(AddonsCost[service_name].chargeType == "Per ticket"){
            return AddonsCost[service_name].cost * noOfTickets;
        }

        if(AddonsCost[service_name].chargeType == "Per booking"){
            return AddonsCost[service_name].cost;
        }

        return 0.0;
    }

    void addExtraServices(string service_name , string chargetType , double cost){
        if(cost <= 0) throw invalid_argument("\nInvalid Cost\n");

        AddonsCost.insert({service_name , {chargetType , cost}});
    }

};

class Billing{
private:
    Movie_Catalogue& movie;
    AdditionalServices& addon;

public:
    Billing(Movie_Catalogue& movie , AdditionalServices& addon) : movie(movie) , addon(addon){};

    long double calculateDiscount(int noOfTickets , long double Subtotal){
        if(noOfTickets >= 4)
            return Subtotal * 0.10;
        
        return 0.0;
    }

    long double couponDiscount(string couponCode , double subTotal){
        if (couponCode == "None")
            return 0.0;

        if (couponCode != "MOVIE200")
            throw invalid_argument("Invalid Coupon");

        if (subTotal < 1500)
            return 0.0;

        return 200.0;
    }

    void calculateTotalBill(string showID , int noOfTickets , unordered_set<string>& extra_services){
        long double Subtotal = 0;

        long double TicketPrice = movie.getPrice(showID , noOfTickets);

        long double ExtraPrice = 0;

        for(string service : extra_services){
            ExtraPrice += addon.OptionalServicesAmount(service , noOfTickets);
        }

        Subtotal += TicketPrice + ExtraPrice;

        cout << "\nHave a Coupon Code? Enter it: (Enter 'None' if not)\n";
        string couponCode;
        cin >> couponCode;

        long double TicketDiscount = calculateDiscount(noOfTickets , TicketPrice);
        long double CouponDiscount = couponDiscount(couponCode , Subtotal);

        string promotion = "None";

        if (TicketDiscount > 0 && TicketDiscount >= CouponDiscount) {
            promotion = "Ticket Discount";
        }
        else if (CouponDiscount > 0) {
            promotion = "MOVIE200";
        }

        cout << "\nComponent" << "                " << "Amount(Rs.)\n";
        cout << "Tickets" << "                  " << TicketPrice << endl;
        cout << "AddOns" << "                  " << ExtraPrice << endl;
        cout << "Subtotal" << "                  " << Subtotal << endl;
         cout << "Promotion: " << "                  " << promotion << endl;
        cout << "Discount" << "                  " << max(CouponDiscount , TicketDiscount) << endl;
        cout << "Total Payable" << "                  " << Subtotal - max(CouponDiscount , TicketDiscount) << endl << endl;

        movie.setSeats(showID , noOfTickets);

        cout << "Remaining Seats for " << showID << " : " << movie.availableSeats(showID);
    }
};

int main(){
    cout << "\n        WELCOME TO MOVIE BOOKING SYSTEM         \n";

    Movie_Catalogue movie;
    AdditionalServices extraServices;

    Billing checkout(movie , extraServices);

    //Phase2

    movie.addMovies("S4" , "Avatar" , "IMAX" , 500 , 20);
    extraServices.addExtraServices("3D Glasses" , "Per ticket" , 50);

    movie.displayMovieCatalogue();
    cout << "\nSelect the ShowID\n";

    string showID;
    cin >> showID;

    int noOfTickets;
    cout << "\nEnter the Number of Tickets You want to have: \n";
    cin >> noOfTickets;

    extraServices.displayExtraServices();

    int wantAddon;
    cout << "\nDo you want to have Addons: (Press '1' for Yes or '0' for No) \n";
    cin >> wantAddon;

    unordered_set<string>selected_addons;
    string addon;

    if(wantAddon == 1){
        cout << "\nSelect AddOns (Enter 'done' when done)\n";

        while(getline(cin >> ws , addon)){
            if(addon == "done") break;
            if(movie.getScreenType(showID) != "Premium" && addon == "Recliner Upgrade"){
                throw invalid_argument("\nThis AddOn is not Available for this Show.\n");
            }
            else if(movie.getScreenType(showID) != "IMAX" && addon == "3D Glasses"){
                throw invalid_argument("\nThis AddOn is not Available for this Show.\n");
            }
            selected_addons.insert(addon);
        }
    }

    cout << "\nClick Here for Checkout\n\n";
    checkout.calculateTotalBill(showID , noOfTickets , selected_addons);

    
    return 0;
}



