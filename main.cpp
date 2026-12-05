#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <limits>
using namespace std;

// Get today's date automatically
string getTodayDate() {
    time_t now = time(0);
    tm *date = localtime(&now);

    return to_string(date->tm_mday) + "/" +
           to_string(date->tm_mon + 1) + "/" +
           to_string(date->tm_year + 1900);
}

// Input helper functions
int readNumber(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}


// =====================================
// BASE CLASS: SUMMARY
// =====================================

class Summary {
protected:
    int patientId;
    string patientName;
    int age;
    string diagnosis;
    string dischargeDate;

public:
    Summary(int id, string name, int a, string diag) {
        patientId = id;
        patientName = name;
        age = a;
        diagnosis = diag;
        dischargeDate = getTodayDate();
    }

    // Virtual function
    virtual void print(ostream &out) const {
        out << "\nPatient ID: " << patientId;
        out << "\nPatient Name: " << patientName;
        out << "\nAge: " << age;
        out << "\nDiagnosis: " << diagnosis;
        out << "\nDischarge Date: " << dischargeDate << endl;
    }

    virtual string getType() const {
        return "General";
    }

    // Getter functions
    int getId() const {
        return patientId;
    }

    string getName() const {
        return patientName;
    }

    string getDate() const {
        return dischargeDate;
    }

    virtual ~Summary() {}
};


// =====================================
// DERIVED CLASS: MEDICAL SUMMARY
// =====================================

class MedicalSummary : public Summary {
private:
    string medication;
    string advice;

public:
    MedicalSummary(int id, string name, int age,
                   string diag, string med, string adv)
        : Summary(id, name, age, diag) {

        medication = med;
        advice = adv;
    }

    void print(ostream &out) const override {
        out << "\n========== MEDICAL SUMMARY ==========\n";

        Summary::print(out);

        out << "Medication: " << medication << endl;
        out << "Medical Advice: " << advice << endl;
    }

    string getType() const override {
        return "Medical";
    }
};


// =====================================
// DERIVED CLASS: SURGICAL SUMMARY
// =====================================

class SurgicalSummary : public Summary {
private:
    string procedure;
    string surgeon;
    string advice;

public:
    SurgicalSummary(int id, string name, int age,
                    string diag, string proc,
                    string doc, string adv)
        : Summary(id, name, age, diag) {

        procedure = proc;
        surgeon = doc;
        advice = adv;
    }

    void print(ostream &out) const override {
        out << "\n========== SURGICAL SUMMARY ==========\n";

        Summary::print(out);

        out << "Procedure: " << procedure << endl;
        out << "Surgeon: " << surgeon << endl;
        out << "Post-operative Advice: " << advice << endl;
    }

    string getType() const override {
        return "Surgical";
    }
};
