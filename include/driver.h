#ifndef driver_h  
#define driver_h


#include <string>
#include <iostream>
#include <list>
#include <fstream>
#include <cmath>

class Rider;

class Driver {
public:
    Driver(std::string firstName, std::string lastName, std::string gender, int age, std::string phone, 
           double rating, double latitude, double longitude, std::string vehicle_type, 
           std::string status, std::string riderFirstName, std::string riderLastName, std::string rider_phone);

    // Getter methods
    std::string getFirstName() const;
    std::string getLastName() const;
    
    std::string getPhone() const;
    std::string getVehicleType() const;
    std::string getStatus() const;
    double getLat() const;
    double getLon() const;
    double getRating() const;
    double getLatitude() const;
    double getLongitude() const;
    std::string getRiderFirstName() const;
    std::string getRiderLastName() const;
    std::string getRiderName() const;  // Returns riderFirstName + " " + riderLastName
    std::string getRiderPhone() const;
    std::string getGender() const;
    int getAge() const;

    // Setter methods
    void setStatus(const std::string& new_status);
    void setRiderFirstName(const std::string& new_rider_first_name);
    void setRiderLastName(const std::string& new_rider_last_name);
    void setRiderPhone(const std::string& new_rider_phone);

    // Other methods
    void startRide(const Rider& rider);
    
private:
    std::string firstName;
    std::string lastName;
    std::string gender;
    int age;
    std::string phone;
    double rating;
    double latitude;
    double longitude;
    std::string vehicle_type;
    std::string status;
    std::string riderFirstName;
    std::string riderLastName;
    std::string rider_phone;
};

// Utility function declarations
void loadDrivers(std::list<Driver>& drivers, const std::string& filename);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
Driver* findDriverByPhone(std::list<Driver>& drivers, const std::string& phoneNumber);
void handleRideRequest(const std::string& phoneNumber, std::list<Driver>& drivers, std::list<Rider>& riders);
void handleDriverCancellation(std::list<Driver>& drivers, std::list<Rider>& riders, Driver& cancellingDriver, 
                              const std::string& output0Path, const std::string& output1Path, const std::string& output2Path);
void writeToOutputFile(const std::string& filename, const std::string& content);
bool isValidPhoneNumber(const std::string& phoneNumber);
void writeDriversToFile(const std::string& filePath, const std::list<Driver>& drivers);






#endif
