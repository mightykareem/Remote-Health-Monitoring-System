#ifndef PATIENTMOBILE_H_
#define PATIENTMOBILE_H_
#include <string>
#include <vector>
#include <map>
#include "Patient.h"
#include "IoTSensors.h"
#include "Appointment.h"

using namespace std;

class PatientMobile : public Patient {
private:
    string username;
    string password;
    IoTSensors sensorData;
    vector<Appointment> appointments;
    vector<string> prescriptions;
    vector<string> doctorRecommendations;
    vector<string> dataAccessRequests;
    map<int, vector<string>> permissions;
    
public:
    PatientMobile();
    PatientMobile(int i, string n, int a, char g);
    PatientMobile(int i, string n, int a, char g, string user, string pass);
    
    bool login(string user, string pass);
    void generateDailyUpdate();
    string encryptData(string plaintext, string password);
    string decryptData(string ciphertext, string password);
    void sendDataToRMC2();
    
    void viewAvailableDoctors();
    void makeAppointment(int doctorId, string date, string time, string type);
    void viewAppointments() const;
    void updateAppointmentNotes(int appointmentId, string notes);
    bool updateAppointmentFromDoctor(const Appointment& updated);
    
    void viewPastData();
    void searchSensorData(string dataType, string date);
    void viewStatistics();
    void viewPrescriptions() const;
    void receivePrescription(const string& prescription);
    void receiveRecommendation(const string& recommendation);
    void viewEHRData() const;
    
    void manageAccessPermissions();
    void grantDoctorAccess(int doctorId, vector<string> dataTypes);
    void revokeDoctorAccess(int doctorId);
    void respondToAccessRequest(int doctorId, bool approve);
    void viewAccessRequests() const;
    
    string getUsername() const;
    IoTSensors getSensorData() const;
    vector<Appointment> getAppointments() const;
    
    void display() const;
    void displayMenu();
};

#endif

