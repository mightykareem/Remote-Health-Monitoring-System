#include "Patient.h"
#include <iostream>

using namespace std;

Patient::Patient() : id(0), name(""), age(0), gender('M'), email(""), phone("") {}

Patient::Patient(int i, string n, int a, char g) 
    : id(i), name(n), age(a), gender(g), email(""), phone("") {}

Patient::Patient(int i, string n, int a, char g, string e, string p)
    : id(i), name(n), age(a), gender(g), email(e), phone(p) {}

int Patient::getid() const {
    return id;
}

string Patient::getName() const {
    return name;
}

int Patient::getage() const {
    return age;
}

char Patient::getgender() const {
    return gender;
}

string Patient::getEmail() const {
    return email;
}

string Patient::getPhone() const {
    return phone;
}

void Patient::setName(string n) {
    name = n;
}

void Patient::setage(int a) {
    age = a;
}

void Patient::setEmail(string e) {
    email = e;
}

void Patient::setPhone(string p) {
    phone = p;
}

void Patient::addMedicalHistory(string history) {
    medicalHistory.push_back(history);
}

void Patient::addAllergy(string allergy) {
    allergies.push_back(allergy);
}

void Patient::addMedication(string medication) {
    medications.push_back(medication);
}

vector<string> Patient::getMedicalHistory() const {
    return medicalHistory;
}

vector<string> Patient::getAllergies() const {
    return allergies;
}

vector<string> Patient::getMedications() const {
    return medications;
}

void Patient::display() const {
    cout << "\n========== PATIENT INFORMATION ==========" << endl;
    cout << "ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Gender: " << gender << endl;
    cout << "Email: " << email << endl;
    cout << "Phone: " << phone << endl;
    cout << "========================================\n" << endl;
}

