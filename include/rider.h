#ifndef rider_h  
#define rider_h

#include <string>
#include <iostream>
#include <list>
#include <fstream>
#include <cmath>

class Driver;

class Rider {
public:
    Rider(std::string firstName, std::string lastName, std::string gender, int age, std::string phone, double rating,
      std::string cur_loc_name, double cur_lat, double cur_lon, std::string dest_name,
      double dest_lat, double dest_lon, std::string vehicle_type, std::string status,
      std::string driverFirstName, std::string driverLastName, std::string driver_phone);

    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getPhone() const;
    std::string getCurrentLocationName() const;
    std::string getDestinationName() const;
    std::string getVehicleType() const;
    std::string getStatus() const;
    std::string getGender() const;
    double getLat() const;
    double getLon() const;
    double getDestLat() const;  // Added
    double getDestLon() const;  // Added
    double getRating() const;
    int getAge() const;
    std::string getDriverFirstName() const;
    std::string getDriverLastName() const;
    std::string getDriverPhone() const;

    void setStatus(const std::string& new_status);
    void setDriverFirstName(const std::string& new_driver_first_name);
    void setDriverLastName(const std::string& new_driver_last_name);
    void setDriverPhone(const std::string& new_driver_phone);

    void startRide(const Driver& driver);
    bool operator==(const Rider& other) const;
    
private:
    std::string firstName;
    std::string lastName;
    std::string gender;
    int age;
    std::string phone;
    double rating;
    std::string cur_loc_name;
    double cur_lat;
    double cur_lon;
    std::string dest_name;
    double dest_lat;
    double dest_lon;
    std::string vehicle_type;
    std::string status;
    std::string driverFirstName;
    std::string driverLastName;
    std::string driver_phone;
};

void loadRiders(std::list<Rider>& riders, const std::string& filename);
Rider* findRiderByPhone(std::list<Rider>& riders, const std::string& phoneNumber);
void updateStatusForRequest(Rider& rider, Driver& driver);
void handleRiderCancellation(std::list<Driver>& drivers, std::list<Rider>& riders, Rider& cancellingRider, const std::string& output0Path, const std::string& output1Path, const std::string& output2Path);
void writeRidersToFile(const std::string& filePath, const std::list<Rider>& riders);
bool isValidPhoneNumber(const std::string& phoneNumber);
std::string removeWhitespaces(const std::string& str);
std::list<Driver>::iterator findNearestDriver(std::list<Driver>& drivers, const Rider& requestingRider);

void writeToOutputFile(const std::string& filename, const std::string& content);

#endif
