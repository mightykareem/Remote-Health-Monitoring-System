
#include "IoTSensors.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <sstream>

using namespace std;

// ========== Sensor Base Class ==========
Sensor::Sensor() : reading(0), sensorType("Generic") {
    srand(time(0) + rand());
}

int Sensor::getReading() const {
    return reading;
}

string Sensor::getSensorType() const {
    return sensorType;
}

// ========== PulseSensor ==========
PulseSensor::PulseSensor() : pulse(0) {
    sensorType = "Pulse Sensor";
    generateData();
}

void PulseSensor::generateData() {
    pulse = (rand() % 41) + 60; // Random pulse between 60-100 bpm
    reading = pulse;
}

void PulseSensor::display() const {
    cout << "Pulse: " << pulse << " bpm" << endl;
}

int PulseSensor::getPulse() const {
    return pulse;
}

// ========== BMISensor ==========
BMISensor::BMISensor() : bmi(0) {
    sensorType = "BMI Sensor";
    generateData();
}

void BMISensor::generateData() {
    bmi = (static_cast<float>(rand()) / RAND_MAX) * 11.5f + 18.5f; // BMI between 18.5-30
    reading = static_cast<int>(bmi);
}

void BMISensor::display() const {
    cout << "BMI: " << bmi << endl;
}

float BMISensor::getBMI() const {
    return bmi;
}

// ========== BloodPressureSensor ==========
BloodPressureSensor::BloodPressureSensor() : systolic(0), diastolic(0) {
    sensorType = "Blood Pressure Sensor";
    generateData();
}

void BloodPressureSensor::generateData() {
    systolic = (rand() % 30) + 90;  // Systolic between 90-120
    diastolic = (rand() % 20) + 60; // Diastolic between 60-80
}

void BloodPressureSensor::display() const {
    cout << "Blood Pressure: " << systolic << "/" << diastolic << " mmHg" << endl;
}

int BloodPressureSensor::getSystolic() const {
    return systolic;
}

int BloodPressureSensor::getDiastolic() const {
    return diastolic;
}

// ========== HandTremorSensor ==========
HandTremorSensor::HandTremorSensor() : tremorDetected(false), tremorLevel(0) {
    sensorType = "Hand Tremor Sensor";
    generateData();
}

void HandTremorSensor::generateData() {
    tremorLevel = (static_cast<float>(rand()) / RAND_MAX) * 100.0f;
    tremorDetected = (tremorLevel > 70); // Tremor detected if level > 70
}

void HandTremorSensor::display() const {
    cout << "Hand Tremor: " << (tremorDetected ? "DETECTED" : "Not detected") 
         << " (Level: " << tremorLevel << "%)" << endl;
}

bool HandTremorSensor::getTremorDetected() const {
    return tremorDetected;
}

float HandTremorSensor::getTremorLevel() const {
    return tremorLevel;
}

// ========== MovementSensor ==========
MovementSensor::MovementSensor() : fallDetected(false), activityLevel(0) {
    sensorType = "Movement Sensor";
    generateData();
}

void MovementSensor::generateData() {
    activityLevel = (rand() % 100);  // Activity level 0-100%
    fallDetected = (rand() % 100 < 5); // 5% chance of fall detection (normally low)
}

void MovementSensor::display() const {
    cout << "Movement: " << (fallDetected ? "FALL DETECTED!" : "Normal") 
         << " (Activity: " << activityLevel << "%)" << endl;
}

bool MovementSensor::getFallDetected() const {
    return fallDetected;
}

int MovementSensor::getActivityLevel() const {
    return activityLevel;
}

// ========== IoTSensors Aggregation Class ==========
IoTSensors::IoTSensors() : patientId(0), timestamp(time(0)) {
    generateAllSensorData();
}

IoTSensors::IoTSensors(int pId) : patientId(pId), timestamp(time(0)) {
    generateAllSensorData();
}

void IoTSensors::generateAllSensorData() {
    pulseSensor.generateData();
    bmiSensor.generateData();
    bpSensor.generateData();
    tremorSensor.generateData();
    movementSensor.generateData();
}

void IoTSensors::displayAllSensorData() const {
    cout << "\n========== IoT SENSOR DATA ==========" << endl;
    cout << "Patient ID: " << patientId << endl;
    cout << "Timestamp: " << ctime(&timestamp);
    cout << "-----------------------------------" << endl;
    pulseSensor.display();
    bmiSensor.display();
    bpSensor.display();
    tremorSensor.display();
    movementSensor.display();
    cout << "====================================\n" << endl;
}

int IoTSensors::getPulse() const {
    return pulseSensor.getPulse();
}

float IoTSensors::getBMI() const {
    return bmiSensor.getBMI();
}

int IoTSensors::getSystolic() const {
    return bpSensor.getSystolic();
}

int IoTSensors::getDiastolic() const {
    return bpSensor.getDiastolic();
}

bool IoTSensors::getHandTremor() const {
    return tremorSensor.getTremorDetected();
}

bool IoTSensors::getFallDetected() const {
    return movementSensor.getFallDetected();
}

int IoTSensors::getActivityLevel() const {
    return movementSensor.getActivityLevel();
}

int IoTSensors::getPatientId() const {
    return patientId;
}

time_t IoTSensors::getTimestamp() const {
    return timestamp;
}
