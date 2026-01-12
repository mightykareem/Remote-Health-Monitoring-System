#ifndef EHR_H_
#define EHR_H_
#include <string>
#include <vector>
#include <ctime>

using namespace std;

class EHRRecord {
private:
    int patientId;
    string consultationDate;
    string doctorName;
    string doctorSpecialization;
    string symptoms;
    string diagnosis;
    string prescription;
    string notes;
    string recommendations;
    
public:
    EHRRecord();
    EHRRecord(int pId, string date, string docName, string docSpec,
              string sym, string diag, string pres, string note, string rec);
    
    // Getters
    int getPatientId() const;
    string getConsultationDate() const;
    string getDoctorName() const;
    string getDoctorSpecialization() const;
    string getSymptoms() const;
    string getDiagnosis() const;
    string getPrescription() const;
    string getNotes() const;
    string getRecommendations() const;
    
    // Setters
    void setSymptoms(string sym);
    void setDiagnosis(string diag);
    void setPrescription(string pres);
    void setNotes(string note);
    void setRecommendations(string rec);
    
    void display() const;
};

// Patient EHR (composite of multiple records + patient info)
class PatientEHR {
private:
    int patientId;
    string patientName;
    int patientAge;
    char patientGender;
    vector<string> chronicConditions;
    vector<string> allergies;
    vector<string> currentMedications;
    vector<string> dietaryRestrictions;
    vector<EHRRecord> consultationHistory;
    
public:
    PatientEHR();
    PatientEHR(int pId, string pName, int pAge, char pGender);
    
    // Getters
    int getPatientId() const;
    string getPatientName() const;
    int getPatientAge() const;
    char getPatientGender() const;
    vector<string> getChronicConditions() const;
    vector<string> getAllergies() const;
    vector<string> getCurrentMedications() const;
    vector<string> getDietaryRestrictions() const;
    vector<EHRRecord> getConsultationHistory() const;
    
    // Setters
    void addChronicCondition(string condition);
    void addAllergy(string allergy);
    void addCurrentMedication(string medication);
    void addDietaryRestriction(string restriction);
    void addConsultationRecord(EHRRecord record);
    
    void display() const;
    void displayConsultationHistory() const;
};

#endif
