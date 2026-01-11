#include "Doctor.h"
#include <iostream>

using namespace std;

Doctor::Doctor() : id(0), name(""), specialization(""), qualification(""), email(""), phone(""), yearsOfExperience(0) {}

Doctor::Doctor(string n, string s) 
    : id(0), name(n), specialization(s), qualification(""), email(""), phone(""), yearsOfExperience(0) {}

Doctor::Doctor(int id, string n, string s, string qual, string e, string p, int years)
    : id(id), name(n), specialization(s), qualification(qual), email(e), phone(p), yearsOfExperience(years) {}

int Doctor::getId() const {
    return id;
}

string Doctor::getName() const {
    return name;
}

string Doctor::getSpecialization() const {
    return specialization;
}

string Doctor::getQualification() const {
    return qualification;
}

string Doctor::getEmail() const {
    return email;
}

string Doctor::getPhone() const {
    return phone;
}

int Doctor::getYearsOfExperience() const {
    return yearsOfExperience;
}

void Doctor::setName(string n) {
    name = n;
}

void Doctor::setSpecialization(string s) {
    specialization = s;
}

void Doctor::setQualification(string q) {
    qualification = q;
}

void Doctor::setEmail(string e) {
    email = e;
}

void Doctor::setPhone(string p) {
    phone = p;
}

void Doctor::setYearsOfExperience(int years) {
    yearsOfExperience = years;
}

void Doctor::display() const {
    cout << "\n========== DOCTOR INFORMATION ==========" << endl;
    cout << "ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Specialization: " << specialization << endl;
    cout << "Qualification: " << qualification << endl;
    cout << "Email: " << email << endl;
    cout << "Phone: " << phone << endl;
    cout << "Years of Experience: " << yearsOfExperience << endl;
    cout << "========================================\n" << endl;
}
		
		
		
