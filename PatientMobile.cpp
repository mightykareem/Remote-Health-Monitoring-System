#include "PatientMobile.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "RMC2.h"
#include "globals.h"

using namespace std;

// Simple XOR cipher for demonstration (not cryptographically secure)
string xorCipher(string text, string key) {
    string result = text;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] ^= key[i % key.length()];
    }
    return result;
}

PatientMobile::PatientMobile() : Patient(), username(""), password(""), sensorData(0) {}

PatientMobile::PatientMobile(int i, string n, int a, char g)
    : Patient(i, n, a, g), username(""), password(""), sensorData(i) {}

PatientMobile::PatientMobile(int i, string n, int a, char g, string user, string pass)
    : Patient(i, n, a, g), username(user), password(pass), sensorData(i) {}

bool PatientMobile::login(string user, string pass) {
    if (user == username && pass == password) {
        return true;
    }
    return false;
}

void PatientMobile::generateDailyUpdate() {
    sensorData.generateAllSensorData();
}

string PatientMobile::encryptData(string plaintext, string pwd) {
    return xorCipher(plaintext, pwd);
}

string PatientMobile::decryptData(string ciphertext, string pwd) {
    return xorCipher(ciphertext, pwd);
}

void PatientMobile::sendDataToRMC2() {
    // Serialize a snapshot of the latest sensor readings and store it in RMC2.
    // (This keeps the demo simple while still making the action real.)
    ostringstream payload;
    payload << "ts=" << sensorData.getTimestamp()
            << " pulse=" << sensorData.getPulse() << "bpm"
            << " bmi=" << fixed << setprecision(1) << sensorData.getBMI()
            << " bp=" << sensorData.getSystolic() << "/" << sensorData.getDiastolic()
            << " tremor=" << (sensorData.getHandTremor() ? "yes" : "no")
            << " fall=" << (sensorData.getFallDetected() ? "yes" : "no")
            << " activity=" << sensorData.getActivityLevel() << "%";

    rmc2().storeSensorData(getid(), payload.str());

    cout << "\n[Patient Mobile] Sending daily sensor update to RMC2..." << endl;
    cout << "Stored for Patient ID: " << getid() << endl;
    cout << "Snapshot: " << payload.str() << endl;
}

void PatientMobile::viewAvailableDoctors() {
    cout << "\n  ========================================================" << endl;
    cout << "      AVAILABLE HEALTHCARE PROVIDERS" << endl;
    cout << "  ========================================================" << endl;
    cout << "\n  +-----+---------------------+-----------------------+" << endl;
    cout << "  | #   | Doctor Name       | Specialization        |" << endl;
    cout << "  +-----+---------------------+-----------------------+" << endl;
    cout << "  | 1   | Dr. Abdullah Khalid | Child Specialist     |" << endl;
    cout << "  | 2   | Dr. Shayaan Khalid | Gynecologist         |" << endl;
    cout << "  | 3   | Dr. Fahad Ali      | Cardiologist         |" << endl;
    cout << "  | 4   | Dr. Hania Amir     | Nephrologist         |" << endl;
    cout << "  | 5   | Dr. Nehaal         | Nutritionist         |" << endl;
    cout << "  +-----+---------------------+-----------------------+" << endl;
}

void PatientMobile::makeAppointment(int doctorId, string date, string time, string type) {
    string dname = "Dr. Unknown";
    if (Doctor* d = rmc2().findDoctor(doctorId)) {
        dname = d->getName();
    }
    static int nextAppointmentId = 1000;
    Appointment appt(++nextAppointmentId, id, doctorId, dname, date, time, type);
    appointments.push_back(appt);
    cout << "\n  ========================================================" << endl;
    cout << "      [OK] APPOINTMENT BOOKED SUCCESSFULLY" << endl;
    cout << "  ========================================================" << endl;
    cout << "\n  +------------- CONFIRMATION -----------------+" << endl;
    cout << "  | Appointment ID:  #" << appt.getAppointmentId() << "                   |" << endl;
    cout << "  | Patient:         " << left << setw(30) << name << "|" << endl;
    cout << "  | Doctor:          " << left << setw(30) << dname << "|" << endl;
    cout << "  | Date:            " << left << setw(30) << date << "|" << endl;
    cout << "  | Time:            " << left << setw(30) << time << "|" << endl;
    cout << "  | Type:            " << left << setw(30) << type << "|" << endl;
    cout << "  | Status:          " << left << setw(30) << appt.getStatus() << "|" << endl;
    cout << "  +-------------------------------------------+" << endl;
}

void PatientMobile::viewAppointments() const {
    cout << "\n  ========================================================" << endl;
    cout << "              MY APPOINTMENTS" << endl;
    cout << "  ========================================================" << endl;
    if (appointments.empty()) {
        cout << "\n  [INFO] No appointments scheduled yet." << endl;
    } else {
        for (size_t i = 0; i < appointments.size(); i++) {
            const auto& appt = appointments[i];
            cout << "\n  +----------- APPOINTMENT #" << (i+1) << " -----------+" << endl;
            cout << "  | ID: #" << appt.getAppointmentId() << "                       |" << endl;
            cout << "  | Doctor:    " << left << setw(30) << appt.getDoctorName() << "|" << endl;
            cout << "  | Date/Time: " << appt.getAppointmentDate() << " at " << left << setw(19) << appt.getAppointmentTime() << "|" << endl;
            cout << "  | Type:      " << left << setw(30) << appt.getConsultationType() << "|" << endl;
            cout << "  | Status:    " << left << setw(30) << appt.getStatus() << "|" << endl;
            if (!appt.getDoctorNotes().empty()) {
                cout << "  | Notes:     " << left << setw(30) << appt.getDoctorNotes().substr(0,29) << "|" << endl;
            }
            if (appt.hasRecording()) {
                cout << "  | [RECORDING] Available                       |" << endl;
            }
            cout << "  +---------------------------------------+" << endl;
        }
    }
}

bool PatientMobile::updateAppointmentFromDoctor(const Appointment& updated) {
    for (auto& appt : appointments) {
        if (appt.getAppointmentId() == updated.getAppointmentId()) {
            appt.setStatus(updated.getStatus());
            if (!updated.getDoctorNotes().empty()) {
                appt.setDoctorNotes(updated.getDoctorNotes());
            }
            if (updated.hasRecording()) {
                appt.setRecording(updated.getRecordingPath());
            }
            return true;
        }
    }
    return false;
}

void PatientMobile::updateAppointmentNotes(int appointmentId, string notes) {
    for (auto& appt : appointments) {
        if (appt.getAppointmentId() == appointmentId) {
            appt.setPatientNotes(notes);
            cout << "Notes updated successfully!" << endl;
            return;
        }
    }
    cout << "Appointment not found!" << endl;
}

void PatientMobile::viewPastData() {
    cout << "\n========== PAST SENSOR DATA ==========" << endl;
    sensorData.displayAllSensorData();
    cout << "======================================\n" << endl;
}

void PatientMobile::searchSensorData(string dataType, string date) {
    cout << "\n========== SEARCH RESULTS ==========" << endl;
    cout << "Searching for " << dataType << " on " << date << endl;
    cout << "Results found and displayed..." << endl;
    cout << "===================================\n" << endl;
}

void PatientMobile::viewStatistics() {
    cout << "\n========== HEALTH STATISTICS ==========" << endl;
    cout << "Average Pulse: 72 bpm" << endl;
    cout << "Average BMI: 24.5" << endl;
    cout << "Average Blood Pressure: 120/80 mmHg" << endl;
    cout << "Activity Level: 65%" << endl;
    cout << "Falls Detected: 0" << endl;
    cout << "========================================\n" << endl;
}

void PatientMobile::viewPrescriptions() const {
    cout << "\n========== PRESCRIPTIONS ==========" << endl;
    if (prescriptions.empty()) {
        cout << "No active prescriptions." << endl;
    } else {
        for (size_t i = 0; i < prescriptions.size(); i++) {
            cout << (i + 1) << ". " << prescriptions[i] << endl;
        }
    }
    cout << "==================================\n" << endl;
}

void PatientMobile::receivePrescription(const string& prescription) {
    prescriptions.push_back(prescription);
}

void PatientMobile::receiveRecommendation(const string& recommendation) {
    doctorRecommendations.push_back(recommendation);
}

void PatientMobile::viewEHRData() const {
    cout << "\n========== YOUR ELECTRONIC HEALTH RECORD ==========" << endl;
    cout << "Patient ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << " | Gender: " << gender << endl;
    auto& ehr = rmc2().getPatientEHRData(id);
    cout << "\n--- Updates / Notes (" << ehr.size() << ") ---" << endl;
    if (ehr.empty()) {
        cout << "No doctor updates recorded yet." << endl;
    } else {
        for (size_t i = 0; i < ehr.size(); i++) {
            cout << (i + 1) << ". " << ehr[i] << endl;
        }
    }
    cout << "===================================================\n" << endl;
}

void PatientMobile::manageAccessPermissions() {
    cout << "\n========== ACCESS PERMISSIONS MANAGER ==========" << endl;
    cout << "1. Grant Doctor Access" << endl;
    cout << "2. Revoke Doctor Access" << endl;
    cout << "3. View Access Requests" << endl;
    cout << "4. Back to Menu" << endl;
    cout << "===============================================\n" << endl;
}

void PatientMobile::grantDoctorAccess(int doctorId, vector<string> dataTypes) {
    cout << "Access granted to Doctor ID: " << doctorId << endl;
    cout << "Data types: ";
    for (const auto& dt : dataTypes) {
        cout << dt << " ";
    }
    cout << endl;

    // Persist permission in RMC2 so doctor-side features can use it.
    // (canEdit is enabled to allow EHR updates in this demo flow.)
    rmc2().grantAccess(getid(), doctorId, dataTypes, true);
}

void PatientMobile::revokeDoctorAccess(int doctorId) {
    cout << "Access revoked for Doctor ID: " << doctorId << endl;
    rmc2().revokeAccess(getid(), doctorId);
}

void PatientMobile::respondToAccessRequest(int doctorId, bool approve) {
    if (approve) {
        cout << "Access request from Doctor ID: " << doctorId << " APPROVED" << endl;
    } else {
        cout << "Access request from Doctor ID: " << doctorId << " DENIED" << endl;
    }
}

void PatientMobile::viewAccessRequests() const {
    cout << "\n========== ACCESS REQUESTS ==========" << endl;
    if (dataAccessRequests.empty()) {
        cout << "No pending access requests." << endl;
    } else {
        for (const auto& req : dataAccessRequests) {
            cout << "- " << req << endl;
        }
    }
    cout << "====================================\n" << endl;
}

string PatientMobile::getUsername() const {
    return username;
}

IoTSensors PatientMobile::getSensorData() const {
    return sensorData;
}

vector<Appointment> PatientMobile::getAppointments() const {
    return appointments;
}

void PatientMobile::display() const {
    cout << "\n  +-------------------------------- PATIENT PORTAL --------------------------------+" << endl;
    cout << "  |                                                                              |" << endl;
    cout << "  |  [1] View Available Doctors                                                |" << endl;
    cout << "  |  [2] Book New Appointment                                                  |" << endl;
    cout << "  |  [3] My Appointments                                                       |" << endl;
    cout << "  |  [4] View Health Data History                                              |" << endl;
    cout << "  |  [5] Health Statistics                                                     |" << endl;
    cout << "  |  [6] My Prescriptions                                                      |" << endl;
    cout << "  |  [7] My Electronic Health Records                                          |" << endl;
    cout << "  |  [8] Sync Daily Health Update                                              |" << endl;
    cout << "  |  [9] Logout                                                                |" << endl;
    cout << "  |                                                                              |" << endl;
    cout << "  +------------------------------------------------------------------------------+" << endl;
    cout << "\n  Select option: ";
}

void PatientMobile::displayMenu() {
    display();
}


