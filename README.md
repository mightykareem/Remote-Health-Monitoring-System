# RMC2 — Remote Health Monitoring System

RMC2 is a console-based healthcare platform for managing patients, doctors, appointments, IoT sensor snapshots, and EHR updates. It uses clean ASCII UI for Windows CMD compatibility and persists core data (patients, doctors, consultations) to files under `cloud_storage/`.

## Features
- Patient portal: signup, login, book appointments, view past data, statistics, prescriptions, EHR, and sync daily updates
- Doctor portal: login, manage appointments, consultation history, search data, request access, view/edit EHR, add prescriptions
- Admin portal: view lists, display sample sensor data, save snapshot exports, add new doctors
- File persistence: patients and doctors stored as CSV; consultation history saved per patient; snapshot exports
- ASCII-only UI: reliable output in Windows CMD

## Quick Start (Windows)
1. Build (VS Code task): `C/C++: g++.exe build project (App)`
2. Run: `Build and Run (App)` task or:

```powershell
cd "c:\Users\Muham\Documents\University\OOP PROJECT"
.\app.exe
```

## Data Persistence
- Patients: `cloud_storage/patients.csv` — `id,name,age,gender,email,phone,username,password`
- Doctors: `cloud_storage/doctors.csv` — `id,name,specialization,qualification,email,phone,years,username,password`
- Consultation history: `cloud_storage/consultations/patient_<ID>.txt`
- Export snapshots: timestamped TXT files under `cloud_storage/`

On startup, existing patients and doctors are loaded automatically. New signups/additions append records to the CSV files.

## Menus
- Patient portal:
  - View available doctors
  - Book new appointment
  - My appointments
  - View health data history
  - Health statistics
  - My prescriptions
  - My electronic health records
  - Sync daily health update
  - Logout
- Doctor and Admin portals have similarly structured menus.

## Output Screenshots

### Main Menu
![Main Menu](images/Main.png)

### Patient Portal
![Patient Portal](images/patientportal.png)

### Doctor Portal
![Doctor Portal](images/Doctorportal.png)

## Notes
- All UI uses ASCII characters for compatibility with Windows CMD.
- Seed doctors are added only if not already present from persisted data.
- Patients must sign up; doctor actions validate patient existence.
# Remote Health Monitoring System (RMC2)
## C++ OOP Final Project

### Project Overview
This is a comprehensive C++ Object-Oriented Programming project implementing a complete remote health monitoring system that allows patients with limited mobility to consult remotely with healthcare providers.

### Key Features Implemented

#### 1. IoT Sensors System
- **Multiple Sensor Types** (Inheritance & Polymorphism):
  - Pulse Sensor (measures heart rate)
  - BMI Sensor (calculates body mass index)
  - Blood Pressure Sensor (measures systolic/diastolic pressure)
  - Hand Tremor Sensor (detects Parkinson's disease symptoms)
  - Movement Sensor (detects falls and activity levels)
  
- **Real-time Data Generation**: Sensors automatically generate realistic health data
- **Data Aggregation**: IoTSensors class aggregates all sensor data

#### 2. Patient Mobile Application
- **Authentication System**: Secure login with username/password
- **Appointment Scheduling**: Browse doctors and schedule consultations
- **Health Data Management**:
  - View past sensor data
  - Analyze health statistics
  - Search specific data by type and date
  
- **Access Control**: 
  - Grant/revoke doctor access to specific data types
  - Respond to data access requests
  - Manage permissions granularly
  
- **Encryption**: 
  - Data encryption before transmission to RMC2
  - XOR cipher implementation for demonstration
  
- **EHR Viewing**: Access electronic health records (read-only for patients)

#### 3. Doctor/Health Provider Application
- **Doctor Authentication**: Specialized login for healthcare providers
- **Appointment Management**:
  - View scheduled appointments
  - Accept/reject appointment requests
  - Complete appointments and record notes
  - Attach consultation recordings
  
- **Patient Data Access**:
  - Search patient data by type and date range
  - Request additional data access from patients
  - View consultation history
  
- **EHR Management**:
  - View patient electronic health records
  - Add clinical data to patient records
  - Edit EHR with proper authorization
  
- **Clinical Functions**:
  - Add prescriptions
  - Add medical recommendations

#### 4. Remote Monitoring Control Center (RMC2)
- **Data Management**:
  - Store and retrieve patient data
  - Manage IoT sensor readings
  - Maintain appointment records
  
- **Access Control Enforcement**:
  - Verify doctor permissions before data access
  - Enforce patient-specified access restrictions
  - Support granular permission management
  
- **EHR Storage**:
  - Maintain patient electronic health records
  - Support binary file storage
  - Implement cloud storage simulation
  
- **System Administration**:
  - View all patients
  - View all doctors
  - Generate system reports

#### 5. Electronic Health Records (EHR)
- **Comprehensive Patient Information**:
  - Demographic data
  - Chronic conditions
  - Allergies
  - Current medications
  - Dietary restrictions
  
- **Consultation History**:
  - Date and doctor information
  - Symptoms, diagnosis, prescriptions
  - Doctor notes and recommendations
  
- **Multi-record Support**: Multiple consultation records per patient

#### 6. File Handling & Data Persistence
- **Binary File Storage**: Cloud storage simulation
- **Structured Data Management**: Separate files for patients, doctors, EHR
- **Data Serialization**: Objects saved/loaded from binary files

### Test Credentials

#### Patient Logins:
- patient1/pass1
- patient2/pass2
- ... up to patient10/pass10

#### Doctor Logins:
- doctor1/pass1
- doctor2/pass2
- ... up to doctor5/pass5

#### Sample Data:
- **10 Patients** with full demographic and medical information
- **5 Doctors** with different specializations:
  - Cardiologist
  - Neurologist
  - Dermatologist
  - Gynecologist
  - General Practitioner

### Design Patterns & OOP Concepts Implemented

1. **Inheritance**:
   - PatientMobile inherits from Patient
   - DoctorMobile inherits from Doctor
   - All sensor types inherit from Sensor base class

2. **Polymorphism**:
   - Virtual functions in Sensor base class
   - Override implementations in derived sensor classes
   - Runtime polymorphic behavior

3. **Composition**:
   - IoTSensors contains multiple Sensor objects
   - PatientEHR contains multiple EHRRecord objects
   - PatientMobile contains IoTSensors and Appointment objects

4. **Aggregation**:
   - RMC2 contains collections of Patient and Doctor objects
   - Access control relationships between doctors and patients

5. **Encapsulation**:
   - Private member variables
   - Public getter/setter methods
   - Data access control through methods

6. **Abstraction**:
   - Complex sensor operations abstracted through simple interfaces
   - Encryption/decryption hidden from user
   - File I/O abstracted

7. **Association**:
   - Doctor-Patient associations through appointments
   - Patient-Doctor permissions through access control

### File Structure

```
├── Patient.h / Patient.cpp
├── Doctor.h / Doctor.cpp
├── IoTSensors.h / IoTSensors.cpp (with Sensor base class)
├── PatientMobile.h / PatientMobile.cpp
├── DoctorMobile.h / DoctorMobile.cpp
├── RMC2.h / RMC2.cpp
├── EHR.h / EHR.cpp
├── Appointment.h / Appointment.cpp
├── globals.h / globals.cpp
└── driver.cpp (Main program with comprehensive menu system)
```

### How to Compile

```bash
g++ -std=c++17 -o project globals.cpp driver.cpp Patient.cpp Doctor.cpp IoTSensors.cpp PatientMobile.cpp DoctorMobile.cpp RMC2.cpp EHR.cpp Appointment.cpp
```

### How to Run

```bash
./project.exe
```

### Main Menu Options

1. **Patient Portal**
   - Login with patient credentials
   - Access all patient-specific features

2. **Doctor Portal**
   - Login with doctor credentials
   - Access all healthcare provider features

3. **System Administrator**
   - View all patients
   - View all doctors
   - View sample IoT sensor data
   - Save system data

4. **Exit**
   - Gracefully shutdown the system

### Key Data Flow

1. **IoT Sensors** → Generate health data
2. **Patient Mobile** → Encrypts data, manages appointments
3. **RMC2** → Stores data, enforces access control
4. **Doctor Mobile** → Queries data with permission checks
5. **EHR** → Maintains comprehensive medical records

### Security Features

- Username/password authentication
- Data encryption before transmission
- Access control enforcement
- Permission-based data access
- Doctor qualification verification (simulated)

### Advanced Features

- Real-time appointment scheduling
- Consultation recording simulation
- Health statistics calculation
- Multi-sensor data fusion
- Appointment timer and notes management
- Access request workflow
- Data search by date range and type
- Comprehensive audit trail (timestamps)

### Sample Output

The system provides:
- Formatted menus for user interaction
- Real-time health metrics display
- Appointment status tracking
- Doctor availability lists
- Patient data summaries
- System diagnostics

### Future Enhancement Possibilities

- Advanced encryption algorithms (RSA, AES)
- Database integration (SQL)
- Real-time communication (sockets)
- Mobile app development
- Multi-language support
- Advanced analytics and machine learning
- Blockchain for data integrity
- RESTful API implementation

---

**Project Status**: Complete and Fully Functional  
**Compilation**: Successful 
**Testing**: Comprehensive test scenarios included  
**Documentation**: Complete with inline comments
