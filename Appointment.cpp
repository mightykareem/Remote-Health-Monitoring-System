#include "Appointment.h"
#include <iostream>
#include <iomanip>

using namespace std;

Appointment::Appointment() : appointmentId(0), patientId(0), doctorId(0), 
                             doctorName(""), appointmentDate(""), appointmentTime(""),
                             status("Pending"), consultationType("Audio"), 
                             recordingAvailable(false), recordingPath(""),
                             patientNotes(""), doctorNotes("") {}

Appointment::Appointment(int apptId, int pId, int dId, string dName,
                        string date, string time, string type)
    : appointmentId(apptId), patientId(pId), doctorId(dId), doctorName(dName),
      appointmentDate(date), appointmentTime(time), status("Pending"),
      consultationType(type), recordingAvailable(false), recordingPath(""),
      patientNotes(""), doctorNotes("") {}

int Appointment::getAppointmentId() const { return appointmentId; }
int Appointment::getPatientId() const { return patientId; }
int Appointment::getDoctorId() const { return doctorId; }
string Appointment::getDoctorName() const { return doctorName; }
string Appointment::getAppointmentDate() const { return appointmentDate; }
string Appointment::getAppointmentTime() const { return appointmentTime; }
string Appointment::getStatus() const { return status; }
string Appointment::getConsultationType() const { return consultationType; }
bool Appointment::hasRecording() const { return recordingAvailable; }
string Appointment::getRecordingPath() const { return recordingPath; }
string Appointment::getPatientNotes() const { return patientNotes; }
string Appointment::getDoctorNotes() const { return doctorNotes; }

void Appointment::setStatus(string s) {
    status = s;
}

void Appointment::setRecording(string path) {
    recordingAvailable = true;
    recordingPath = path;
}

void Appointment::setPatientNotes(string notes) {
    patientNotes = notes;
}

void Appointment::setDoctorNotes(string notes) {
    doctorNotes = notes;
}

void Appointment::display() const {
    cout << "\n========== APPOINTMENT DETAILS ==========" << endl;
    cout << "Appointment ID: " << appointmentId << endl;
    cout << "Patient ID: " << patientId << endl;
    cout << "Doctor: " << doctorName << " (ID: " << doctorId << ")" << endl;
    cout << "Date: " << appointmentDate << endl;
    cout << "Time: " << appointmentTime << endl;
    cout << "Type: " << consultationType << endl;
    cout << "Status: " << status << endl;
    if (recordingAvailable) {
        cout << "Recording: " << recordingPath << endl;
    }
    cout << "Patient Notes: " << patientNotes << endl;
    cout << "Doctor Notes: " << doctorNotes << endl;
    cout << "========================================\n" << endl;
}
