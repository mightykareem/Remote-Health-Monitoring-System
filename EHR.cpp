#include "EHR.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ========== EHRRecord ==========
EHRRecord::EHRRecord() : patientId(0), consultationDate(""), doctorName(""), 
                         doctorSpecialization(""), symptoms(""), diagnosis(""), 
                         prescription(""), notes(""), recommendations("") {}

EHRRecord::EHRRecord(int pId, string date, string docName, string docSpec,
                     string sym, string diag, string pres, string note, string rec)
    : patientId(pId), consultationDate(date), doctorName(docName), 
      doctorSpecialization(docSpec), symptoms(sym), diagnosis(diag), 
      prescription(pres), notes(note), recommendations(rec) {}

int EHRRecord::getPatientId() const { return patientId; }
string EHRRecord::getConsultationDate() const { return consultationDate; }
string EHRRecord::getDoctorName() const { return doctorName; }
string EHRRecord::getDoctorSpecialization() const { return doctorSpecialization; }
string EHRRecord::getSymptoms() const { return symptoms; }
string EHRRecord::getDiagnosis() const { return diagnosis; }
string EHRRecord::getPrescription() const { return prescription; }
string EHRRecord::getNotes() const { return notes; }
string EHRRecord::getRecommendations() const { return recommendations; }

void EHRRecord::setSymptoms(string sym) { symptoms = sym; }
void EHRRecord::setDiagnosis(string diag) { diagnosis = diag; }
void EHRRecord::setPrescription(string pres) { prescription = pres; }
void EHRRecord::setNotes(string note) { notes = note; }
void EHRRecord::setRecommendations(string rec) { recommendations = rec; }

void EHRRecord::display() const {
    cout << "\n========== CONSULTATION RECORD ==========" << endl;
    cout << "Patient ID: " << patientId << endl;
    cout << "Date: " << consultationDate << endl;
    cout << "Doctor: " << doctorName << " (" << doctorSpecialization << ")" << endl;
    cout << "Symptoms: " << symptoms << endl;
    cout << "Diagnosis: " << diagnosis << endl;
    cout << "Prescription: " << prescription << endl;
    cout << "Notes: " << notes << endl;
    cout << "Recommendations: " << recommendations << endl;
    cout << "========================================\n" << endl;
}

// ========== PatientEHR ==========
PatientEHR::PatientEHR() : patientId(0), patientName(""), patientAge(0), patientGender('M') {}

PatientEHR::PatientEHR(int pId, string pName, int pAge, char pGender)
    : patientId(pId), patientName(pName), patientAge(pAge), patientGender(pGender) {}

int PatientEHR::getPatientId() const { return patientId; }
string PatientEHR::getPatientName() const { return patientName; }
int PatientEHR::getPatientAge() const { return patientAge; }
char PatientEHR::getPatientGender() const { return patientGender; }
vector<string> PatientEHR::getChronicConditions() const { return chronicConditions; }
vector<string> PatientEHR::getAllergies() const { return allergies; }
vector<string> PatientEHR::getCurrentMedications() const { return currentMedications; }
vector<string> PatientEHR::getDietaryRestrictions() const { return dietaryRestrictions; }
vector<EHRRecord> PatientEHR::getConsultationHistory() const { return consultationHistory; }

void PatientEHR::addChronicCondition(string condition) {
    chronicConditions.push_back(condition);
}

void PatientEHR::addAllergy(string allergy) {
    allergies.push_back(allergy);
}

void PatientEHR::addCurrentMedication(string medication) {
    currentMedications.push_back(medication);
}

void PatientEHR::addDietaryRestriction(string restriction) {
    dietaryRestrictions.push_back(restriction);
}

void PatientEHR::addConsultationRecord(EHRRecord record) {
    consultationHistory.push_back(record);
}

void PatientEHR::display() const {
    cout << "\n========== PATIENT EHR ==========" << endl;
    cout << "Patient ID: " << patientId << endl;
    cout << "Name: " << patientName << endl;
    cout << "Age: " << patientAge << " | Gender: " << patientGender << endl;
    
    cout << "\nChronic Conditions: ";
    for (const auto& cond : chronicConditions) {
        cout << cond << ", ";
    }
    cout << endl;
    
    cout << "Allergies: ";
    for (const auto& allergy : allergies) {
        cout << allergy << ", ";
    }
    cout << endl;
    
    cout << "Current Medications: ";
    for (const auto& med : currentMedications) {
        cout << med << ", ";
    }
    cout << endl;
    
    cout << "Dietary Restrictions: ";
    for (const auto& diet : dietaryRestrictions) {
        cout << diet << ", ";
    }
    cout << endl;
    
    cout << "================================\n" << endl;
}

void PatientEHR::displayConsultationHistory() const {
    cout << "\n========== CONSULTATION HISTORY ==========" << endl;
    for (const auto& record : consultationHistory) {
        record.display();
    }
    cout << "==========================================\n" << endl;
}
