# Patient Discharge Summary Generator

**Project ID:** P306\
**Domain:** Hospital Management\
**Language:** C++17\
**Application Type:** Console-based application

## 1. Project Overview

The Patient Discharge Summary Generator is a C++ console application for
creating and displaying discharge summaries for three patient
categories:

-   **Medical patients:** prescribed medicines and follow-up
    instructions.
-   **Surgical patients:** procedure, surgeon and post-operative advice.
-   **Maternity patients:** delivery type, newborn details and mother's
    discharge advice.

The application demonstrates Object-Oriented Programming (OOP) concepts
and can save generated summaries to `summaries.txt`.

> **Academic demonstration only:** Use fictional patient information.
> This project is not a production hospital information system and must
> not be used to store real patient medical records.

## 2. Project Objectives

-   Create a common base class for shared patient information.
-   Use inheritance for different discharge-summary categories.
-   Override a virtual function to print category-specific summaries.
-   Demonstrate runtime polymorphism using an array of base-class
    pointers.
-   Accept patient details through a menu-driven console interface.
-   Display all summaries and list discharges for a date entered by the
    operator.
-   Save summaries using C++ file handling.

## 3. OOP and C++ Concepts Used

  -----------------------------------------------------------------------
  Concept                             Implementation
  ----------------------------------- -----------------------------------
  Class and object                    `Summary`, derived classes and
                                      `DischargeDesk`

  Inheritance                         Three patient-summary classes
                                      publicly inherit `Summary`

  Encapsulation                       Category-specific fields are
                                      private; common fields are
                                      protected

  Constructor                         Initializes common and
                                      category-specific patient details

  Function overriding                 Each derived class overrides
                                      `print()`

  Virtual function                    `Summary::print()` enables runtime
                                      polymorphism

  Base-class pointer array            `Summary* patients[100]` stores
                                      different derived objects

  File handling                       `ofstream` writes summaries to
                                      `summaries.txt`

  Destructor                          `DischargeDesk` deletes dynamically
                                      allocated patient objects
  -----------------------------------------------------------------------

## 4. Project Structure

``` text
Patient_Discharge_Summary/
├── main.cpp
├── summaries.txt       # Created when summaries are saved
└── README.md
```

## 5. Features

1.  Add a medical patient discharge summary.
2.  Add a surgical patient discharge summary.
3.  Add a maternity patient discharge summary.
4.  Display all patient discharge summaries.
5.  Show patients discharged on a date entered by the operator.
6.  Save all current summaries to `summaries.txt`.
7.  Exit the application.

## 6. Requirements

-   A C++ compiler supporting C++17, such as MinGW-w64 GCC.
-   Visual Studio Code or another C++ editor.
-   A terminal to compile and run the program.

## 7. How to Compile and Run

Open the project folder in VS Code and save the source code as
`main.cpp`.

### Windows (MinGW g++)

Compile:

``` bash
g++ -std=c++17 -Wall -Wextra main.cpp -o hospital.exe
```

Run in PowerShell:

``` powershell
.\hospital.exe
```

If `g++` is not recognized, install a C++ compiler and configure its
`bin` directory in the system `PATH`. Open a new terminal after updating
`PATH`.

## 8. Application Menu

``` text
============================================
       HOSPITAL DISCHARGE DESK
============================================
1. Add Medical Patient
2. Add Surgical Patient
3. Add Maternity Patient
4. Display All Summaries
5. Show Today's Discharges
6. Save Summaries to File
7. Exit
Enter your choice:
```

For option 5, enter the date in `DD-MM-YYYY` format, matching the format
used when the patient was added.

## 9. Output and File Handling

When the operator selects **Save Summaries to File**, the application
writes the current in-memory patient summaries to `summaries.txt` in the
program's working directory.

The file is overwritten each time the save option is selected. The
current program does not load previously saved records when it starts,
so save the summaries before exiting. Patient records are held in memory
while the application is running.

## 10. Suggested Testing

Use fictional/demo details and test the following:

-   Add one medical patient.
-   Add one surgical patient.
-   Add one maternity patient.
-   Display all summaries and confirm each category prints its own
    fields.
-   Search for a date that matches a patient and a date that matches no
    patient.
-   Save the summaries and open `summaries.txt` to verify the output.
-   Try an invalid menu choice and non-numeric menu input.

## 11. Limitations

-   Console-based interface; no graphical user interface.
-   No database integration.
-   No login, role-based access control or audit trail.
-   Records are not automatically reloaded from the text file.
-   No validation of medical diagnoses, prescriptions or clinical
    instructions.
-   Not designed for real patient data or clinical use.

## 12. Future Enhancements

-   Add a database to store and retrieve patient records.
-   Add search by patient ID or patient name.
-   Add update and delete options.
-   Add login and role-based access for authorized staff.
-   Generate printable PDF discharge summaries.
-   Add stronger input validation and secure handling of sensitive
    information.

## 13. Conclusion

The Patient Discharge Summary Generator demonstrates how C++ OOP
concepts can be applied to a simple hospital-management workflow. It
uses inheritance, function overriding, virtual functions, constructors,
polymorphism and file handling to generate and save different types of
patient discharge summaries.
