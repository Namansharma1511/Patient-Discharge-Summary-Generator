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
// =====================================
// DERIVED CLASS: MATERNITY SUMMARY
// =====================================

class MaternitySummary : public Summary {
private:
    string deliveryType;
    string babyDetails;
    string motherCondition;

public:
    MaternitySummary(int id, string name, int age,
                     string diag, string delivery,
                     string baby, string condition)
        : Summary(id, name, age, diag) {

        deliveryType = delivery;
        babyDetails = baby;
        motherCondition = condition;
    }

    void print(ostream &out) const override {
        out << "\n========== MATERNITY SUMMARY ==========\n";

        Summary::print(out);

        out << "Delivery Type: " << deliveryType << endl;
        out << "Baby Details: " << babyDetails << endl;
        out << "Mother's Condition: " << motherCondition << endl;
    }

    string getType() const override {
        return "Maternity";
    }
};
// =====================================
// DISCHARGE DESK CLASS
// =====================================

class DischargeDesk {
public:

    void process(Summary *patients[], int size) {

        // Open file in append mode
        ofstream file("summaries.txt", ios::app);

        if (!file) {
            cout << "Error opening summaries.txt!\n";
            return;
        }

        cout << "\n========== DISCHARGE SUMMARIES ==========\n";

        for (int i = 0; i < size; i++) {

            // Runtime polymorphism
            patients[i]->print(cout);

            // Save summary in file
            patients[i]->print(file);

            file << "\n-----------------------------------\n";
        }

        file.close();

        // Display today's discharge list
        cout << "\n========== TODAY'S DISCHARGES ==========\n";

        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". "
                 << patients[i]->getName()
                 << " | ID: " << patients[i]->getId()
                 << " | Type: " << patients[i]->getType()
                 << " | Date: " << patients[i]->getDate()
                 << endl;
        }

        cout << "\nSummaries saved in summaries.txt\n";
    }
};
// =====================================
// MAIN FUNCTION
// =====================================

int main() {

    const int MAX = 100;

    // Array of base class pointers
    Summary *patients[MAX];

    int count = 0;
    int choice;

    cout << "====================================\n";
    cout << "  PATIENT DISCHARGE SUMMARY SYSTEM\n";
    cout << "====================================\n";

    while (count < MAX) {

        cout << "\n1. Medical Discharge";
        cout << "\n2. Surgical Discharge";
        cout << "\n3. Maternity Discharge";
        cout << "\n4. Finish and Generate Reports";

        choice = readNumber("\nEnter your choice: ");

        if (choice == 4) {
            break;
        }

        if (choice < 1 || choice > 4) {
            cout << "Invalid choice! Try again.\n";
            continue;
        }

        cout << "\n----- ENTER PATIENT DETAILS -----\n";

        int id = readNumber("Enter Patient ID: ");

        string name = readText("Enter Patient Name: ");

        int age = readNumber("Enter Age: ");

        string diagnosis = readText("Enter Diagnosis: ");

        // Create the appropriate derived object

        if (choice == 1) {

            string medication = readText("Enter Medication: ");
            string advice = readText("Enter Medical Advice: ");

            patients[count] = new MedicalSummary(
                id, name, age, diagnosis,
                medication, advice
            );
        }

        else if (choice == 2) {

            string procedure = readText("Enter Procedure: ");
            string surgeon = readText("Enter Surgeon Name: ");
            string advice = readText("Enter Post-operative Advice: ");

            patients[count] = new SurgicalSummary(
                id, name, age, diagnosis,
                procedure, surgeon, advice
            );
        }

        else if (choice == 3) {

            string delivery = readText("Enter Delivery Type: ");
            string baby = readText("Enter Baby Details: ");
            string condition = readText("Enter Mother's Condition: ");

            patients[count] = new MaternitySummary(
                id, name, age, diagnosis,
                delivery, baby, condition
            );
        }

        count++;

        cout << "\nPatient record added successfully!\n";
    }

    if (count > 0) {

        DischargeDesk desk;

        desk.process(patients, count);
    }
    else {
        cout << "\nNo patient records entered.\n";
    }

    // Free dynamically allocated memory
    for (int i = 0; i < count; i++) {
        delete patients[i];
    }

    cout << "\nThank you for using the system!\n";

    return 0;
}

