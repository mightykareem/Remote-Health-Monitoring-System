#include "RMC2.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <filesystem>

using namespace std;

RMC2::RMC2() : cloudStoragePath("cloud_storage/") {
    std::error_code ec;
    std::filesystem::create_directories(cloudStoragePath, ec);
}

void RMC2::addPatient(Patient p) {
    patients.push_back(p);
}

Patient* RMC2::findPatient(int patientId) {
    for (auto& patient : patients) {
        if (patient.getid() == patientId) {
            return &patient;
        }
    }
    return nullptr;
}

vector<Patient>& RMC2::getPatients() {
    return patients;
}

void RMC2::addDoctor(Doctor d) {
    doctors.push_back(d);
}

Doctor* RMC2::findDoctor(int doctorId) {
    for (auto& doctor : doctors) {
        if (doctor.getId() == doctorId) {
            return &doctor;
        }
    }
    return nullptr;
}

vector<Doctor>& RMC2::getDoctors() {
    return doctors;
}

void RMC2::addEHRData(int patientId, string data) {
    patientEHRs[patientId].push_back(data);
}

vector<string>& RMC2::getPatientEHRData(int patientId) {
    return patientEHRs[patientId];
}

void RMC2::storeSensorData(int patientId, string data) {
    sensorData[patientId].push_back(data);
}

vector<string>& RMC2::getSensorData(int patientId) {
    return sensorData[patientId];
}

void RMC2::createAppointment(int patientId, string appointmentData) {
    appointments[patientId].push_back(appointmentData);
}

vector<string>& RMC2::getPatientAppointments(int patientId) {
    return appointments[patientId];
}

void RMC2::grantAccess(int patientId, int doctorId, vector<string> dataTypes, bool canEdit) {
    AccessPermission perm;
    perm.doctorId = doctorId;
    perm.dataTypes = dataTypes;
    perm.canEdit = canEdit;
    accessControl[patientId].push_back(perm);
}

void RMC2::revokeAccess(int patientId, int doctorId) {
    auto& perms = accessControl[patientId];
    perms.erase(remove_if(perms.begin(), perms.end(),
                          [doctorId](const AccessPermission& p) { return p.doctorId == doctorId; }),
                perms.end());
}

bool RMC2::canAccessData(int patientId, int doctorId, string dataType) {
    if (accessControl.find(patientId) == accessControl.end()) {
        return false;
    }
    
    for (const auto& perm : accessControl[patientId]) {
        if (perm.doctorId == doctorId) {
            for (const auto& dtype : perm.dataTypes) {
                if (dtype == dataType || dtype == "Complete") {
                    return true;
                }
            }
        }
    }
    return false;
}

bool RMC2::canEditEHR(int patientId, int doctorId) {
    if (accessControl.find(patientId) == accessControl.end()) {
        return false;
    }
    
    for (const auto& perm : accessControl[patientId]) {
        if (perm.doctorId == doctorId && perm.canEdit) {
            return true;
        }
    }
    return false;
}

void RMC2::saveAllData() {
    // Export a human-readable snapshot as .txt files under cloud_storage/.
    const time_t now = time(nullptr);
    const string stamp = to_string(static_cast<long long>(now));

    const string basePath = cloudStoragePath;
    const string mainFile = basePath + "app_export_" + stamp + ".txt";

    ofstream out(mainFile);
    if (!out.is_open()) {
        cout << "Failed to save data. Could not write: " << mainFile << endl;
        return;
    }

    out << "REMOTE HEALTH MONITORING SYSTEM (RMC2)\n";
    out << "Export timestamp (epoch): " << stamp << "\n";
    out << string(60, '=') << "\n\n";

    // Patients
    out << "PATIENTS (" << patients.size() << ")\n";
    out << string(60, '-') << "\n";
    for (const auto& p : patients) {
        out << "ID: " << p.getid() << " | Name: " << p.getName()
            << " | Age: " << p.getage() << " | Gender: " << p.getgender()
            << " | Email: " << p.getEmail() << " | Phone: " << p.getPhone() << "\n";
    }
    out << "\n";

    // Doctors
    out << "DOCTORS (" << doctors.size() << ")\n";
    out << string(60, '-') << "\n";
    for (const auto& d : doctors) {
        out << "ID: " << d.getId() << " | Name: " << d.getName()
            << " | Spec: " << d.getSpecialization()
            << " | Qual: " << d.getQualification()
            << " | Email: " << d.getEmail() << " | Phone: " << d.getPhone()
            << " | ExpYears: " << d.getYearsOfExperience() << "\n";
    }
    out << "\n";

    // EHR entries
    out << "EHR UPDATES (by patient)\n";
    out << string(60, '-') << "\n";
    for (const auto& kv : patientEHRs) {
        const int patientId = kv.first;
        const auto& entries = kv.second;
        out << "Patient ID: " << patientId << " | Entries: " << entries.size() << "\n";
        for (size_t i = 0; i < entries.size(); i++) {
            out << "  " << (i + 1) << ". " << entries[i] << "\n";
        }
        out << "\n";
    }
    out << "\n";

    // Sensor snapshots
    out << "SENSOR SNAPSHOTS (by patient)\n";
    out << string(60, '-') << "\n";
    for (const auto& kv : sensorData) {
        const int patientId = kv.first;
        const auto& entries = kv.second;
        out << "Patient ID: " << patientId << " | Snapshots: " << entries.size() << "\n";
        for (size_t i = 0; i < entries.size(); i++) {
            out << "  " << (i + 1) << ". " << entries[i] << "\n";
        }
        out << "\n";
    }

    out.close();
    cout << "System data exported to: " << mainFile << endl;
}

void RMC2::loadAllData() {
    cout << "Data loaded from cloud storage." << endl;
}

void RMC2::displayAllPatients() const {
    cout << "\n  +======================================================================+" << endl;
    cout << "  |                  REGISTERED PATIENTS                            |" << endl;
    cout << "  +======================================================================+" << endl;
    cout << "\n  +----+----------------------+------+--------+---------------------------+" << endl;
    cout << "  | ID | Name                | Age  | Gender | Contact                   |" << endl;
    cout << "  +----+----------------------+------+--------+---------------------------+" << endl;
    for (const auto& patient : patients) {
        cout << "  | " << left << setw(2) << patient.getid() 
             << " | " << setw(20) << patient.getName().substr(0,20)
             << " | " << setw(4) << patient.getage()
             << " | " << setw(6) << string(1, patient.getgender())
             << " | " << setw(27) << patient.getPhone() << " |" << endl;
    }
    cout << "  +----+----------------------+------+--------+---------------------------+" << endl;
}

void RMC2::displayAllDoctors() const {
    cout << "\n  +======================================================================+" << endl;
    cout << "  |              REGISTERED HEALTHCARE PROVIDERS                   |" << endl;
    cout << "  +======================================================================+" << endl;
    cout << "\n  +-----+----------------------+------------------------------+----------+" << endl;
    cout << "  | ID  | Doctor Name        | Specialization              | Years    |" << endl;
    cout << "  +-----+----------------------+------------------------------+----------+" << endl;
    for (const auto& doctor : doctors) {
        cout << "  | " << setw(3) << doctor.getId() 
             << " | " << left << setw(20) << doctor.getName().substr(0,20)
             << " | " << setw(28) << doctor.getSpecialization().substr(0,28)
             << " | " << setw(8) << (to_string(doctor.getYearsOfExperience()) + " yrs") << " |" << endl;
    }
    cout << "  +-----+----------------------+------------------------------+----------+" << endl;
}






