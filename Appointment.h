#ifndef APPOINTMENT_H_
#define APPOINTMENT_H_
#include <string>
#include <ctime>

using namespace std;

class Appointment {
private:
    int appointmentId;
    int patientId;
    int doctorId;
    string doctorName;
    string appointmentDate;
    string appointmentTime;
    string status; // "Pending", "Confirmed", "Completed", "Cancelled"
    string consultationType; // "Audio", "Video"
    bool recordingAvailable;
    string recordingPath;
    string patientNotes;
    string doctorNotes;
    
public:
    Appointment();
    Appointment(int apptId, int pId, int dId, string dName, 
                string date, string time, string type);
    
    // Getters
    int getAppointmentId() const;
    int getPatientId() const;
    int getDoctorId() const;
    string getDoctorName() const;
    string getAppointmentDate() const;
    string getAppointmentTime() const;
    string getStatus() const;
    string getConsultationType() const;
    bool hasRecording() const;
    string getRecordingPath() const;
    string getPatientNotes() const;
    string getDoctorNotes() const;
    
    // Setters
    void setStatus(string s);
    void setRecording(string path);
    void setPatientNotes(string notes);
    void setDoctorNotes(string notes);
    
    void display() const;
};

#endif
