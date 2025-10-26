#include "driver.h"
#include "rider.h"


#include <fstream>
#include <iostream>
#include <iomanip>  
#include <cmath>    
#include <limits>   


// Updated Constructor and methods for Driver
Driver::Driver(std::string firstName, std::string lastName, std::string gender, int age, std::string phone, double rating,
           double latitude, double longitude, std::string vehicle_type, std::string status,
           std::string riderFirstName, std::string riderLastName, std::string rider_phone)
    : firstName(std::move(firstName)), lastName(std::move(lastName)), gender(std::move(gender)), age(age), phone(std::move(phone)),
      rating(rating), latitude(latitude), longitude(longitude), vehicle_type(std::move(vehicle_type)),
      status(std::move(status)), riderFirstName(std::move(riderFirstName)), riderLastName(std::move(riderLastName)), rider_phone(std::move(rider_phone)) {}

// Getter methods for the Driver class         
double Driver::getRating() const{
    return rating;
}

double Driver::getLatitude() const{
    return latitude;
}

double Driver::getLongitude() const{
    return longitude;
}

std::string Driver::getGender() const{
    return gender;
}

int Driver::getAge() const {
    return age;
}

std::string Driver::getFirstName() const {
    return firstName;
}

std::string Driver::getLastName() const {
    return lastName;
}



std::string Driver::getPhone() const {
    return phone;
}

std::string Driver::getVehicleType() const {
    return vehicle_type;
}

std::string Driver::getStatus() const {
    return status;
}

double Driver::getLat() const {
    return latitude;
}

double Driver::getLon() const {
    return longitude;
}

std::string Driver::getRiderFirstName() const {
    return riderFirstName;
}

std::string Driver::getRiderLastName() const {
    return riderLastName;
}

std::string Driver::getRiderName() const {
    return riderFirstName + " " + riderLastName;
}

std::string Driver::getRiderPhone() const {
    return rider_phone;
}



// Setter methods for the Driver class

void Driver::setStatus(const std::string& new_status) {
    status = new_status;
}

void Driver::setRiderFirstName(const std::string& new_rider_first_name) {
    riderFirstName = new_rider_first_name;
}

void Driver::setRiderLastName(const std::string& new_rider_last_name) {
    riderLastName = new_rider_last_name;
}

void Driver::setRiderPhone(const std::string& new_rider_phone) {
    rider_phone = new_rider_phone;
}





/*
 Function: findDriverByPhone
 Finds and returns a pointer to a driver in a list based on the phone number.
 Parameters:
 std::list<Driver>& drivers: The list of drivers to search through.
 const std::string& phoneNumber: The phone number to search for.
 Return:
 Driver*: A pointer to the driver found, or nullptr if no driver is found.
*/
Driver* findDriverByPhone(std::list<Driver>& drivers, const std::string& phoneNumber) {
    for (Driver& driver : drivers) {  
        if (driver.getPhone() == phoneNumber) { 
            return &driver;
        }
    }
    return nullptr;
}

/*
 Function: writeDriversToFile
 Writes driver details into a file.
 Parameters:
 const std::string& filename: The name of the file to write to.
 const std::list<Driver>& drivers: The list of drivers to write to the file.
*/
void writeDriversToFile(const std::string& filename, const std::list<Driver>& drivers) {
    std::ofstream outFile(filename);

    if (!outFile) {
        std::cerr << "Unable to open file " << filename << std::endl;
        exit(1);  // Call system to stop
    }

    for (const Driver& driver : drivers) {
        outFile << driver.getFirstName() << " "
                << driver.getLastName() << " "
                << driver.getGender() << " "
                << driver.getAge() << " "
                << driver.getPhone() << " "
                << driver.getRating() << " "
                << driver.getLat() << " "
                << driver.getLon() << " "
                << driver.getVehicleType() << " "
                << driver.getStatus() << " ";

        // Check if the driver is available
        if (driver.getStatus() == "Available") {
            outFile << "null null null";
        } else {
            outFile << driver.getRiderFirstName() << " "
                    << driver.getRiderLastName() << " "
                    << driver.getRiderPhone();
        }

        outFile << "\n";
    }

    outFile.close();
}

/*
 Function: findNearestDriver
 Finds the nearest available driver to a rider.
 Parameters:
 std::list<Driver>& drivers: List of drivers to search through.
 const Rider& requestingRider: The rider requesting a ride.
 Return:
 std::list<Driver>::iterator: An iterator pointing to the nearest driver, or end() if no driver is found.
*/

std::list<Driver>::iterator findNearestDriver(std::list<Driver>& drivers, const Rider& requestingRider) {
    std::list<Driver>::iterator nearestDriver = drivers.end();  
    double minDistance = std::numeric_limits<double>::max();

    for (std::list<Driver>::iterator it = drivers.begin(); it != drivers.end(); ++it) {
        if (it->getStatus() == "Available" && it->getVehicleType() == requestingRider.getVehicleType()) {
            double distance = calculateDistance(
                it->getLat(), it->getLon(),
                requestingRider.getLat(), requestingRider.getLon()
            );
            if (distance < minDistance) {
                minDistance = distance;
                nearestDriver = it;
            }
        }
    }
    return nearestDriver;
}


/*
 Function: startRide
 Initializes a ride for the driver with a given rider.
 Parameters:
 const Rider& rider: The rider to start the ride with.
*/

void Driver::startRide(const Rider& rider) {
    // Change the driver's status
    this->status = "On a Ride";

    // Store the rider's details
    this->riderFirstName = rider.getFirstName();
    this->riderLastName = rider.getLastName();

    
   
}


/*
 Function: updateStatusForRequest
 Updates the status of a rider and driver after a request is made.
 Parameters:
 Rider& rider: The rider to update the status of.
 Driver& driver: The driver to update the status of.
*/
void updateStatusForRequest(Rider& rider,Driver& driver) {
    driver.startRide(rider);
    rider.startRide(driver);
}







