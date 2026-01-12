#ifndef RMC2_H_
#define RMC2_H_
#include <string>
#include <vector>
#include <map>
#include "Patient.h"
#include "Doctor.h"

using namespace std;

// Forward declaration
class PatientEHR;
class Appointment;
class IoTSensors;

// Access control structure
struct AccessPermission {
    int doctorId;
    vector<string> dataTypes;
    bool canEdit;
};

class RMC2 {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    map<int, vector<string>> patientEHRs;
    map<int, vector<string>> sensorData;
    map<int, vector<string>> appointments;
    map<int, vector<AccessPermission>> accessControl;
    string cloudStoragePath;
    
public:
    RMC2();
    
    // Patient Management
    void addPatient(Patient p);
    Patient* findPatient(int patientId);
    vector<Patient>& getPatients();
    
    // Doctor Management
    void addDoctor(Doctor d);
    Doctor* findDoctor(int doctorId);
    vector<Doctor>& getDoctors();
    
    // EHR Management
    void addEHRData(int patientId, string data);
    vector<string>& getPatientEHRData(int patientId);
    
    // IoT Sensor Data Management
    void storeSensorData(int patientId, string data);
    vector<string>& getSensorData(int patientId);
    
    // Appointment Management
    void createAppointment(int patientId, string appointmentData);
    vector<string>& getPatientAppointments(int patientId);
    
    // Access Control
    void grantAccess(int patientId, int doctorId, vector<string> dataTypes, bool canEdit);
    void revokeAccess(int patientId, int doctorId);
    bool canAccessData(int patientId, int doctorId, string dataType);
    bool canEditEHR(int patientId, int doctorId);
    
    // File Operations
    void saveAllData();
    void loadAllData();
    void displayAllPatients() const;
    void displayAllDoctors() const;
};

#endif
