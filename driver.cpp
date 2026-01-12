#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <filesystem>
#include <sstream>

#include "Patient.h"
#include "Doctor.h"
#include "IoTSensors.h"
#include "PatientMobile.h"
#include "DoctorMobile.h"
#include "RMC2.h"
#include "EHR.h"
#include "Appointment.h"
#include "globals.h"

using namespace std;

// Global RMC2 instance is defined in globals.cpp
vector<PatientMobile> patientUsers;
vector<DoctorMobile> doctorUsers;

// Persistence helpers for patients
static int getNextPatientId() {
    int maxId = 0;
    for (const auto& p : rmc2().getPatients()) {
        if (p.getid() > maxId) maxId = p.getid();
    }
    return maxId + 1;
}

static void appendPersistedPatient(const Patient& p, const string& username, const string& password) {
    std::error_code ec;
    std::filesystem::create_directories("cloud_storage", ec);
    std::ofstream out("cloud_storage/patients.csv", std::ios::app);
    if (!out.is_open()) {
        cout << "[WARN] Could not persist patient record to cloud_storage/patients.csv" << endl;
        return;
    }
    // CSV: id,name,age,gender,email,phone,username,password
    out << p.getid() << "," << p.getName() << "," << p.getage() << "," << p.getgender()
        << "," << p.getEmail() << "," << p.getPhone() << "," << username << "," << password << "\n";
}

static void loadPersistedPatients() {
    std::ifstream in("cloud_storage/patients.csv");
    if (!in.is_open()) {
        return; // No persisted patients yet
    }
    string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        string idStr, name, ageStr, genderStr, email, phone, username, password;
        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, ageStr, ',');
        std::getline(ss, genderStr, ',');
        std::getline(ss, email, ',');
        std::getline(ss, phone, ',');
        std::getline(ss, username, ',');
        std::getline(ss, password, ',');
        if (idStr.empty() || ageStr.empty() || genderStr.empty()) continue;
        int id = std::stoi(idStr);
        int age = std::stoi(ageStr);
        char gender = genderStr.empty() ? 'U' : genderStr[0];
        Patient p(id, name, age, gender, email, phone);
        rmc2().addPatient(p);
        patientUsers.push_back(PatientMobile(id, name, age, gender, username, password));
    }
}

// Persistence helpers for doctors
static int getNextDoctorId() {
    int maxId = 0;
    for (const auto& d : rmc2().getDoctors()) {
        if (d.getId() > maxId) maxId = d.getId();
    }
    return maxId + 1;
}

static void appendPersistedDoctor(const Doctor& d, const string& username, const string& password) {
    std::error_code ec;
    std::filesystem::create_directories("cloud_storage", ec);
    std::ofstream out("cloud_storage/doctors.csv", std::ios::app);
    if (!out.is_open()) {
        cout << "[WARN] Could not persist doctor record to cloud_storage/doctors.csv" << endl;
        return;
    }
    // CSV: id,name,specialization,qualification,email,phone,years,username,password
    out << d.getId() << "," << d.getName() << "," << d.getSpecialization() << "," << d.getQualification()
        << "," << d.getEmail() << "," << d.getPhone() << "," << d.getYearsOfExperience()
        << "," << username << "," << password << "\n";
}

static void loadPersistedDoctors() {
    std::ifstream in("cloud_storage/doctors.csv");
    if (!in.is_open()) {
        return; // No persisted doctors yet
    }
    string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        string idStr, name, specialization, qualification, email, phone, yearsStr, username, password;
        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, specialization, ',');
        std::getline(ss, qualification, ',');
        std::getline(ss, email, ',');
        std::getline(ss, phone, ',');
        std::getline(ss, yearsStr, ',');
        std::getline(ss, username, ',');
        std::getline(ss, password, ',');
        if (idStr.empty() || yearsStr.empty()) continue;
        int id = std::stoi(idStr);
        int years = std::stoi(yearsStr);
        // Avoid duplicate if already present
        if (rmc2().findDoctor(id) == nullptr) {
            Doctor d(id, name, specialization, qualification, email, phone, years);
            rmc2().addDoctor(d);
            doctorUsers.push_back(DoctorMobile(d.getId(), d.getName(), d.getSpecialization(), d.getQualification(), d.getEmail(), d.getPhone(), d.getYearsOfExperience(), username, password));
        }
    }
}

static void syncAppointmentToPatient(const Appointment& updated) {
    for (auto& patient : patientUsers) {
        if (patient.getid() == updated.getPatientId()) {
            patient.updateAppointmentFromDoctor(updated);
            break;
        }
    }
}

static PatientMobile* findPatientUser(int patientId) {
    for (auto& patient : patientUsers) {
        if (patient.getid() == patientId) {
            return &patient;
        }
    }
    return nullptr;
}

void patientSignup() {
    cout << "\n  +--------------------------- PATIENT SIGNUP ---------------------------+" << endl;
    cout << "  |                                                                      |" << endl;
    
    string name, email, phone, username, password, genderStr;
    int age;
    char gender;
    
    cout << "  | Name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "  | Age: ";
    cin >> age;
    
    cout << "  | Gender (M/F): ";
    cin >> gender;
    
    cout << "  | Email: ";
    cin.ignore();
    getline(cin, email);
    
    cout << "  | Phone: ";
    getline(cin, phone);
    
    cout << "  | Username: ";
    getline(cin, username);
    
    cout << "  | Password: ";
    getline(cin, password);
    
    // Create new patient with next available ID
    int nextPatientId = getNextPatientId();
    Patient newPatient(nextPatientId, name, age, gender, email, phone);
    
    rmc2().addPatient(newPatient);
    patientUsers.push_back(PatientMobile(newPatient.getid(), newPatient.getName(), 
                                         newPatient.getage(), newPatient.getgender(), 
                                         username, password));
    
    // Persist to file so patient remains across runs
    appendPersistedPatient(newPatient, username, password);
    
    cout << "  |                                                                      |" << endl;
    cout << "  |  [SUCCESS] Patient registered successfully!                         |" << endl;
    cout << "  |  Patient ID: " << newPatient.getid() << " | Username: " << username << " |" << endl;
    cout << "  +----------------------------------------------------------------------+" << endl;
}

void adminAddDoctor() {
    cout << "\n  +--------------------------- ADD NEW DOCTOR ---------------------------+" << endl;
    cout << "  |                                                                      |" << endl;
    
    string name, specialization, qualification, email, phone, username, password;
    int yearsOfExp;
    
    cout << "  | Name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "  | Specialization: ";
    getline(cin, specialization);
    
    cout << "  | Qualification: ";
    getline(cin, qualification);
    
    cout << "  | Email: ";
    getline(cin, email);
    
    cout << "  | Phone: ";
    getline(cin, phone);
    
    cout << "  | Years of Experience: ";
    cin >> yearsOfExp;
    
    cout << "  | Username: ";
    cin.ignore();
    getline(cin, username);
    
    cout << "  | Password: ";
    getline(cin, password);
    
    // Create new doctor with next available ID
    int nextDoctorId = getNextDoctorId();
    Doctor newDoctor(nextDoctorId, name, specialization, qualification, email, phone, yearsOfExp);
    
    rmc2().addDoctor(newDoctor);
    doctorUsers.push_back(DoctorMobile(newDoctor.getId(), newDoctor.getName(), 
                                       newDoctor.getSpecialization(), newDoctor.getQualification(),
                                       newDoctor.getEmail(), newDoctor.getPhone(), 
                                       newDoctor.getYearsOfExperience(), username, password));
    
    // Persist to file so doctor remains across runs
    appendPersistedDoctor(newDoctor, username, password);
    
    cout << "  |                                                                      |" << endl;
    cout << "  |  [SUCCESS] Doctor added successfully!                               |" << endl;
    cout << "  |  Doctor ID: " << newDoctor.getId() << " | Username: " << username << " |" << endl;
    cout << "  +----------------------------------------------------------------------+" << endl;
}

void initializeSystem() {
    // Load previously registered patients from file
    loadPersistedPatients();
    // Load previously registered doctors from file
    loadPersistedDoctors();
    
    // Seed data: Initialize with 5 Doctors only (patients sign up dynamically)
    vector<Doctor> doctors = {
        Doctor(101, "Dr. Abdullah Khalid", "Child Specialist", "MBBS, FCPS", "abdullah.khalid@hospital.com", "300-100-1001", 10),
        Doctor(102, "Dr. Shayaan Khalid", "Gynecologist", "MBBS, FCPS", "shayaan.khalid@hospital.com", "300-100-1002", 8),
        Doctor(103, "Dr. Fahad Ali", "Cardiologist", "MBBS, MD", "fahad.ali@hospital.com", "300-100-1003", 7),
        Doctor(104, "Dr. Hania Amir", "Nephrologist", "MBBS, MD", "hania.amir@hospital.com", "300-100-1004", 9),
        Doctor(105, "Dr. Nehaal", "Nutritionist", "MBBS", "nehaal@hospital.com", "300-100-1005", 12)
    };
    
    // Add seed doctors (skip if already present via persisted file)
    for (const auto& d : doctors) {
        if (rmc2().findDoctor(d.getId()) == nullptr) {
            rmc2().addDoctor(d);
            doctorUsers.push_back(DoctorMobile(d.getId(), d.getName(), d.getSpecialization(),
                                              d.getQualification(), d.getEmail(), d.getPhone(), 
                                              d.getYearsOfExperience(), 
                                              "doctor" + to_string(d.getId() - 100), 
                                              "pass" + to_string(d.getId() - 100)));
        }
    }
}

void displayMainMenu() {
    cout << "\n";
    cout << "========================================================" << endl;
    cout << "         HEALTHCARE MANAGEMENT APPLICATION (APP)" << endl;
    cout << "    Professional Remote Health Monitoring Platform" << endl;
    cout << "========================================================" << endl;
    cout << "\n  +------------------------ MAIN MENU ----------------------+" << endl;
    cout << "  |                                                        |" << endl;
    cout << "  |  [1] Patient Portal (Login)                           |" << endl;
    cout << "  |  [2] Patient Sign Up                                  |" << endl;
    cout << "  |  [3] Doctor/Healthcare Provider Portal                |" << endl;
    cout << "  |  [4] System Administrator                             |" << endl;
    cout << "  |  [5] Exit System                                       |" << endl;
    cout << "  |                                                        |" << endl;
    cout << "  +------------ -----------------------------------------------+" << endl;
    cout << "\n  Enter your choice: ";
}

void patientPortal() {
    string username, password;
    cout << "\n========================================================" << endl;
    cout << "                    PATIENT LOGIN" << endl;
    cout << "========================================================" << endl;
    cout << "\n  [*] Demo Credentials: patient1/pass1, patient2/pass2, etc." << endl;
    cout << "\n  Username: ";
    cin >> username;
    cout << "  Password: ";
    cin >> password;
    
    // Find and authenticate patient
    PatientMobile* currentPatient = nullptr;
    for (auto& patient : patientUsers) {
        if (patient.login(username, password)) {
            currentPatient = &patient;
            break;
        }
    }
    
    if (!currentPatient) {
        cout << "\n  [ERROR] Invalid credentials! Please try again." << endl;
        return;
    }
    
    cout << "\n  [OK] Login successful!" << endl;
    cout << "\n========================================================" << endl;
    cout << "  Welcome, " << left << setw(36) << currentPatient->getName() << "" << endl;
    cout << "========================================================" << endl;
    
    int patientChoice = 0;
    while (patientChoice != 9) {
        currentPatient->displayMenu();
        cin >> patientChoice;
        system("cls");
        
        switch (patientChoice) {
            case 1: {
                currentPatient->viewAvailableDoctors();
                break;
            }
            case 2: {
                currentPatient->viewAvailableDoctors();
                int doctorChoice;
                cout << "\n  Select Doctor (1-5): ";
                cin >> doctorChoice;
                if (doctorChoice < 1 || doctorChoice > 5) {
                    cout << "\n  [ERROR] Invalid selection!" << endl;
                    break;
                }
                int doctorId = 100 + doctorChoice;
                cout << "\n  [OK] Selected: " << rmc2().findDoctor(doctorId)->getName() << endl;
                cout << "\n  +----------- APPOINTMENT DETAILS -----------+" << endl;
                string date, time;
                cout << "  | Date (YYYY-MM-DD): ";
                cin >> date;
                cout << "  | Time (HH:MM): ";
                cin >> time;
                cout << "  | Consultation Type:" << endl;
                cout << "  |   [1] Audio Call" << endl;
                cout << "  |   [2] Video Call" << endl;
                cout << "  +-------------------------------------------+" << endl;
                int typeChoice;
                cin >> typeChoice;
                string type = (typeChoice == 1 ? "Audio Call" : "Video Call");
                currentPatient->makeAppointment(doctorId, date, time, type);
                // Mirror the appointment to the selected doctor's schedule
                {
                    auto appts = currentPatient->getAppointments();
                    if (!appts.empty()) {
                        const Appointment& newAppt = appts.back();
                        for (auto &doc : doctorUsers) {
                            if (doc.getId() == doctorId) {
                                doc.addAppointment(newAppt);
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case 3: {
                currentPatient->viewAppointments();
                break;
            }
            case 4: {
                currentPatient->viewPastData();
                break;
            }
            case 5: {
                currentPatient->viewStatistics();
                break;
            }
            case 6: {
                currentPatient->viewPrescriptions();
                break;
            }
            case 7: {
                currentPatient->viewEHRData();
                break;
            }
            case 8: {
                currentPatient->generateDailyUpdate();
                currentPatient->sendDataToRMC2();
                break;
            }
            case 9: {
                cout << "Logged out successfully!" << endl;
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
        }
        
        if (patientChoice != 9) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
        }
    }
}

void doctorPortal() {
    string username, password;
    cout << "\n========================================================" << endl;
    cout << "         HEALTHCARE PROVIDER LOGIN" << endl;
    cout << "========================================================" << endl;
    cout << "\n  [*] Demo Credentials: doctor1/pass1, doctor2/pass2, etc." << endl;
    cout << "\n  Username: ";
    cin >> username;
    cout << "  Password: ";
    cin >> password;
    
    // Find and authenticate doctor
    DoctorMobile* currentDoctor = nullptr;
    for (auto& doctor : doctorUsers) {
        if (doctor.login(username, password)) {
            currentDoctor = &doctor;
            break;
        }
    }
    
    if (!currentDoctor) {
        cout << "\n  [ERROR] Invalid credentials! Please try again." << endl;
        return;
    }
    
    cout << "\n  [OK] Login successful!" << endl;
    cout << "\n========================================================" << endl;
    cout << "  Dr. " << left << setw(51) << currentDoctor->getName() << "" << endl;
    cout << "  " << left << setw(54) << currentDoctor->getSpecialization() << "" << endl;
    cout << "========================================================" << endl;
    
    int doctorChoice = 0;
    while (doctorChoice != 10) {
        currentDoctor->displayMenu();
        cin >> doctorChoice;
        system("cls");
        
        switch (doctorChoice) {
            case 1: {
                currentDoctor->viewAppointments();
                break;
            }
            case 2: {
                currentDoctor->viewAppointments();
                int apptId, action;
                cout << "\n  Enter Appointment ID or list number: ";
                cin >> apptId;
                cout << "1. Accept, 2. Reject: ";
                cin >> action;
                if (action == 1) {
                    currentDoctor->acceptAppointmentRequest(apptId);
                } else {
                    currentDoctor->rejectAppointmentRequest(apptId);
                }

                Appointment updated;
                if (currentDoctor->tryGetAppointment(apptId, updated)) {
                    syncAppointmentToPatient(updated);
                }
                break;
            }
            case 3: {
                int patientId;
                cout << "Enter Patient ID: ";
                cin >> patientId;
                if (!rmc2().findPatient(patientId)) {
                    cout << "[ERROR] Invalid Patient ID. Ask patient to sign up first." << endl;
                    break;
                }
                currentDoctor->viewPatientConsultationHistory(patientId);
                break;
            }
            case 4: {
                int patientId;
                string dataType, dateRange;
                cout << "Enter Patient ID: ";
                cin >> patientId;
                if (!rmc2().findPatient(patientId)) {
                    cout << "[ERROR] Invalid Patient ID. Ask patient to sign up first." << endl;
                    break;
                }
                cout << "Enter Data Type (1=Vitals, 2=Movement, 3=Complete): ";
                cin >> dataType;
                cout << "Enter Date Range (YYYY-MM-DD to YYYY-MM-DD): ";
                cin.ignore();
                getline(cin, dateRange);
                currentDoctor->searchPatientData(patientId, dataType, dateRange);
                break;
            }
            case 5: {
                int patientId;
                cout << "Enter Patient ID to Request Data: ";
                cin >> patientId;
                vector<string> dataTypes = {"Vitals", "Movement"};
                currentDoctor->requestPatientDataAccess(patientId, dataTypes);
                break;
            }
            case 6: {
                int patientId;
                cout << "Enter Patient ID: ";
                cin >> patientId;
                if (!rmc2().findPatient(patientId)) {
                    cout << "[ERROR] Invalid Patient ID. Ask patient to sign up first." << endl;
                    break;
                }
                currentDoctor->viewPatientEHR(patientId);
                break;
            }
            case 7: {
                int patientId;
                string field, value;
                cout << "Enter Patient ID: ";
                cin >> patientId;
                if (!rmc2().findPatient(patientId)) {
                    cout << "[ERROR] Invalid Patient ID. Ask patient to sign up first." << endl;
                    break;
                }
                cout << "Enter Field to Update: ";
                cin.ignore();
                getline(cin, field);
                cout << "Enter New Value: ";
                getline(cin, value);
                currentDoctor->editPatientEHR(patientId, field, value);
                break;
            }
            case 8: {
                int patientId;
                string prescription;
                cout << "Enter Patient ID: ";
                cin >> patientId;
                if (!rmc2().findPatient(patientId)) {
                    cout << "[ERROR] Invalid Patient ID. Ask patient to sign up first." << endl;
                    break;
                }
                cout << "Enter Prescription: ";
                cin.ignore();
                getline(cin, prescription);
                currentDoctor->addPrescription(patientId, prescription);

                // Make it visible in the patient portal immediately.
                if (PatientMobile* p = findPatientUser(patientId)) {
                    const string entry = "Dr. " + currentDoctor->getName() + " (ID: " + to_string(currentDoctor->getId()) + "): " + prescription;
                    p->receivePrescription(entry);
                    rmc2().addEHRData(patientId, "PRESCRIPTION: " + entry);
                }
                break;
            }
            case 9: {
                currentDoctor->viewAppointments();
                int apptId;
                string notes;
                cout << "\n  Enter Appointment ID: ";
                cin >> apptId;
                cout << "Enter Doctor Notes: ";
                cin.ignore();
                getline(cin, notes);
                currentDoctor->completeAppointment(apptId, notes);

                Appointment updated;
                if (currentDoctor->tryGetAppointment(apptId, updated)) {
                    syncAppointmentToPatient(updated);
                }
                break;
            }
            case 10: {
                cout << "Logged out successfully!" << endl;
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
        }
        
        if (doctorChoice != 10) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
        }
    }
}

void adminPortal() {
    int adminChoice = 0;
    while (adminChoice != 6) {
        cout << "\n  +---------------------- ADMIN PORTAL ----------------------+" << endl;
        cout << "  |                                                          |" << endl;
        cout << "  |  [1] View All Patients                                  |" << endl;
        cout << "  |  [2] View All Doctors                                   |" << endl;
        cout << "  |  [3] Add New Doctor                                     |" << endl;
        cout << "  |  [4] Display Sample IoT Sensor Data                     |" << endl;
        cout << "  |  [5] Save System Data                                   |" << endl;
        cout << "  |  [6] Back to Main Menu                                  |" << endl;
        cout << "  |                                                          |" << endl;
        cout << "  +----------------------------------------------------------+" << endl;
        cout << "\n  Enter choice: ";
        cin >> adminChoice;
        system("cls");
        
        switch (adminChoice) {
            case 1: {
                rmc2().displayAllPatients();
                break;
            }
            case 2: {
                rmc2().displayAllDoctors();
                break;
            }
            case 3: {
                adminAddDoctor();
                break;
            }
            case 4: {
                cout << "\n========== SAMPLE IoT SENSOR DATA ==========" << endl;
                IoTSensors sample(1);
                sample.displayAllSensorData();
                IoTSensors sample2(2);
                sample2.displayAllSensorData();
                break;
            }
            case 5: {
                rmc2().saveAllData();
                break;
            }
            case 6: {
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
        }
        
        if (adminChoice != 6) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
        }
    }
}

int main() {
    srand(time(0));
    
    cout << "\n";
    cout << string(70, '=') << endl;
    cout << setw(70) << right << "HEALTHCARE MANAGEMENT APPLICATION" << endl;
    cout << setw(70) << right << "Professional Remote Health Monitoring" << endl;
    cout << string(70, '=') << endl;
    
    // Initialize system with sample data
    initializeSystem();
    
    int mainChoice = 0;
    while (mainChoice != 5) {
        displayMainMenu();
        cin >> mainChoice;
        system("cls");
        
        switch (mainChoice) {
            case 1: {
                patientPortal();
                break;
            }
            case 2: {
                patientSignup();
                break;
            }
            case 3: {
                doctorPortal();
                break;
            }
            case 4: {
                adminPortal();
                break;
            }
            case 5: {
                cout << "\n========== THANK YOU FOR USING RMC2 ==========" << endl;
                cout << "System shutting down..." << endl;
                cout << "Goodbye!" << endl;
                cout << "============================================\n" << endl;
                break;
            }
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        
        if (mainChoice != 5) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
        }
    }
    
    return 0;
}

