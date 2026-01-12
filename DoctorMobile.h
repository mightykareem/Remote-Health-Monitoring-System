#ifndef DOCTORMOBILE_H_
#define DOCTORMOBILE_H_
#include <string>
#include <vector>
#include "Doctor.h"
#include "Appointment.h"

using namespace std;

class DoctorMobile : public Doctor {
private:
    string username;
    string password;
    vector<Appointment> appointments;
    vector<string> patientDataAccessRequests;
    int numberofAppointments;
    
public:
    DoctorMobile();
    DoctorMobile(string n, string s);
    DoctorMobile(int id, string n, string s, string qual, string e, string p, int years, string user, string pass);
    
    // Authentication
    bool login(string user, string pass);
    
    // Appointment Management
    void viewAppointments() const;
    void acceptAppointmentRequest(int appointmentId);
    void rejectAppointmentRequest(int appointmentId);
    void completeAppointment(int appointmentId, string doctorNotes);
    void cancelAppointment(int appointmentId);
    
    // Patient Data Management
    void viewPatientConsultationHistory(int patientId);
    void searchPatientData(int patientId, string dataType, string dateRange);
    void requestPatientDataAccess(int patientId, vector<string> dataTypes);
    void viewAccessRequests() const;
    
    // EHR Management
    void viewPatientEHR(int patientId);
    void addDataToEHR(int patientId, string data);
    void editPatientEHR(int patientId, string field, string newValue);
    
    // Prescriptions and Recommendations
    void addPrescription(int patientId, string prescription);
    void addRecommendation(int patientId, string recommendation);

    // Helpers for coordinating state across menus
    bool tryGetAppointment(int appointmentIdOrIndex, Appointment& out) const;
    
    // Getters
    string getUsername() const;
    vector<Appointment> getAppointments() const;
    int getNumberOfAppointments() const;
    
    // Internal updates
    void addAppointment(const Appointment& appt);
    
    void display() const;
    void displayMenu();
};

#endif

