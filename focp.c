#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LEN 100

typedef struct {
    char firstName[MAX_LEN];
    char lastName[MAX_LEN];
    int age;
    char specialty[MAX_LEN];
    char time[MAX_LEN];
    int doctorId;
    int YOE;
} Doctor;

Doctor newDoctor;

typedef struct {
    char firstName[MAX_LEN];
    char lastName[MAX_LEN];
    int age;
    char medicalIssue[MAX_LEN];
    char contactNumber[MAX_LEN];
    int patientId;
} Patient;

typedef struct{
    char fname[20];
    char lname[20];
}name;

typedef struct{
    int id;
    name patient;
    char doctorname[100];
    char date[10];
    char emergno[10];
    char time[20];
}schedule;


FILE *file;
FILE *file1;
FILE *sched;

void clearBuffer() {
    while (getchar() != '\n');  
}

void addPatient() {
    printf("Adding patient record...\n");
    Patient patient;
    
    printf("Enter first name: ");
    fgets(patient.firstName, MAX_LEN, stdin);
    patient.firstName[strcspn(patient.firstName, "\n")] = '\0';  

    printf("Enter last name: ");
    fgets(patient.lastName, MAX_LEN, stdin);
    patient.lastName[strcspn(patient.lastName, "\n")] = '\0';  

    printf("Enter age: ");
    scanf("%d", &patient.age);
    clearBuffer();

    printf("Enter medical issue: ");
    fgets(patient.medicalIssue, MAX_LEN, stdin);
    patient.medicalIssue[strcspn(patient.medicalIssue, "\n")] = '\0';  

    printf("Enter contact number: ");
    fgets(patient.contactNumber, MAX_LEN, stdin);
    patient.contactNumber[strcspn(patient.contactNumber, "\n")] = '\0';  

    printf("Enter patient ID: ");
    scanf("%d", &patient.patientId);
    clearBuffer();

    
    fseek(file, 0, SEEK_END);
    fprintf(file, "%d,%s,%s,%d,%s,%s\n", patient.patientId, patient.firstName, patient.lastName, 
            patient.age, patient.medicalIssue, patient.contactNumber);

    printf("Patient record added successfully.\n");
}

void deletePatient() {
    printf("Deleting patient record...\n");

    int id;
    printf("Enter patient ID to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (!tempFile) {
        printf("Error opening temp file!\n");
        return;
    }

    Patient patient;
    int found = 0;

    fseek(file, 0, SEEK_SET);
    while (fscanf(file, "%d,%99[^,],%99[^,],%d,%99[^,],%99[^\n]\n", 
                  &patient.patientId, patient.firstName, patient.lastName,
                  &patient.age, patient.medicalIssue, patient.contactNumber) == 6) {
        if (patient.patientId != id) {
            fprintf(tempFile, "%d,%s,%s,%d,%s,%s\n", patient.patientId, patient.firstName, 
                    patient.lastName, patient.age, patient.medicalIssue, patient.contactNumber);
        } else {
            found = 1; 
        }
    }

    fclose(file); // C
    fclose(tempFile);

    if (found) {
        remove("patients.txt");             
        rename("temp.txt", "patients.txt"); 
        printf("Patient record deleted successfully\n");
    }
}

void updatePatient() {
    printf("Updating patient record...\n");

    int id;
    printf("Enter patient ID to update: ");
    scanf("%d", &id);
    getchar(); // Clear leftover newline from the buffer after scanf

    FILE *tempFile = fopen("temp.txt", "w");
    if (!tempFile) {
        printf("Error opening temp file!\n");
        return;
    }

    Patient patient;
    int found = 0;

    fseek(file, 0, SEEK_SET); // Reset file pointer to the beginning
    while (fscanf(file, "%d,%99[^,],%99[^,],%d,%99[^,],%99[^\n]\n", 
                  &patient.patientId, patient.firstName, patient.lastName,
                  &patient.age, patient.medicalIssue, patient.contactNumber) == 6) {
        if (patient.patientId == id) {
            found = 1;
            // Update the patient details
            printf("Enter new first name: ");
            fgets(patient.firstName, MAX_LEN, stdin);
            patient.firstName[strcspn(patient.firstName, "\n")] = '\0'; // Remove trailing newline

            printf("Enter new last name: ");
            fgets(patient.lastName, MAX_LEN, stdin);
            patient.lastName[strcspn(patient.lastName, "\n")] = '\0'; // Remove trailing newline

            printf("Enter new age: ");
            scanf("%d", &patient.age);
            getchar(); // Clear buffer

            printf("Enter new medical issue: ");
            fgets(patient.medicalIssue, MAX_LEN, stdin);
            patient.medicalIssue[strcspn(patient.medicalIssue, "\n")] = '\0'; // Remove trailing newline

            printf("Enter new contact number: ");
            fgets(patient.contactNumber, MAX_LEN, stdin);
            patient.contactNumber[strcspn(patient.contactNumber, "\n")] = '\0'; // Remove trailing newline
        }
        // Write the updated or original record to the temp file
        fprintf(tempFile, "%d,%s,%s,%d,%s,%s\n", patient.patientId, patient.firstName, patient.lastName, 
                patient.age, patient.medicalIssue, patient.contactNumber);
    }

    fclose(file); // Close the original file before replacing
    fclose(tempFile);

    if (found) {
        remove("patients.txt");             // Remove the original file
        rename("temp.txt", "patients.txt"); // Rename the temp file to the original file
        file = fopen("patients.txt", "r+"); // Reopen the updated file
        printf("Patient record updated successfully.\n");
    } else {
        printf("Patient ID not found.\n");
        remove("temp.txt"); // Remove temp file if no match
    }
}


void displayPatients() {
    printf("Displaying all patient records...\n");
    Patient patient;
    fseek(file, 0, SEEK_SET);

    printf("\nPatient Records:\n");
    while (fscanf(file, "%d,%99[^,],%99[^,],%d,%99[^,],%99[^\n]\n", &patient.patientId, patient.firstName, patient.lastName,
                  &patient.age, patient.medicalIssue, patient.contactNumber) == 6) {
        printf("ID: %d, Name: %s %s, Age: %d, Medical Issue: %s, Contact: %s\n",
               patient.patientId, patient.firstName, patient.lastName, patient.age,
               patient.medicalIssue, patient.contactNumber);
    }
}


void viewPatient() {
    printf("Viewing specific patient record...\n");
    int id;
    printf("Enter patient ID to view: ");
    scanf("%d", &id);
    clearBuffer();

    Patient patient;
    int found = 0;

    fseek(file, 0, SEEK_SET);
    while (fscanf(file, "%d,%99[^,],%99[^,],%d,%99[^,],%99[^\n]\n", &patient.patientId, patient.firstName, patient.lastName,
                  &patient.age, patient.medicalIssue, patient.contactNumber) == 6) {
        if (patient.patientId == id) {
            printf("\nPatient Details:\n");
            printf("ID: %d\n", patient.patientId);
            printf("Name: %s %s\n", patient.firstName, patient.lastName);
            printf("Age: %d\n", patient.age);
            printf("Medical Issue: %s\n", patient.medicalIssue);
            printf("Contact: %s\n", patient.contactNumber);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Patient ID not found.\n");
    }
}


void Bookappointment() {
    sched = fopen("appointment.txt", "a+"); // Use "a+" to append or create file if not exists
    if (sched == NULL) {
        printf("Error: Could not open appointment file!\n");
        return;
    }

    printf("Booking appointment...\n");
    int i, n = 1;
    schedule appointment;

    FILE *ap = fopen("doctors.txt", "r");
    if (ap == NULL) {
        printf("Error: Could not open doctors file!\n");
        fclose(sched);
        return;
    }

    for (i = 1; i <= n; i++) {
        printf("\nEnter the ID of patient: ");
        scanf("%d", &appointment.id);
        printf("Enter the first name of patient: ");
        scanf("%s", appointment.patient.fname);
        printf("Enter the last name of patient: ");
        scanf("%s", appointment.patient.lname);

        printf("\n\tAVAILABLE DOCTORS AND THEIR DETAILS:\n");
        while (fgets(newDoctor.firstName, 100, ap) != NULL) {
            printf("%s", newDoctor.firstName);
        }
        rewind(ap); // Reset file pointer to read doctors again for next iteration

        printf("\nEnter the name of doctor for appointment: ");
        scanf(" %[^\n]%*c", appointment.doctorname);
        printf("Enter date (dd/mm/yy): ");
        scanf(" %[^\n]%*c", appointment.date);
        printf("Enter the emergency number (upto 10 digits): ");
        scanf(" %[^\n]%*c", appointment.emergno);

        // Write appointment to the file
        fseek(sched, 0, SEEK_END);
        fprintf(sched, "%d,%s,%s,%s,%s,%s\n", appointment.id, appointment.patient.fname, 
                appointment.patient.lname, appointment.doctorname, 
                appointment.date, appointment.emergno);

        printf("\nAppointment Booked Successfully!\n");
    }

    fclose(ap);
    fclose(sched);
}


void Deleteappointment() {
    printf("Deleting appointment...\n");
    int patid;
    printf("Enter patient's ID whose records need to be deleted: ");
    scanf("%d", &patid);

    FILE *temprory = fopen("temp.txt", "w+");
    if (!temprory) {
        printf("Error opening temp file!\n");
        return;
    }

    schedule pat;
    int flag = 0;

    fseek(sched, 0, SEEK_SET);
    while (fscanf(sched, "%d,%99[^,],%99[^,],%99[^,],%39[^,],%29[^\n]\n", 
                  &pat.id, pat.patient.fname, pat.patient.lname,
                  pat.doctorname, pat.date, pat.emergno) == 6) {
        if (pat.id != patid) {
            fprintf(temprory, "%d,%s,%s,%s,%s,%s\n", pat.id, pat.patient.fname, pat.patient.lname,
             pat.doctorname, pat.date, pat.emergno);
        } else {
            flag = 1;
        }
    }

    if (flag != 0) {
        printf("Patient record deleted.\n");
        fclose(sched);
        fclose(temprory);
        remove("appointment.txt");
        rename("temp.txt", "appointment.txt");
        sched = fopen("appointment.txt", "r+"); // Reopen the file
    } else {
        printf("Patient not found.\n");
        fclose(temprory);
        remove("temp.txt");
    }
}

void ShowAllAppointments() {
    printf("\n\t\t\t\t\t--- ALL APPOINTMENTS ---\n");

    FILE *ap = fopen("appointment.txt", "r");
    if (ap == NULL) {
        printf("\nError: Could not open appointment file!\n");
        return;
    }

    schedule pat; // Assuming 'schedule' structure is already defined
    int i = 0;

    printf("\n");
    for (i = 0; i < 89; i++)
    
    printf("-");

    printf("\n%-5s %-15s %-15s %-20s %-15s %-10s\n", 
           "ID", "First Name", "Last Name", "Doctor Name", "Date", "Emergency No.");

    for (i = 0; i < 89; i++) 
    
    printf("-");


    printf("\n");

    while (fscanf(ap, "%d,%19[^,],%19[^,],%99[^,],%9[^,],%9[^\n]\n",
                  &pat.id, pat.patient.fname, pat.patient.lname, 
                  pat.doctorname, pat.date, pat.emergno) == 6) {
        printf("%-5d %-15s %-15s %-20s %-15s %-10s\n",
               pat.id, pat.patient.fname, pat.patient.lname,
               pat.doctorname, pat.date, pat.emergno);
    }

    for (i = 0; i < 89; i++) 
    
    printf("-");

    printf("\n\t\t\t\t\t--- END OF APPOINTMENTS ---\n");

    fclose(ap);
}


void addDoctor() {
    printf("Adding doctor record...\n");
    Doctor doctor;
    
    printf("Enter first name: ");
    fgets(doctor.firstName, MAX_LEN, stdin);
    doctor.firstName[strcspn(doctor.firstName, "\n")] = '\0';  // Remove newline

    printf("Enter last name: ");
    fgets(doctor.lastName, MAX_LEN, stdin);
    doctor.lastName[strcspn(doctor.lastName, "\n")] = '\0';  // Remove newline

    printf("Enter age: ");
    scanf("%d", &doctor.age);

    printf("Enter years of experience : ");
    scanf("%d", &doctor.YOE);
    clearBuffer();

    printf("Enter specialty: ");
    fgets(doctor.specialty, MAX_LEN, stdin);
    doctor.specialty[strcspn(doctor.specialty, "\n")] = '\0';  

    printf("Enter available time: ");
    fgets(doctor.time, MAX_LEN, stdin);
    doctor.time[strcspn(doctor.time, "\n")] = '\0';  

    printf("Enter doctor ID: ");
    scanf("%d", &doctor.doctorId);
    clearBuffer();

    fseek(file1, 0, SEEK_END);
    fprintf(file1, "%d,%s,%s,%d,%d,%s,%s\n", doctor.doctorId, doctor.firstName, doctor.lastName, 
            doctor.age,doctor.YOE,doctor.specialty, doctor.time);

    printf("Doctor record added successfully.\n");
}


void deleteDoctor() {
    printf("Deleting doctor record...\n");
    int id;
    printf("Enter doctor ID to delete: ");
    scanf("%d", &id);
    clearBuffer();

    FILE *file1 = fopen("doctors.txt", "r+"); 
    if (!file1) {
        printf("Error opening file!\n");
        return;
    }

    FILE *tempFile = fopen("temp.txt", "w");
    if (!tempFile) {
        printf("Error opening temp file!\n");
        fclose(file1);
        return;
    }

    Doctor doctor;
    int found = 0;

    
    while (fscanf(file1, "%d,%99[^,],%99[^,],%d,%d,%99[^,],%99[^\n]\n", 
                  &doctor.doctorId, doctor.firstName, doctor.lastName,
                  &doctor.age, &doctor.YOE, doctor.specialty, doctor.time) == 7) {
        
        if (doctor.doctorId != id) {
            fprintf(tempFile, "%d,%s,%s,%d,%d,%s,%s\n", doctor.doctorId, doctor.firstName, doctor.lastName, 
                    doctor.age, doctor.YOE, doctor.specialty, doctor.time);
        } else {
            found = 1; 
        }
    }

    if (found) {
        printf("Doctor record deleted successfully.\n");
        fclose(file1);
        fclose(tempFile);

        remove("doctors.txt");
        rename("temp.txt", "doctors.txt");

        file = fopen("doctors.txt", "r+");
    } else {
        printf("Doctor ID not found.\n");
        fclose(file1);
        fclose(tempFile);
        remove("temp.txt");
    }
}

void updateDoctor() {
    printf("Updating doctor record...\n");
     int id;
    printf("Enter doctor ID to update: ");
    scanf("%d", &id);
    clearBuffer(); 

    FILE *file1 = fopen("doctors.txt", "r+");
    if (!file1) {
        printf("Error opening file!\n");
        return;
    }

    FILE *tempFile = fopen("temp.txt", "w+");
    if (!tempFile) {
        printf("Error opening temp file!\n");
        fclose(file); 
        return;
    }

    Doctor doctor;
    int found = 0;


    while (fscanf(file1, "%d,%99[^,],%99[^,],%d,%d,%99[^,],%99[^\n]\n", 
                  &doctor.doctorId, doctor.firstName, doctor.lastName,
                  &doctor.age, &doctor.YOE, doctor.specialty, doctor.time) == 7) {
        if (doctor.doctorId == id) {
            found = 1;
            printf("Enter new first name: ");
            fgets(doctor.firstName, MAX_LEN, stdin);
            doctor.firstName[strcspn(doctor.firstName, "\n")] = '\0';

            printf("Enter new last name: ");
            fgets(doctor.lastName, MAX_LEN, stdin);
            doctor.lastName[strcspn(doctor.lastName, "\n")] = '\0';

            printf("Enter new age: ");
            scanf("%d", &doctor.age);
            clearBuffer(); 

            printf("Enter new YOE: ");
            scanf("%d", &doctor.YOE);
            clearBuffer(); 

            printf("Enter new specialty: ");
            fgets(doctor.specialty, MAX_LEN, stdin);
            doctor.specialty[strcspn(doctor.specialty, "\n")] = '\0';

            printf("Enter new available time: ");
            fgets(doctor.time, MAX_LEN, stdin);
            doctor.time[strcspn(doctor.time, "\n")] = '\0';
        }
        fprintf(tempFile, "%d,%s,%s,%d,%d,%s,%s\n", doctor.doctorId, doctor.firstName, doctor.lastName, 
                doctor.age, doctor.YOE, doctor.specialty, doctor.time);
    }

    if (found) {
        printf("Doctor record updated successfully.\n");
        fclose(file1);
        fclose(tempFile);

        // Replace the original file with the updated temp file
        remove("doctors.txt");
        rename("temp.txt", "doctors.txt");

        // Reopen the file for further operations if needed
        file1 = fopen("doctors.txt", "r+");
    } else {
        printf("Doctor ID not found.\n");
        fclose(file1);
        fclose(tempFile);
        remove("temp.txt");
    }
}

void displayDoctors() {
    printf("Displaying all doctor records...\n");
    Doctor doctor;
    fseek(file1, 0, SEEK_SET);

    printf("\nDoctor Records:\n");
    while (fscanf(file1, "%d,%99[^,],%99[^,],%d,%d,%99[^,],%99[^\n]\n", &doctor.doctorId, doctor.firstName, doctor.lastName,
                  &doctor.age,&doctor.YOE,doctor.specialty, doctor.time) == 7) {
        printf("ID: %d, Name: %s %s, Age: %d, YOE: %d Specialty: %s, Available Time: %s\n",
               doctor.doctorId, doctor.firstName, doctor.lastName, doctor.age,doctor.YOE,
               doctor.specialty, doctor.time);
    }
}


void viewDoctor() {
    printf("Viewing specific doctor record...\n");
    int id;
    printf("Enter doctor ID to view: ");
    scanf("%d", &id);
    clearBuffer();

    Doctor doctor;
    int found = 0;

    fseek(file1, 0, SEEK_SET);
    while (fscanf(file1, "%d,%99[^,],%99[^,],%d,%d,%99[^,],%99[^\n]\n", &doctor.doctorId, doctor.firstName, doctor.lastName,
                  &doctor.age,&doctor.YOE,doctor.specialty, doctor.time) == 7) {
        if (doctor.doctorId == id) {
            printf("\nDoctor Details:\n");
            printf("ID: %d\n", doctor.doctorId);
            printf("Name: %s %s\n", doctor.firstName, doctor.lastName);
            printf("Age: %d\n", doctor.age);
            printf("YOE: %d\n", doctor.YOE);
            printf("Specialty: %s\n", doctor.specialty);
            printf("Avaialable Time: %s\n", doctor.time);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Doctor ID not found.\n");
    }
}


int main() {
    int choice;
    int i,a;

    // Open the necessary files for reading and writing
    file = fopen("patients.txt", "r+");
    if (file == NULL) {
        file = fopen("patients.txt", "w+");

    }

    sched = fopen("appointment.txt", "r+");
    if (sched == NULL) {
        sched = fopen("appointment.txt", "w+");
        if (sched == NULL) {
            printf("Could not open appointments file!\n");
            return 1;
        }
    }
    
    file1 = fopen("doctors.txt", "r+");
    if (file1 == NULL) {
        file1 = fopen("doctors.txt", "w+");
        if (file1 == NULL) {
            printf("Could not open doctors file!\n");
            return 1;
        }
    }

    do {
        // Main menu
        for(i=0;i<=108;i++)
        printf("*");
    
        printf("\n\t\t\t\t\tHealthcare Management System\n");

        for(i=0;i<=108;i++)
        printf("*");
        printf("\n");
    
        printf("1. Patient Management\n");
        for(i=0;i<=54;i++)
        printf("- ");

        printf("\n");
    
        printf("2. Appointment Management\n");
        for(i=0;i<=54;i++)
        printf("- ");

        printf("\n");
    
        printf("3. Doctor Management\n");
        for(i=0;i<=54;i++)
        printf("- ");

        printf("\n");
        printf("4. Exit\n");

        for(i=0;i<=108;i++)
        printf("*");


        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearBuffer();  // Clear input buffer

        switch (choice) {
            case 1:
                do {
                    // Patient menu
                    printf("\nPatient Management System\n");
                    printf("1. Add patient record\n");
                    printf("2. Delete patient record\n");
                    printf("3. Update patient record\n");
                    printf("4. Display all patient records\n");
                    printf("5. View a specific patient record\n");
                    printf("6. Return to main menu\n");
                    printf("Enter your choice: ");
                    scanf("%d", &choice);
                    clearBuffer();  // Clear input buffer

                    switch (choice) {
                        case 1:
                            addPatient();
                            break;
                        case 2:
                            deletePatient();
                            break;
                        case 3:
                            updatePatient();
                            break;
                        case 4:
                            displayPatients();
                            break;
                        case 5:
                            viewPatient();
                            break;
                        case 6:
                            printf("Returning to main menu...\n");
                            break;
                        default:
                            printf("Invalid input! Please try again.\n");
                    }
                } while (choice != 6);
                break;

            case 2:
                printf("PRESS\n1. FOR BOOKING APPOINTMENTS \n2. FOR DELETING APPOINTMENTS\n3. FOR SHOWING ALL APPOINTMENTS\n");
                printf("YOUR CHOICE : ");
                scanf("%d", &a);
                switch(a) {
                    case 1:
                        Bookappointment();
                        break;
                    case 2:
                        Deleteappointment();
                        break;
                    case 3:
                        ShowAllAppointments();
                        break;
                    default:
                        printf("INVALID CHOICE ------ \n");
                        break;
                }
                break;

            case 3:
                do {
                    // Doctor menu
                    printf("\nDoctor Management System\n");
                    printf("1. Add doctor record\n");
                    printf("2. Delete doctor record\n");
                    printf("3. Update doctor record\n");
                    printf("4. Display all doctor records\n");
                    printf("5. View a specific doctor record\n");
                    printf("6. Return to main menu\n");
                    printf("Enter your choice: ");
                    scanf("%d", &choice);
                    clearBuffer();  // Clear input buffer

                    switch (choice) {
                        case 1:
                            addDoctor();
                            break;
                        case 2:
                            deleteDoctor();
                            break;
                        case 3:
                            updateDoctor();
                            break;
                        case 4:
                            displayDoctors();
                            break;
                        case 5:
                            viewDoctor();
                            break;
                        case 6:
                            printf("Returning to main menu...\n");
                            break;
                        default:
                            printf("Invalid input! Please try again.\n");
                    }
                } while (choice != 6);
                break;

            case 4:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid input! Please try again.\n");
        }
    } while (choice != 4);

    // Close the files before exiting
    fclose(file);
    fclose(sched);

    return 0;
}
