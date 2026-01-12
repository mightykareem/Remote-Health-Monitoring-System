#include "DoctorMobile.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>
#include "globals.h"
#include "RMC2.h"

using namespace std;

static const Appointment* resolveAppointmentConst(const vector<Appointment>& appointments, int appointmentIdOrIndex) {
    for (const auto& appt : appointments) {
        if (appt.getAppointmentId() == appointmentIdOrIndex) {
            return &appt;
        }
    }
    if (appointmentIdOrIndex >= 1 && appointmentIdOrIndex <= static_cast<int>(appointments.size())) {
        return &appointments[appointmentIdOrIndex - 1];
    }
    return nullptr;
}

static Appointment* resolveAppointment(vector<Appointment>& appointments, int appointmentIdOrIndex) {
    for (auto& appt : appointments) {
        if (appt.getAppointmentId() == appointmentIdOrIndex) {
            return &appt;
        }
    }
    if (appointmentIdOrIndex >= 1 && appointmentIdOrIndex <= static_cast<int>(appointments.size())) {
        return &appointments[appointmentIdOrIndex - 1];
    }
    return nullptr;
}

static string formatPatientLabel(int patientId) {
    if (Patient* p = rmc2().findPatient(patientId)) {
           return p->getName() + " (ID: " + to_string(patientId) + ")"; 
    }
    return "ID: " + to_string(patientId);
}

DoctorMobile::DoctorMobile() : Doctor(), username(""), password(""), numberofAppointments(0) {}

DoctorMobile::DoctorMobile(string n, string s)
    : Doctor(0, n, s, "MBBS", "doc@hospital.com", "123-456-7890", 5), 
      username(""), password(""), numberofAppointments(0) {}

DoctorMobile::DoctorMobile(int id, string n, string s, string qual, string e, string p, int years, string user, string pass)
    : Doctor(id, n, s, qual, e, p, years), username(user), password(pass), numberofAppointments(0) {}

bool DoctorMobile::login(string user, string pass) {
    if (user == username && pass == password) {
        return true;
    }
    return false;
}

void DoctorMobile::viewAppointments() const {
    cout << "\n  +===========================================================+" << endl;
    cout << "  |              MY APPOINTMENT SCHEDULE                     |" << endl;
    cout << "  +===========================================================+" << endl;
    if (appointments.empty()) {
        cout << "\n  [*] No appointments scheduled." << endl;
    } else {
        cout << "\n  +----+----------+----------------------+------------+--------------+" << endl;
        cout << "  | #  | Appt ID  | Patient              | Date       | Status       |" << endl;
        cout << "  +----+----------+----------------------+------------+--------------+" << endl;
        for (size_t i = 0; i < appointments.size(); i++) {
            const auto& appt = appointments[i];
            string patientName = "Unknown";
                if (Patient* p = rmc2().findPatient(appt.getPatientId())) {
                patientName = p->getName();
            }
            cout << "  | " << left << setw(2) << (i+1) 
                 << " | " << setw(8) << appt.getAppointmentId()
                 << " | " << setw(20) << patientName.substr(0,20)
                 << " | " << setw(10) << appt.getAppointmentDate()
                 << " | " << setw(12) << appt.getStatus() << " |" << endl;
        }
        cout << "  +----+----------+----------------------+------------+--------------+" << endl;
    }
}

void DoctorMobile::acceptAppointmentRequest(int appointmentId) {
    if (Appointment* appt = resolveAppointment(appointments, appointmentId)) {
        appt->setStatus("Confirmed");
        cout << "Appointment accepted." << endl;
        cout << "ApptID: " << appt->getAppointmentId()
             << " | Patient: " << formatPatientLabel(appt->getPatientId())
             << " | Date: " << appt->getAppointmentDate()
             << " | Time: " << appt->getAppointmentTime()
             << " | Status: " << appt->getStatus() << endl;
        return;
    }
    cout << "Appointment not found!" << endl;
}

void DoctorMobile::rejectAppointmentRequest(int appointmentId) {
    if (Appointment* appt = resolveAppointment(appointments, appointmentId)) {
        appt->setStatus("Rejected");
        cout << "Appointment rejected." << endl;
        cout << "ApptID: " << appt->getAppointmentId()
             << " | Patient: " << formatPatientLabel(appt->getPatientId())
             << " | Date: " << appt->getAppointmentDate()
             << " | Time: " << appt->getAppointmentTime()
             << " | Status: " << appt->getStatus() << endl;
        return;
    }
    cout << "Appointment not found!" << endl;
}

void DoctorMobile::completeAppointment(int appointmentId, string doctorNotes) {
    if (Appointment* appt = resolveAppointment(appointments, appointmentId)) {
        appt->setStatus("Completed");
        appt->setDoctorNotes(doctorNotes);
        appt->setRecording("recordings/appt_" + to_string(appt->getAppointmentId()) + ".mp4");
        {
            std::error_code ec;
            std::filesystem::create_directories("cloud_storage/consultations", ec);
            const int pid = appt->getPatientId();
            const std::string path = "cloud_storage/consultations/patient_" + to_string(pid) + ".txt";
            std::ofstream log(path, std::ios::app);
            if (log.is_open()) {
                log << appt->getAppointmentDate() << " | Doctor: " << getName() << " (ID: " << getId() << ")"
                    << " | ApptID: " << appt->getAppointmentId() << " | Notes: " << doctorNotes << "\n";
            }
        }
        cout << "Appointment completed. Notes saved." << endl;
        cout << "ApptID: " << appt->getAppointmentId()
             << " | Patient: " << formatPatientLabel(appt->getPatientId())
             << " | Recording: " << appt->getRecordingPath()
             << " | Status: " << appt->getStatus() << endl;
        return;
    }
    cout << "Appointment not found!" << endl;
}

void DoctorMobile::cancelAppointment(int appointmentId) {
    if (appointmentId >= 1 && appointmentId <= static_cast<int>(appointments.size())) {
        appointments.erase(appointments.begin() + (appointmentId - 1));
        cout << "Appointment cancelled!" << endl;
        return;
    }

    auto it = find_if(appointments.begin(), appointments.end(),
                      [appointmentId](const Appointment& a) { return a.getAppointmentId() == appointmentId; });
    if (it != appointments.end()) {
        appointments.erase(it);
        cout << "Appointment cancelled!" << endl;
        return;
    }
    cout << "Appointment not found!" << endl;
}

bool DoctorMobile::tryGetAppointment(int appointmentIdOrIndex, Appointment& out) const {
    if (const Appointment* appt = resolveAppointmentConst(appointments, appointmentIdOrIndex)) {
        out = *appt;
        return true;
    }
    return false;
}

void DoctorMobile::viewPatientConsultationHistory(int patientId) {
    cout << "\n  +====================== CONSULTATION HISTORY ======================+" << endl;
    cout << "  |  Patient ID: " << patientId << "                                             |" << endl;
    cout << "  +================================================================+" << endl;
    std::error_code ec;
    std::filesystem::create_directories("cloud_storage/consultations", ec);
    const std::string path = "cloud_storage/consultations/patient_" + to_string(patientId) + ".txt";
    std::ifstream in(path);
    if (!in.is_open()) {
        cout << "\n  [*] No consultation records found." << endl;
        cout << "  (Complete an appointment to create records.)" << endl;
        return;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    if (lines.empty()) {
        cout << "\n  [*] No consultation records found." << endl;
        return;
    }
    cout << "\n  +----+--------------------------------------------------------------+" << endl;
    cout << "  | #  | Entry                                                       |" << endl;
    cout << "  +----+--------------------------------------------------------------+" << endl;
    for (size_t i = 0; i < lines.size(); ++i) {
        cout << "  | " << setw(2) << (i + 1) << " | " << lines[i] << endl;
    }
    cout << "  +----+--------------------------------------------------------------+" << endl;
}

void DoctorMobile::searchPatientData(int patientId, string dataType, string dateRange) {
    // Validate patient exists
    if (!rmc2().findPatient(patientId)) {
        cout << "\n[ERROR] Patient ID " << patientId << " not found. Ask patient to sign up first." << endl;
        return;
    }

    // Normalize data type: support numeric aliases
    string dt = dataType;
    for (auto& ch : dt) ch = static_cast<char>(tolower(ch));
    if (dt == "1") dt = "Vitals"; else if (dt == "2") dt = "Movement"; else if (dt == "3") dt = "Complete";
    if (dt == "vitals" ) dt = "Vitals";
    else if (dt == "movement") dt = "Movement";
    else if (dt == "complete") dt = "Complete";

    cout << "\n  +========================== SEARCH RESULTS ==========================+" << endl;
    cout << "  |  Patient ID: " << patientId << "" << endl;
    cout << "  |  Data Type:  " << dt << "" << endl;
    cout << "  |  Date Range: " << dateRange << "" << endl;
    cout << "  +==================================================================+" << endl;

    // Demo output (no persisted sensor ingestion yet)
    cout << "\n  Results:" << endl;
    if (dt == "Vitals") {
        cout << "  - Pulse: 72 bpm" << endl;
        cout << "  - BMI: 24.5" << endl;
        cout << "  - Blood Pressure: 120/80 mmHg" << endl;
    } else if (dt == "Movement") {
        cout << "  - Steps: 10,423" << endl;
        cout << "  - Active Minutes: 57" << endl;
    } else {
        cout << "  - Summary: Basic vitals and movement available (demo)." << endl;
    }
    cout << "  ===================================================================\n" << endl;
}

void DoctorMobile::requestPatientDataAccess(int patientId, vector<string> dataTypes) {
    patientDataAccessRequests.push_back("Request for Patient " + to_string(patientId));
    cout << "\nData access request sent to Patient " << patientId << endl;
    cout << "Requesting access to: ";
    for (const auto& dt : dataTypes) {
        cout << dt << " ";
    }
    cout << endl;
}

void DoctorMobile::viewAccessRequests() const {
    cout << "\n========== PENDING ACCESS REQUESTS ==========" << endl;
    if (patientDataAccessRequests.empty()) {
        cout << "No pending access requests." << endl;
    } else {
        for (size_t i = 0; i < patientDataAccessRequests.size(); i++) {
            cout << i + 1 << ". " << patientDataAccessRequests[i] << endl;
        }
    }
    cout << "=============================================\n" << endl;
}

void DoctorMobile::viewPatientEHR(int patientId) {
    cout << "\n========== PATIENT EHR - ID " << patientId << " ==========" << endl;

    Patient* p = rmc2().findPatient(patientId);
    if (!p) {
        cout << "Patient not found in system. Valid IDs are 1-10 in the sample data." << endl;
        cout << "============================================\n" << endl;
        return;
    }

    cout << "Name: " << p->getName() << endl;
    cout << "Age: " << p->getage() << " | Gender: " << p->getgender() << endl;
    cout << "Email: " << p->getEmail() << " | Phone: " << p->getPhone() << endl;

    auto& ehr = rmc2().getPatientEHRData(patientId);
    cout << "\n--- EHR Entries (" << ehr.size() << ") ---" << endl;
    if (ehr.empty()) {
        cout << "No EHR entries recorded yet." << endl;
    } else {
        for (size_t i = 0; i < ehr.size(); i++) {
            cout << (i + 1) << ". " << ehr[i] << endl;
        }
    }
    cout << "============================================\n" << endl;
}

void DoctorMobile::addDataToEHR(int patientId, string data) {
    cout << "\n[RMC2] Adding data to Patient " << patientId << "'s EHR:" << endl;
        if (!rmc2().findPatient(patientId)) {
        cout << "Patient not found. No data added." << endl;
        return;
    }
    const string entry = "ADD by Dr. " + getName() + " (ID: " + to_string(getId()) + "): " + data;
        rmc2().addEHRData(patientId, entry);
    cout << "Saved: " << entry << endl;
}

void DoctorMobile::editPatientEHR(int patientId, string field, string newValue) {
    cout << "\n[RMC2] Updating Patient " << patientId << "'s EHR:" << endl;
        if (!rmc2().findPatient(patientId)) {
        cout << "Patient not found. No update applied." << endl;
        return;
    }
    const string entry = "UPDATE by Dr. " + getName() + " (ID: " + to_string(getId()) + ") | " + field + " = " + newValue;
        rmc2().addEHRData(patientId, entry);
    cout << "Saved: " << entry << endl;
}

void DoctorMobile::addPrescription(int patientId, string prescription) {
    cout << "\n[Patient Mobile] Adding prescription for Patient " << patientId << ":" << endl;
    cout << "Prescription: " << prescription << endl;
    cout << "Prescription added successfully!" << endl;
}

void DoctorMobile::addRecommendation(int patientId, string recommendation) {
    cout << "\n[Patient Mobile] Adding recommendation for Patient " << patientId << ":" << endl;
    cout << "Recommendation: " << recommendation << endl;
    cout << "Recommendation added successfully!" << endl;
}

string DoctorMobile::getUsername() const {
    return username;
}

vector<Appointment> DoctorMobile::getAppointments() const {
    return appointments;
}

int DoctorMobile::getNumberOfAppointments() const {
    return numberofAppointments;
}

void DoctorMobile::display() const {
    cout << "\n  +---------------------------- DOCTOR PORTAL ----------------------------+" << endl;
    cout << "  |                                                                        |" << endl;
    cout << "  |  [1]  View My Appointments                                            |" << endl;
    cout << "  |  [2]  Accept/Reject Appointment                                       |" << endl;
    cout << "  |  [3]  Patient Consultation History                                    |" << endl;
    cout << "  |  [4]  Search Patient Data                                             |" << endl;
    cout << "  |  [5]  Request Patient Data Access                                     |" << endl;
    cout << "  |  [6]  View Patient EHR                                                |" << endl;
    cout << "  |  [7]  Add Clinical Data to EHR                                        |" << endl;
    cout << "  |  [8]  Add Prescription                                                |" << endl;
    cout << "  |  [9]  Complete Appointment                                            |" << endl;
    cout << "  |  [10] Logout                                                          |" << endl;
    cout << "  |                                                                        |" << endl;
    cout << "  +------------------------------------------------------------------------+" << endl;
    cout << "\n  Select option: ";
}

void DoctorMobile::displayMenu() {
    display();
}

void DoctorMobile::addAppointment(const Appointment& appt) {
    appointments.push_back(appt);
    numberofAppointments = static_cast<int>(appointments.size());
}
