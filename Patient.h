#ifndef PATIENT_H_
#define PATIENT_H_
#include <string>
#include <vector>

using namespace std;

class Patient {
protected:
    int id;
    string name;
    int age;
    char gender;
    string email;
    string phone;
    vector<string> medicalHistory;
    vector<string> allergies;
    vector<string> medications;

public:
    Patient();
    Patient(int i, string n, int a, char g);
    Patient(int i, string n, int a, char g, string e, string p);
    
    // Getters
    int getid() const;
    string getName() const;
    int getage() const;
    char getgender() const;
    string getEmail() const;
    string getPhone() const;
    
    // Setters
    void setName(string n);
    void setage(int a);
    void setEmail(string e);
    void setPhone(string p);
    
    // Medical information
    void addMedicalHistory(string history);
    void addAllergy(string allergy);
    void addMedication(string medication);
    
    vector<string> getMedicalHistory() const;
    vector<string> getAllergies() const;
    vector<string> getMedications() const;
    
    void display() const;
};

#endif

