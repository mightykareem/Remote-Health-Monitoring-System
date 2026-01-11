#ifndef DOCTOR_H_
#define DOCTOR_H_
#include <string>

using namespace std;

class Doctor {
protected:
    int id;
    string name;
    string specialization;
    string qualification;
    string email;
    string phone;
    int yearsOfExperience;
    
public:
    Doctor();
    Doctor(string n, string s);
    Doctor(int id, string n, string s, string qual, string e, string p, int years);
    
    // Getters
    int getId() const;
    string getName() const;
    string getSpecialization() const;
    string getQualification() const;
    string getEmail() const;
    string getPhone() const;
    int getYearsOfExperience() const;
    
    // Setters
    void setName(string n);
    void setSpecialization(string s);
    void setQualification(string q);
    void setEmail(string e);
    void setPhone(string p);
    void setYearsOfExperience(int years);
    
    void display() const;
};

#endif

