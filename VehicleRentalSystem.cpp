
#include <bits/stdc++.h>
using namespace std;

struct VehicleInfo {
    string type;
    double rentPerDay;
};

struct ServiceInfo {
    string chargeType;
    double cost;
    set<string> allowedTypes;
};

class Vehicle {
private:
    unordered_map<string, VehicleInfo> vehiclePrices {
        {"Activa", {"Scooter", 350}},
        {"Access", {"Scooter", 400}},
        {"Pulsar", {"Bike", 600}},
        {"Classic 350", {"Bike", 900}},
        {"Swift", {"Car", 1500}},
        {"Creta", {"Car", 2200}}
    };

public:
    void displayVehicles() {
        cout << "\nVehicle Catalogue ->\n";

        for (auto& it : vehiclePrices) {
            cout << it.first << "       "
                 << it.second.type << "       "
                 << it.second.rentPerDay << endl;
        }
    }

    void addVehicle(string name, string type, double rent) {
        if (name.empty() || type.empty() || rent <= 0) {
            throw invalid_argument("Invalid Arguments");
        }

        vehiclePrices.insert({name, {type, rent}});
    }

    bool validVehicle(string name) {
        return vehiclePrices.count(name);
    }

    string getVehicleType(string name) {
        if (!validVehicle(name)) {
            throw invalid_argument("Invalid Vehicle");
        }

        return vehiclePrices[name].type;
    }

    double totalVehicleRent(string name, int noofdays) {
        if (!validVehicle(name)) {
            throw invalid_argument("No Vehicle Found");
        }

        return vehiclePrices[name].rentPerDay * noofdays;
    }
};

class OptionalServices {
private:
    unordered_map<string, ServiceInfo> servicesCost {
        {"Helmet", {"Per day", 50, {"Bike", "Scooter"}}},
        {"Insurance", {"Per day", 150, {"All"}}},
        {"Phone Holder", {"One time", 100, {"Bike", "Scooter"}}},
        {"GPS", {"Per day", 200, {"Car", "Electric Car"}}}
    };

public:
    void addServices(string serviceName, string chargeType,
                     double cost, set<string> allowedTypes) {

        if (serviceName.empty() || cost < 0 ||
            (chargeType != "Per day" && chargeType != "One time")) {
            throw invalid_argument("Invalid Arguments");
        }

        servicesCost.insert({
            serviceName, {chargeType, cost, allowedTypes}
        });
    }

    bool validService(string serviceName) {
        return servicesCost.count(serviceName);
    }

    bool isCompatible(string service, string vehicleType) {
        if (!validService(service))
            return false;

        return servicesCost[service].allowedTypes.count("All") ||
               servicesCost[service].allowedTypes.count(vehicleType);
    }

    void displayAdditionalServices() {
        cout << "\nAdditional Services we offer:\n";

        for (auto& it : servicesCost) {
            cout << it.first << "       "
                 << it.second.chargeType << "       "
                 << it.second.cost << endl;
        }
    }

    double totalServiceCharge(string service, int noofdays) {
        if (!validService(service)) {
            throw invalid_argument("Invalid Service");
        }

        if (servicesCost[service].chargeType == "Per day") {
            return servicesCost[service].cost * noofdays;
        }

        return servicesCost[service].cost;
    }
};

class CheckOut {
private:
    Vehicle& vehicle;
    OptionalServices& services;

public:
    CheckOut(Vehicle& v, OptionalServices& s)
        : vehicle(v), services(s) {}

    double calculateDiscount(double vehicleRent, int noofdays) {
        if (noofdays >= 5)
            return vehicleRent * 0.10;

        return 0.0;
    }

    double calculateCouponDiscount(double total, string coupon) {
        if (coupon == "SAVE300" && total >= 3000)
            return 300.0;

        return 0.0;
    }

    void displayTotalRent(string vehicleName,
                          const set<string>& addServices,
                          int noofdays, string coupon) {

        double vehicleRent =
            vehicle.totalVehicleRent(vehicleName, noofdays);

        double total = vehicleRent;

        cout << fixed << setprecision(2);

        cout << "\nSelected Vehicle: " << vehicleName << endl;
        cout << "Rental Duration: " << noofdays << " days\n";
        cout << "Vehicle Rent: " << vehicleRent << endl;

        cout << "\nAdditional Services Selected:\n";

        for (const string& s : addServices) {
            double charge = services.totalServiceCharge(s, noofdays);

            cout << s << "   :   " << charge << endl;

            total += charge;
        }

        double rentalDiscount =
            calculateDiscount(vehicleRent, noofdays);

        double couponDiscount =
            calculateCouponDiscount(total, coupon);

        double discount = max(rentalDiscount, couponDiscount);

        string promotion = "None";

        if (discount > 0) {
            if (rentalDiscount >= couponDiscount)
                promotion = "Long Rental";
            else
                promotion = "SAVE300";
        }

        cout << "\nSubtotal      : " << total << endl;
        cout << "Promotion     : " << promotion << endl;
        cout << "Discount      : " << discount << endl;
        cout << "Total Payable : " << total - discount << endl;
    }
};

int main() {
    cout << "\nWelcome to Vehicle Rental Service\n";

    Vehicle vehicle;
    OptionalServices additionalServices;

    CheckOut checkout(vehicle, additionalServices);

    // New vehicle and service
    vehicle.addVehicle("Nexon EV", "Electric Car", 1800);

    additionalServices.addServices(
        "Charging Pass", "Per day", 250, {"Electric Car"}
    );

    vehicle.displayVehicles();

    string selectedVehicle;

    while (true) {
        cout << "\nEnter the vehicle you want to rent:\n";

        if (!getline(cin >> ws, selectedVehicle))
            return 0;

        if (vehicle.validVehicle(selectedVehicle))
            break;

        cout << "Invalid Vehicle Selected\n";
    }

    additionalServices.displayAdditionalServices();

    int wantAddOns;

    while (true) {
        cout << "\nDo you want Additional Services?"
             << "\nPress 1 for Yes and 0 for No\n";

        if (cin >> wantAddOns) {
            if (wantAddOns == 0 || wantAddOns == 1)
                break;
        } else {
            if (cin.eof())
                return 0;

            cin.clear();
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Choice\n";
    }

    set<string> selectedServices;

    if (wantAddOns == 1) {

        cout << "\nHelmet and Phone Holder: Bikes and Scooters";
        cout << "\nGPS: Cars and Electric Cars";
        cout << "\nInsurance: All Vehicles";
        cout << "\nCharging Pass: Electric Cars\n";

        string vehicleType =
            vehicle.getVehicleType(selectedVehicle);

        string service;

        cout << "\nEnter services. Enter 'done' to finish:\n";

        while (getline(cin >> ws, service)) {

            if (service == "done")
                break;

            if (!additionalServices.validService(service)) {
                cout << "Invalid Service Selected\n";
                continue;
            }

            if (!additionalServices.isCompatible(service, vehicleType)) {
                cout << "Service not available for this vehicle\n";
                continue;
            }

            if (selectedServices.count(service)) {
                cout << "Service already selected\n";
                continue;
            }

            selectedServices.insert(service);
        }
    }

    int noofdays;

    while (true) {
        cout << "\nEnter rental duration:\n";

        if (cin >> noofdays) {
            if (noofdays > 0)
                break;
        } else {
            if (cin.eof())
                return 0;

            cin.clear();
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Number of Days\n";
    }

    string coupon;

    while (true) {
        cout << "\nEnter coupon code or 'none':\n";

        if (!(cin >> coupon))
            return 0;

        if (coupon == "SAVE300" || coupon == "none")
            break;

        cout << "Invalid Coupon Code\n";
    }

    cout << "\n---------- Checkout ----------\n";

    checkout.displayTotalRent(
        selectedVehicle,
        selectedServices,
        noofdays,
        coupon
    );

    return 0;
}
