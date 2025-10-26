#include "rider.h"
#include "driver.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

Rider::Rider(std::string firstName, std::string lastName, std::string gender, int age, std::string phone,
             double rating, std::string cur_loc_name, double cur_lat, double cur_lon,
             std::string dest_name, double dest_lat, double dest_lon, std::string vehicle_type,
             std::string status, std::string driverFirstName, std::string driverLastName, std::string driver_phone)
     : firstName(std::move(firstName)), lastName(std::move(lastName)), gender(std::move(gender)), age(age), phone(std::move(phone)),
      rating(rating), cur_loc_name(std::move(cur_loc_name)), cur_lat(cur_lat), cur_lon(cur_lon),
      dest_name(std::move(dest_name)), dest_lat(dest_lat), dest_lon(dest_lon), vehicle_type(std::move(vehicle_type)),
      status(std::move(status)), driverFirstName(std::move(driverFirstName)), driverLastName(std::move(driverLastName)), driver_phone(std::move(driver_phone)) {}

int Rider::getAge() const{
    return age;
}

double Rider::getRating() const{
    return rating;
}

double Rider::getLat() const{
    return cur_lat;
}

std::string Rider::getGender() const{
    return gender;
}

double Rider::getLon() const{
    return cur_lon;
}

std::string Rider::getFirstName() const {
    return firstName;
}

std::string Rider::getLastName() const {
    return lastName;
}

std::string Rider::getPhone() const {
    return phone;
}

std::string Rider::getCurrentLocationName() const {
    return cur_loc_name;
}

std::string Rider::getDestinationName() const {
    return dest_name;
}

double Rider::getDestLat() const {
    return dest_lat;
}

double Rider::getDestLon() const {
    return dest_lon;
}

std::string Rider::getVehicleType() const {
    return vehicle_type;
}

std::string Rider::getStatus() const {
    return status;
}

std::string Rider::getDriverFirstName() const {
    return driverFirstName;
}

std::string Rider::getDriverLastName() const {
    return driverLastName;
}

std::string Rider::getDriverPhone() const {
    return driver_phone;
}


void Rider::setStatus(const std::string& new_status) {
    status = new_status;
}



void Rider::setDriverFirstName(const std::string& new_driver_first_name) {
    driverFirstName = new_driver_first_name;
}

void Rider::setDriverLastName(const std::string& new_driver_last_name) {
    driverLastName = new_driver_last_name;
}

void Rider::setDriverPhone(const std::string& new_driver_phone) {
    driver_phone = new_driver_phone;
}

/*
 Function: startRide
 Initializes a ride for the rider with a given driver.
 Parameters:
 const Driver& driver: The driver to start the ride with.
*/
void Rider::startRide(const Driver& driver) {
    status = "During_the_trip";
    driverFirstName = driver.getFirstName();
    driverLastName = driver.getLastName();
    driver_phone = driver.getPhone();
}









bool isValidPhoneNumber(const std::string& phoneNumber) {
    return phoneNumber.length() == 12 && phoneNumber[3] == '-' && phoneNumber[7] == '-';
}

/*
 Function: handleRiderCancellation
 Handles the cancellation of a ride request by a rider, updating the statuses 
 of both the rider and the associated driver, and writing data to output files.
 Parameters:
  std::list<Driver>& drivers: The list of all drivers.
  std::list<Rider>& riders: The list of all riders.
  Rider& cancellingRider: The rider who is cancelling the ride.
  const std::string& output0Path: Path to the first output file.
  const std::string& output1Path: Path to the second output file.
  const std::string& output2Path: Path to the third output file.
*/

void handleRiderCancellation(std::list<Driver>& drivers, std::list<Rider>& riders, 
    Rider& cancellingRider, const std::string& output0Path, 
    const std::string& output1Path, const std::string& output2Path) 
{
    // Ensure the rider is in an appropriate state to cancel
    if (cancellingRider.getStatus() != "Driver_on_the_way") {
        writeToOutputFile(output0Path, 
            "You can only cancel a ride request if your driver is currently on the way to the pickup location.\n");
        return;
    }
    
    // Find the associated driver
    Driver* associatedDriver = findDriverByPhone(drivers, cancellingRider.getDriverPhone());
    if (!associatedDriver) {
        writeToOutputFile(output0Path, "An error occurred: Could not find associated driver.\n");
        return;
    }

    // Update the statuses of the rider and driver
    cancellingRider.setStatus("Ready_to_request");
    cancellingRider.setDriverFirstName("");
    cancellingRider.setDriverLastName("");
    cancellingRider.setDriverPhone("");
    associatedDriver->setStatus("Available");
    associatedDriver->setRiderFirstName("");
    associatedDriver->setRiderLastName("");
    associatedDriver->setRiderPhone("");

    // Write messages to output files
    writeToOutputFile(output0Path, "Ride request for user " + cancellingRider.getFirstName() + 
        " is now canceled by the user.\n");

    // Remove the cancelling rider from the list of riders
    riders.remove(cancellingRider);

    // Write updated data to output files
    writeDriversToFile(output1Path, drivers);
    writeRidersToFile(output2Path, riders);
}


/*
 Function: updateStatusForRequest
 Updates the statuses of a rider and driver when a ride request is made.
 Parameters:
 Rider& rider: The rider who is making the request.
 Driver& driver: The driver who is accepting the request.
*/
void writeToOutputFile(const std::string& filePath, const std::string& message) {
    std::ofstream outFile(filePath, std::ios::app); // Note the std::ios::app flag here
    if (!outFile) {
        std::cerr << "Unable to open file " << filePath << std::endl;
        exit(1);  // Call system to stop
    }

    outFile << message;
    outFile.close();
}




/*
 Function: writeRidersToFile
 Writes details of all riders to a specified file.
 Parameters:
  const std::string& filename: The name of the file to write to.
 const std::list<Rider>& riders: The list of riders whose details are to be written to the file.
*/
void writeRidersToFile(const std::string& filename, const std::list<Rider>& riders) {
    std::ofstream outFile(filename);
    
    if (!outFile) {
        std::cerr << "Unable to open file " << filename << std::endl;
        exit(1);
    }

    for (const Rider& rider : riders) {
        outFile << rider.getFirstName() << " "
                << rider.getLastName() << " "
                << rider.getGender() << " "
                << rider.getAge() << " "
                << rider.getPhone() << " "
                << rider.getRating() << " "
                << rider.getCurrentLocationName() << " "
                << rider.getLat() << " "
                << rider.getLon() << " "
                << rider.getDestinationName() << " "
                << rider.getDestLat() << " "
                << rider.getDestLon() << " "
                << rider.getVehicleType() << " "
                << rider.getStatus() << " ";

        if (rider.getStatus() == "Ready_to_request") {
            outFile << "null null null";
        } else {
            outFile << rider.getDriverFirstName() << " "
                    << rider.getDriverLastName() << " "
                    << rider.getDriverPhone();
        }
        
        outFile << "\n";
    }

    outFile.close();
}

/*
 Function: loadRiders
 Loads rider details from a specified file into a list of riders.
 Parameters:
  std::list<Rider>& riders: The list of riders to load data into.
 const std::string& filename: The name of the file to load data from.
*/
std::string removeWhitespaces(const std::string& str) {
    std::string output;
    std::copy_if(str.begin(), str.end(), std::back_inserter(output), [](char ch) {
        return !std::isspace(static_cast<unsigned char>(ch));
    });
    return output;
}


/*
 Function: findRiderByPhone
 Finds and returns a pointer to a rider in a list based on the phone number.
 Parameters:
  std::list<Rider>& riders: The list of riders to search through.
  const std::string& phoneNumber: The phone number to search for.
 Return:
 - Rider*: A pointer to the rider found, or nullptr if no rider is found.
*/
Rider* findRiderByPhone(std::list<Rider>& riders, const std::string& phoneNumber) {
    for (Rider& rider : riders) {
        if (removeWhitespaces(rider.getPhone()) == removeWhitespaces(phoneNumber)) {
        
            return &rider;
        }
    }
    return nullptr; // Return null if no rider found
}

/*
 Function: loadRiders
 Loads rider details from a specified file into a list of riders.
 Parameters:
  std::list<Rider>& riders: The list of riders to load data into.
 const std::string& filename: The name of the file to load data from.
*/
bool Rider::operator==(const Rider& other) const {
    return firstName == other.getFirstName() &&
           lastName == other.getLastName() &&
           phone == other.getPhone();
    
}

