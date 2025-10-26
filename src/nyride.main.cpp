#include "rider.h"
#include "driver.h"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

#include <cmath>  // You need this include for std::floor
#include <iomanip> // You need this include for std::setprecision


// Function that handles a ride request from a rider.
void handleRequest(const std::string &output0Path, Rider *requestingRider, std::list<Driver> &drivers)
{
    std::list<Driver>::iterator nearestDriverIt = findNearestDriver(drivers, *requestingRider);

    if(nearestDriverIt != drivers.end())
    {
        // Calculate the distance
        double distanceMiles = calculateDistance(
            requestingRider->getLat(), requestingRider->getLon(),
            nearestDriverIt->getLat(), nearestDriverIt->getLon()
        );

        // Convert kilometers to miles: 1 km = 0.621371 miles
        distanceMiles *= 0.621371;

        // Truncate distance to 1 decimal place without rounding up
        distanceMiles = std::floor(distanceMiles * 10) / 10;

        // Update the status for the rider and the driver
        updateStatusForRequest(*requestingRider, *nearestDriverIt);

        // Writing the output0Path file
        std::ofstream outFile(output0Path, std::ios::app); // Opening in append mode

        if (!outFile)
        {
            std::cerr << "Unable to open file " << output0Path << std::endl;
            exit(1);
        }

        // Choose the correct article ("a" or "an") based on the vehicle type
        std::string article = "a";
        if (requestingRider->getVehicleType().find_first_of("AEIOUaeiou") == 0) {
            article = "an";
        }

        outFile << "Ride requested for user " << requestingRider->getFirstName() << ", looking for " 
                << article << " " << requestingRider->getVehicleType() << " vehicle.\n"
                << "Pick Up Location: " << requestingRider->getCurrentLocationName() 
                << ", Drop Off Location: " << requestingRider->getDestinationName() << ".\n"
                << "We have found the closest driver " << nearestDriverIt->getFirstName() 
                << "(" << nearestDriverIt->getRating() << ") for you.\n"
                << nearestDriverIt->getFirstName() << " is now " << std::fixed << std::setprecision(1) << distanceMiles 
                << " miles away from you.\n";

        outFile.close();
    }
    else
    {
        // Writing the output0Path file
        std::ofstream outFile(output0Path);
        if (!outFile)
        {
            std::cerr << "Unable to open file " << output0Path << std::endl;
            exit(1);
        }

        outFile << "Ride requested for user " << requestingRider->getFirstName() << ", looking for an " 
                << requestingRider->getVehicleType() << " vehicle.\n"
                << "Pick Up Location: " << requestingRider->getCurrentLocationName() 
                << ", Drop Off Location: " << requestingRider->getDestinationName() << ".\n"
                << "Sorry we can not find a driver for you at this moment.\n";
        
        outFile.close();
    }
}


// A function to handle the cancellation of a ride by a rider. This involves updating the statuses of both the rider and their associated driver,
// and writing messages and data to output files.
void handleDriverCancellation(std::list<Driver>& drivers, std::list<Rider>& riders, 
    Driver& cancellingDriver, const std::string& output0Path, 
    const std::string& output1Path, const std::string& output2Path) 
{
    // Ensure the driver is in an appropriate state to cancel
    if (cancellingDriver.getStatus() != "On_the_way_to_pickup") {
        writeToOutputFile(output0Path, "You can only cancel a ride request if you are currently on the way to the pickup location.\n");
        return;
    }
    
    // Find the associated rider
    Rider* associatedRider = findRiderByPhone(riders, cancellingDriver.getRiderPhone());
    if (!associatedRider) {
        writeToOutputFile(output0Path, "An error occurred: Could not find associated rider.\n");
        return;
    }

    // Update the statuses of the driver and rider
    cancellingDriver.setStatus("Available");
    cancellingDriver.setRiderFirstName("");
    cancellingDriver.setRiderLastName("");
    cancellingDriver.setRiderPhone("");

    // Notify of cancellation
    writeToOutputFile(output0Path, "Your driver " + cancellingDriver.getFirstName() + 
        " has cancelled the ride request. We will now find a new driver for you.\n");

    // Update the rider status
    associatedRider->setStatus("Ready_to_request");

    // Call handleRequest to find a new driver and output ride details
    handleRequest(output0Path, associatedRider, drivers);

    // Write updated data to output files
    writeDriversToFile(output1Path, drivers);
    writeRidersToFile(output2Path, riders);
}




void handleCanceling(const std::string& output0Path, const std::string& output1Path, 
                     const std::string& output2Path, const std::string& phoneNumber, 
                     std::list<Driver>& drivers, std::list<Rider>& riders)
{
    // Check if phone number is valid.
    if (!isValidPhoneNumber(phoneNumber)) {
        writeToOutputFile(output0Path, "Phone number is invalid.\n");
        return;
    }

    Rider* cancelingRider = findRiderByPhone(riders, phoneNumber);
    Driver* cancelingDriver = findDriverByPhone(drivers, phoneNumber);

    // Check if either rider or driver exists.
    if (cancelingRider == nullptr && cancelingDriver == nullptr)
    {
        writeToOutputFile(output0Path, "Account does not exist.\n");
        return;
    }

    if (cancelingRider != nullptr)
    {
        handleRiderCancellation(drivers, riders, *cancelingRider, output0Path, output1Path, output2Path);
    }
    else if (cancelingDriver != nullptr)
    {
        handleDriverCancellation(drivers, riders, *cancelingDriver, output0Path, output1Path, output2Path);
    }
}





// A function to calculate the distance between two points on the Earth's surface, given their latitudes and longitudes.
double calculateDistance(double lat1, double lon1, double lat2, double lon2)
{
    double R = 6371.0; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) + sin(dLon / 2) * sin(dLon / 2) * cos(lat1) * cos(lat2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c;
}

// A function to load rider data from a file into a list of riders.
void loadRiders(std::list<Rider>& riders, const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Unable to open file " << filename << std::endl;
        exit(1);
    }

    std::string fName, lName, gender, phone, cur_loc_name, dest_name, vehicle_type, status, driver_fName, driver_lName, driver_phone;
    int age;
    double rating, cur_lat, cur_lon, dest_lat, dest_lon;

    while (inFile >> fName >> lName >> gender >> age >> phone >> rating >> cur_loc_name >> cur_lat >> cur_lon >>
           dest_name >> dest_lat >> dest_lon >> vehicle_type >> status >> driver_fName >> driver_lName >> driver_phone) {
        
        

        riders.emplace_back(Rider(fName, lName, gender, age, phone, rating, cur_loc_name, cur_lat, cur_lon,
                                  dest_name, dest_lat, dest_lon, vehicle_type, status, driver_fName, driver_lName, driver_phone));
        
        
    }

    inFile.close();
}


// A function to load driver data from a file into a list of drivers.
void loadDrivers(std::list<Driver>& drivers, const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Unable to open file " << filename << std::endl;
        exit(1);
    }

    std::string fName, lName, gender, phone, vehicle_type, status, rider_fName, rider_lName, rider_phone;
    int age;
    double rating, latitude, longitude;

    while (inFile >> fName >> lName >> gender >> age >> phone >> rating >> latitude >> longitude >> 
           vehicle_type >> status >> rider_fName >> rider_lName >> rider_phone) {

        
        
        drivers.emplace_back(Driver(fName, lName, gender, age, phone, rating,
                                    latitude, longitude, vehicle_type, status, 
                                    rider_fName, rider_lName, rider_phone));
    }

    inFile.close();
}


int main(int argc, char* argv[]) {
    if(argc < 8) {
        std::cerr << "Error: Incorrect number of arguments." << std::endl;
        return 1;
    }

    std::string driversFilePath = argv[1];
    std::string ridersFilePath = argv[2];
    std::string output0Path = argv[3];
    std::string output1Path = argv[4];
    std::string output2Path = argv[5];
    std::string phoneNumber = argv[6];
    std::string command = argv[7];

    std::list<Driver> drivers;
    std::list<Rider> riders;

    loadDrivers(drivers, driversFilePath);
    loadRiders(riders, ridersFilePath);

    if (!isValidPhoneNumber(phoneNumber)) {
        writeToOutputFile(output0Path, "Phone number is invalid.\n");
        return 1;
    }

    if(command == "request") {
        Rider* requestingRider = findRiderByPhone(riders, phoneNumber);
        
        if(requestingRider == nullptr) {
            writeToOutputFile(output0Path, "Account does not exist.\n");
            return 1;
        }
        
        handleRequest(output0Path, requestingRider, drivers);
    } 
    else if (command == "cancel")
    {
        handleCanceling(output0Path, output1Path, output2Path, phoneNumber, drivers, riders);
    }
    else {
        std::cerr << "Invalid command." << std::endl;
        return 1;
    }

    writeDriversToFile(output1Path, drivers);
    writeRidersToFile(output2Path, riders);

    return 0;
}