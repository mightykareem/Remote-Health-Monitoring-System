#ifndef IOTSENORS_H_
#define IOTSENORS_H_
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>

using namespace std;

// Base sensor class
class Sensor {
protected:
    int reading;
    string sensorType;
    
public:
    Sensor();
    virtual ~Sensor() {}
    virtual void generateData() = 0;
    virtual void display() const = 0;
    int getReading() const;
    string getSensorType() const;
};

// Specific sensor types
class PulseSensor : public Sensor {
private:
    int pulse;
    
public:
    PulseSensor();
    void generateData() override;
    void display() const override;
    int getPulse() const;
};

class BMISensor : public Sensor {
private:
    float bmi;
    
public:
    BMISensor();
    void generateData() override;
    void display() const override;
    float getBMI() const;
};

class BloodPressureSensor : public Sensor {
private:
    int systolic;
    int diastolic;
    
public:
    BloodPressureSensor();
    void generateData() override;
    void display() const override;
    int getSystolic() const;
    int getDiastolic() const;
};

class HandTremorSensor : public Sensor {
private:
    bool tremorDetected;
    float tremorLevel;
    
public:
    HandTremorSensor();
    void generateData() override;
    void display() const override;
    bool getTremorDetected() const;
    float getTremorLevel() const;
};

class MovementSensor : public Sensor {
private:
    bool fallDetected;
    int activityLevel;
    
public:
    MovementSensor();
    void generateData() override;
    void display() const override;
    bool getFallDetected() const;
    int getActivityLevel() const;
};

// IoT Sensors aggregation class
class IoTSensors {
protected:
    PulseSensor pulseSensor;
    BMISensor bmiSensor;
    BloodPressureSensor bpSensor;
    HandTremorSensor tremorSensor;
    MovementSensor movementSensor;
    int patientId;
    time_t timestamp;
    
public:
    IoTSensors();
    IoTSensors(int patientId);
    
    void generateAllSensorData();
    void displayAllSensorData() const;
    
    // Getters
    int getPulse() const;
    float getBMI() const;
    int getSystolic() const;
    int getDiastolic() const;
    bool getHandTremor() const;
    bool getFallDetected() const;
    int getActivityLevel() const;
    int getPatientId() const;
    time_t getTimestamp() const;
};

#endif
