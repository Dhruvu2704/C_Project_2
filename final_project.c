#include <stdio.h>
#include <stdlib.h> 
#include <string.h> 
#include<time.h>

struct Doctor {
    int doctor_id;
    char name[100];
    char specialization[100];
    char contact[15];
};

struct patient {
    int patient_id;
    char name[100];
    int age;
    char gender[10];
    char contact[15];
    char admission_date[12];
    int assigned_doctor_id; 
    char is_discharged[20];      
    float bill_amount;
};

struct Appointment {
    int appointmentID;
    int patientID;
    int doctorID;
    char appointment_date[20];   
    char medicalNotes[500];     
};

void main_menu();
void add_doctors();
void edit_doctors();
void search_doctors();
void doctors_menu();
void display_all_doctors();
void cancel_appointment();
void view_appointment();
void book_appointment();
int is_doctor_available(int doctorID, const char *date);
void addPatients();
void edit_patients();
void search_patients();
void patients_menu();
void display_all_patients();
void appointments_menu();
void display_appointments();

#define DOCTORS_FILE "doctors.dat"
#define PATIENTS_FILE "patients.dat"
#define APPOINTMENTS_FILE "appointments.dat"
#define LOG_FILE "hospital_log.txt"

int main()
{
    char ch[10];
    printf("Enter the password: ");
    scanf("%10s",&ch);  

    if(strcmp(ch, "admin@123") == 0)  
        main_menu();
    else
        printf("Incorrect password\n");

    return 0;
}

void write_log(const char *message)
{
    FILE *logFile = fopen(LOG_FILE, "a"); 
    if (logFile == NULL)
    {
        printf("Error opening log file!\n");
        return;
    }
    time_t now;
    time(&now);
    struct tm *local = localtime(&now);

    fprintf(logFile, "[%02d-%02d-%04d %02d:%02d:%02d] %s\n",
            local->tm_mday, local->tm_mon + 1, local->tm_year + 1900,
            local->tm_hour, local->tm_min, local->tm_sec,
            message);

    fclose(logFile);
}

void main_menu()
{
    int choice;

    while (1)
    {
        printf("\n============================================\n");
        printf("          HOSPITAL MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("  1. Doctors Menu\n");
        printf("  2. Patients Menu\n");
        printf("  3. Appointments Menu\n");
        printf("  4. Exit Program\n");
        printf("============================================\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch (choice)
        {
            case 1:
                printf("\nRedirecting to Doctors Menu...\n");
                doctors_menu();
                break;

            case 2:
                printf("\nRedirecting to Patients Menu...\n");
                patients_menu();
                break;

            case 3:
                printf("\nRedirecting to Appointments Menu...\n");
                appointments_menu();
                break;

            case 4:
                printf("\nThank you for using the system!\n");
                printf("Exiting program...\n");
                return;   

            default:
                printf("\nInvalid choice! Please enter a number between 1–4.\n");
                break;
        }
    }
}


void doctors_menu()
{
    int choice;

    while (1)
    {
        printf("\n=====================================\n");
        printf("           DOCTORS MENU\n");
        printf("=====================================\n");
        printf("1. Add Doctor\n");
        printf("2. Edit Doctor\n");
        printf("3. Search Doctor\n");
        printf("4. Display All Doctors\n");
        printf("5. Exit to Main Menu\n");
        printf("=====================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  

        switch (choice)
        {
            case 1:
                add_doctors();
                break;

            case 2:
                edit_doctors();
                break;

            case 3:
                search_doctors();
                break;

            case 4:
                display_all_doctors();
                break;

            case 5:
                printf("Returning to Main Menu...\n");
                return; 

            default:
                printf("Invalid choice! Please enter a number between 1–5.\n");
        }
    }
}

void add_doctors()
{
    struct Doctor d;
	char choice='y';
    FILE *fp;
    fp=fopen(DOCTORS_FILE,"ab");
	if(fp==NULL)
    {
        printf("Couldn't load the file\n");
        return;
    }
    else
    {
        while(1)
        {
            char n;

            printf("\n-------------------------------------\n");
            printf("           ADD NEW DOCTOR\n");
            printf("-------------------------------------\n");

            printf("Doctor Id: ");
            scanf("%d",&d.doctor_id);
            getchar();
            printf("Name: ");
            fgets(d.name,100,stdin);
            printf("Specialization: ");
            fgets(d.specialization,100,stdin);
            printf("Contact Number: ");
            scanf("%s",d.contact);
            getchar();
            fwrite(&d,sizeof(struct Doctor),1,fp);
            char log_msg[200];
            sprintf(log_msg, "Added Doctor (ID: %d, Name: %s)", d.doctor_id, d.name);
            write_log(log_msg);
                 
            printf("Do you want to enter more details?\n");
            printf("(Y/N)");
            scanf(" %c",&n); 
            if(n!='Y' && n!='y') 
            { 
                printf("Added the details successfully!\n");
                break;
            }
        }

    }
    fclose(fp);
    
}
void edit_doctors()
{
    struct Doctor temp1;
    char ext_choice='y';
    int di,found=0,choice;
    FILE *fp;
    fp=fopen(DOCTORS_FILE,"rb+");
    if(fp==NULL)
    {
        printf("Unable to open file");
    }
    else
    {
        while(ext_choice=='y' || ext_choice=='Y')
        {
            printf("Enter the doctor id to edit the details:");
            scanf("%d",&di);
            getchar();
            fseek(fp,0,SEEK_SET);
            while((fread(&temp1,sizeof(struct Doctor),1,fp)==1))
            {
                
                if(di==temp1.doctor_id)
                {
                    found=1;
                    char internal_choice='y';
                    while((internal_choice=='y' || internal_choice=='Y'))
                    {
                        printf("Choose the detail you want to update:\n");
                        printf("1.Doctor ID\n2.Name\n3.Specialization\n4.Contact\n");
                        printf("Enter your choice:");
                        scanf("%d",&choice);
                        getchar();
                        switch (choice)
                        {
                        case 1:
                            printf("Enter new Doctor ID: ");
                            scanf("%d", &temp1.doctor_id);
                            getchar();
                            break;

                        case 2:
                            printf("Enter new Doctor Name: ");
                            fgets(temp1.name, 100, stdin);
                            break;

                        case 3:
                            printf("Enter new Specialization: ");
                            fgets(temp1.specialization, 100, stdin);
                            break;

                        case 4:
                            printf("Enter new Contact Number: ");
                            scanf("%s",temp1.contact);
                            getchar();
                            break;

                        default:
                            printf("Invalid choice!\n");
                        }
                        printf("Do you want to update another field? (Y/N): ");
                        scanf(" %c",&internal_choice);
                        getchar();
                    }                        
                    fseek(fp,-sizeof(struct Doctor),SEEK_CUR);
                    fwrite(&temp1,sizeof(struct Doctor),1,fp);
                    char log_msg[200];
                    snprintf(log_msg, sizeof(log_msg),
                            "Edited Doctor (ID: %d)", temp1.doctor_id);
                    write_log(log_msg);
                    break;
                } 
            }    
            printf("Do you want to edit another doctor? (Y/N): ");
            scanf(" %c",&ext_choice);
        }
        if(!found)
        {
            printf("\nNo Doctor Found with ID %d\n", di);
        }     
    }
    fclose(fp);
    printf("Updates were successful!\n");  
}

void search_doctors()
{
    struct Doctor temp2;
    int choice;
    int di,found=0;
    FILE *fp;
    fp=fopen(DOCTORS_FILE,"rb");
    if(fp==NULL)
    {
        printf("Unable to open file");
    }
    else
    {
        printf("1.Doctor ID\n2.Doctor's Name\n3.Doctor's Contact\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        getchar();
        if(choice==1)
        {   int doctor_Ids;
            printf("Enter doctor I'D : ");
            scanf("%d",&doctor_Ids);
            while(fread(&temp2,sizeof(struct Doctor),1,fp)==1)                       //reads the structure data from new.dat
            {
                if(doctor_Ids==temp2.doctor_id)
                {
                    printf("\n-------------------------------------\n");
                    printf("           DOCTOR DETAILS             \n");
                    printf("-------------------------------------\n");
                    printf("Doctor ID          : %d\n", temp2.doctor_id);
                    printf("Doctor Name        : %s", temp2.name);
                    printf("Specialization     : %s", temp2.specialization);
                    printf("Contact Number     : %s\n", temp2.contact);
                    printf("-------------------------------------\n");
                }
            }
        }
        
        else if(choice==2)
        {
            char doctors_name[30];
            printf("Enter doctor's name : ");
            fgets(doctors_name,30,stdin);
            
            while(fread(&temp2,sizeof(struct Doctor),1,fp)==1)
            {
                if(strcmp(doctors_name, temp2.name) == 0)
                {
                    printf("\n-------------------------------------\n");
                    printf("           DOCTOR DETAILS             \n");
                    printf("-------------------------------------\n");
                    printf("Doctor ID          : %d\n", temp2.doctor_id);
                    printf("Doctor Name        : %s", temp2.name);
                    printf("Specialization     : %s", temp2.specialization);
                    printf("Contact Number     : %s\n", temp2.contact);
                    printf("-------------------------------------\n");
                }
            }
          
        }
        else if(choice==3)
        {
            char doctors_contact[15];
            printf("Enter doctor's contact : ");
            scanf("%s",doctors_contact);
            getchar();
            
            while(fread(&temp2,sizeof(struct Doctor),1,fp)==1)
            {
                if(strcmp(doctors_contact, temp2.contact) == 0)
                {
                    printf("\n-------------------------------------\n");
                    printf("           DOCTOR DETAILS             \n");
                    printf("-------------------------------------\n");
                    printf("Doctor ID          : %d\n", temp2.doctor_id);
                    printf("Doctor Name        : %s", temp2.name);
                    printf("Specialization     : %s", temp2.specialization);
                    printf("Contact Number     : %s\n", temp2.contact);
                    printf("-------------------------------------\n");

                }
            }
        }
        else 
        {
            printf("Invalid choice given.");
        }
    }
}

void display_all_doctors()
{
    FILE *fp = fopen(DOCTORS_FILE, "rb");
    if (fp == NULL)
    {
        printf("Error opening doctor file.\n");
        return;
    }

    struct Doctor temp;

    printf("\n=========== ALL DOCTORS ===========\n");

    while (fread(&temp, sizeof(struct Doctor), 1, fp) == 1)
    {
        printf("\nDoctor ID          : %d\n", temp.doctor_id);
        printf("Doctor Name        : %s", temp.name);
        printf("Specialization     : %s", temp.specialization);
        printf("Contact Number     : %s\n", temp.contact);
        printf("-------------------------------------\n");
    }

    fclose(fp);
}

void patients_menu()
{
    int choice;

    while (1)
    {
        printf("\n=====================================\n");
        printf("           PATIENTS MENU\n");
        printf("=====================================\n");
        printf("1. Add Patient\n");
        printf("2. Edit Patient\n");
        printf("3. Search Patient\n");
        printf("4. Display All Patients\n");
        printf("5. Exit to Main Menu\n");
        printf("=====================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                addPatients();
                break;

            case 2:
                edit_patients();
                break;

            case 3:
                search_patients();
                break;

            case 4:
                display_all_patients();
                break;

            case 5:
                printf("Returning to Main Menu...\n");
                return;

            default:
                printf("Invalid choice! Please enter a number between 1–5.\n");
        }
    }
}

void addPatients()
{
    struct patient p;
    char choice='y';
    int i=0;
    FILE *fp;
    fp=fopen(PATIENTS_FILE,"ab");
    if(fp==NULL)
    {
        printf("Couldn't load the patient's file.");
        return ;
    }
    else
    {
        while (choice=='y' || choice=='Y')
        {
            char n;
            printf("Input the given details of the patients :\n");
            printf("Patient I'D :");
            scanf("%d",&p.patient_id);
            getchar();

            printf("Patient name : ");
            fgets(p.name,50,stdin);

            printf("Patient's age : ");
            scanf("%d",&p.age);
            getchar();

            printf("Gender : ");
            fgets(p.gender,15,stdin);

            printf("contact : ");
            fgets(p.contact,15,stdin);

            printf("Enter admission date : ");
            fgets(p.admission_date,12,stdin);

            printf("assigned doctor I'D : ");
            scanf("%d",&p.assigned_doctor_id);

            printf("is Patient discharged? ");
            getchar();
            fgets(p.is_discharged,12,stdin);

            printf("Total bill amount : ");
            scanf("%f",&p.bill_amount);

            fwrite(&p,sizeof(struct patient),1,fp);                 // writes the structure into new.dat(sample file)
            char log_msg[250];
            snprintf(log_msg, sizeof(log_msg),
                    "Added Patient (ID: %d, Name: %s)", p.patient_id, p.name);
            write_log(log_msg);

            printf("Do you want to enter more details?\n");
            printf("(Y/N)");
            scanf(" %c",&n); 
            if(n=='Y' || n=='y') 
            { 
                choice='Y';
            } 
            else 
            { 
                printf("Added the details successfully!\n");
                break;
            }
        }
    }
    fclose(fp);
}

void edit_patients()
{
    struct patient temp1;
    char ext_choice='y';
    int di,i=1,found=0,choice;
    FILE *fp;
    fp=fopen(PATIENTS_FILE,"rb+");
    if(fp==NULL)
    {
        printf("Unable to open file");
    }
    else
    {
        while(ext_choice=='y' || ext_choice=='Y')
        {
            printf("Enter the patient id to edit the details:");
            scanf("%d",&di);
            fseek(fp,0,SEEK_SET);
            while((fread(&temp1,sizeof(struct patient),1,fp)==1))
            {
                char internal_choice='y';
                if(di==temp1.patient_id)
                {
                    found=1;
                    while((internal_choice=='y' || internal_choice=='Y'))
                    {
                        
                        printf("Choose the detail you want to update:\n");
                        printf("1.Patient ID\n2.Patient Name\n3.Patient Age\n4.Patient Gender\n5.Contact\n6.Admission Date\n7.Assigned Doctor Id\n8.Discharge Status\n9.Bill Amount\n");
                        printf("Enter your choice:");
                        scanf("%d",&choice);
                        switch (choice)
                        {
                            case 1:
                                printf("Enter new Patient ID: ");
                                scanf("%d", &temp1.patient_id);
                                getchar();
                                break;

                            case 2:
                                printf("Enter new Patient Name: ");
                                getchar();
                                fgets(temp1.name, 100, stdin);
                                break;

                            case 3:
                                printf("Enter new age: ");
                                scanf("%d", &temp1.age);
                                getchar();
                                break;

                            case 4:
                                printf("Enter updated gender: ");
                                getchar();
                                fgets(temp1.gender, 15, stdin);
                                break;

                            case 5:
                                printf("Enter new contact number: ");
                                getchar();
                                fgets(temp1.contact, 15, stdin);
                                break;

                            case 6:
                                printf("Enter admission date: ");
                                getchar();
                                fgets(temp1.admission_date, 12, stdin);
                                break;

                            case 7:
                                printf("Enter assigned Doctor's ID: ");
                                scanf("%d", &temp1.assigned_doctor_id);
                                getchar();
                                break;

                            case 8:
                                printf("Enter Discharge Status: ");
                                getchar();
                                fgets(temp1.is_discharged, 12, stdin);
                                break;

                            case 9:
                                printf("Enter new bill amount: ");
                                scanf("%f", &temp1.bill_amount);
                                getchar();
                                break;

                            default:
                                printf("Invalid choice!\n");
                                break;
                        }

                        printf("Do you want to update any more details of this patient?\n(Y/N):\n");
                        scanf(" %c",&internal_choice);
                        getchar();
                    }                        
                    fseek(fp,-sizeof(struct patient),SEEK_CUR);
                    fwrite(&temp1,sizeof(struct patient),1,fp);
                    char log_msg[250];
                    snprintf(log_msg, sizeof(log_msg),
                    "Edited Patient (ID: %d)", temp1.patient_id);
                    write_log(log_msg);

                    fflush(fp);

                    break;
                }
            }       
            printf("Do you want to edit another patient? (Y/N): ");
            scanf(" %c",&ext_choice);
            getchar();
        }
        if(!found)
        {
            printf("\nNo Patient Found with ID %d\n", di);
        } 
    }
}


void search_patients()
{
    struct patient temp2;
    int choice;
    int di,found=0;
    FILE *fp;
    fp=fopen(PATIENTS_FILE,"rb");
    if(fp==NULL)
    {
        printf("Unable to open file");
    }
    else
    {
        printf("1.Patient ID\n2.Patient Name\n3.Patient's Contact Number\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        getchar();
        if(choice==1)
        {   int patient_Id;
            printf("Enter Patient's I'D :");
            scanf("%d",&patient_Id);
            while(fread(&temp2,sizeof(struct patient),1,fp)==1)                       //reads the structure data from new.dat
            {
                if(patient_Id==temp2.patient_id)
                {
                    printf("\n-------------------------------------\n");
                    printf("           PATIENT DETAILS           \n");
                    printf("-------------------------------------\n");
                    printf("Patient ID           : %d\n", temp2.patient_id);
                    printf("Name                 : %s", temp2.name);
                    printf("Age                  : %d\n", temp2.age);
                    printf("Gender               : %s", temp2.gender);
                    printf("Contact              : %s", temp2.contact);
                    printf("Admission Date       : %s", temp2.admission_date);
                    printf("Assigned Doctor ID   : %d\n", temp2.assigned_doctor_id);
                    printf("Discharge Status     : %s", temp2.is_discharged);
                    printf("Total Bill           : %.2f\n", temp2.bill_amount);
                    printf("-------------------------------------\n");
                }
            }
            char log_msg[200];
            snprintf(log_msg, sizeof(log_msg),
            "Searched Patient (ID: %d)", temp2.patient_id);
            write_log(log_msg);
        }      
        else if(choice==2)
        {
            char patient_name[30];
            printf("Enter Patient's name : ");
            fgets(patient_name,30,stdin);
            while(fread(&temp2,sizeof(struct patient),1,fp)==1)
            {
                if(strcmp(patient_name, temp2.name) == 0)
                {
                    printf("\n-------------------------------------\n");
                    printf("           PATIENT DETAILS           \n");
                    printf("-------------------------------------\n");
                    printf("Patient ID           : %d\n", temp2.patient_id);
                    printf("Name                 : %s", temp2.name);
                    printf("Age                  : %d\n", temp2.age);
                    printf("Gender               : %s", temp2.gender);
                    printf("Contact              : %s", temp2.contact);
                    printf("Admission Date       : %s", temp2.admission_date);
                    printf("Assigned Doctor ID   : %d\n", temp2.assigned_doctor_id);
                    printf("Discharge Status     : %s", temp2.is_discharged);
                    printf("Total Bill           : %.2f\n", temp2.bill_amount);
                    printf("-------------------------------------\n");
                }
            }
            char log_msg[200];
            snprintf(log_msg, sizeof(log_msg),
            "Searched Patient (ID: %d)", temp2.patient_id);
            write_log(log_msg);
        }
        else if(choice==3)
        {
            char patient_contact[15];
            printf("Enter Patient's contact : ");
            fgets(patient_contact,15,stdin);
            
            while(fread(&temp2,sizeof(struct patient),1,fp)==1)
            {
                if(strcmp(patient_contact, temp2.contact) == 0)
                {
                    printf("\n-------------------------------------\n");
                    printf("           PATIENT DETAILS           \n");
                    printf("-------------------------------------\n");
                    printf("Patient ID           : %d\n", temp2.patient_id);
                    printf("Name                 : %s", temp2.name);
                    printf("Age                  : %d\n", temp2.age);
                    printf("Gender               : %s", temp2.gender);
                    printf("Contact              : %s", temp2.contact);
                    printf("Admission Date       : %s", temp2.admission_date);
                    printf("Assigned Doctor ID   : %d\n", temp2.assigned_doctor_id);
                    printf("Discharge Status     : %s", temp2.is_discharged);
                    printf("Total Bill           : %.2f\n", temp2.bill_amount);
                    printf("-------------------------------------\n");
                }
            }
            char log_msg[200];
            snprintf(log_msg, sizeof(log_msg),
            "Searched Patient (ID: %d)", temp2.patient_id);
            write_log(log_msg);
        }
        else 
        {
            printf("Invalid choice given.");
        }
    }
}

void display_all_patients()
{
    FILE *fp = fopen(PATIENTS_FILE, "rb");
    if (fp == NULL)
    {
        printf("Error opening patients file.\n");
        return;
    }

    struct patient temp;

    printf("\n=========== ALL PATIENTS ===========\n");

    while (fread(&temp, sizeof(struct patient), 1, fp) == 1)
    {
        printf("\n-------------------------------------\n");
        printf("           PATIENT DETAILS\n");
        printf("-------------------------------------\n");
        printf("Patient ID          : %d\n", temp.patient_id);
        printf("Name                : %s", temp.name);
        printf("Age                 : %d\n", temp.age);
        printf("Gender              : %s", temp.gender);
        printf("Contact             : %s", temp.contact);
        printf("Admission Date      : %s", temp.admission_date);
        printf("Assigned Doctor ID  : %d\n", temp.assigned_doctor_id);
        printf("Discharge Status    : %s", temp.is_discharged);
        printf("Bill Amount         : %.2f\n", temp.bill_amount);
        printf("-------------------------------------\n");
    }
    write_log("Displayed all patients list");
    fclose(fp);
}


void appointments_menu() {
    int choice;
    char again;

    printf("\n--- Appointments Menu ---\n");
    printf("1. Book Appointment\n");
    printf("2. View Appointment\n");
    printf("4. Display Appointments\n");
    printf("3. Cancel Appointment\n");
    printf("5. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: book_appointment(); break;
        case 2: view_appointment(); break;
        case 3: cancel_appointment(); break;
        case 4: display_appointments(); break;
        case 5: printf("Exiting Appointments Module...\n"); return;
        default: printf("Invalid choice!\n"); break;
    }
    appointments_menu(); 
}

int is_doctor_available(int doctorID, const char *date) {
    struct Appointment appt;
    FILE *file = NULL; 

    file = fopen(APPOINTMENTS_FILE, "rb");

    if (file == NULL) {
        return 1;
    }

    while (fread(&appt, sizeof(struct Appointment), 1, file)) {
        if (appt.doctorID == doctorID && strcmp(appt.appointment_date, date) == 0) {
            fclose(file); 
            return 0;
        }
    }

    fclose(file);
    return 1;
}

void book_appointment(){
    struct Appointment appt;
    FILE *file;

    printf("Appointment ID: ");
    scanf("%d",&appt.appointmentID);

    printf("PatientID: ");
    scanf("%d",&appt.patientID);

    printf("Doctor ID: ");
    scanf("%d",&appt.doctorID);

    printf("Appointment Date(DD-MM-YYYY): ");
    scanf("%s",&appt.appointment_date);

    printf("Medical Notes: ");
    getchar();
    fgets(appt.medicalNotes,sizeof(appt.medicalNotes),stdin);

    if (!is_doctor_available(appt.doctorID, appt.appointment_date)) {
        printf("\nDoctor %d is already booked on %s.\n", appt.doctorID, appt.appointment_date);
        char log_msg[200];
        snprintf(log_msg, sizeof(log_msg),
                "Failed Booking: Doctor %d unavailable on %s",
                appt.doctorID, appt.appointment_date);
        write_log(log_msg);

        return;
    }
    else{
        file=fopen(APPOINTMENTS_FILE,"ab");
        if(file==NULL){
            printf("\nError in opening the file.");
            return;
        }
        fwrite(&appt,sizeof(struct Appointment),1,file);
        char log_msg[300];
        snprintf(log_msg, sizeof(log_msg),
                "Booked Appointment (ID: %d, PatientID: %d, DoctorID: %d, Date: %s)",
                appt.appointmentID, appt.patientID, appt.doctorID,
                appt.appointment_date);
        write_log(log_msg);

        fclose(file);
        printf("\nAppointment Booked Successfully.");
    }
    char choice;
    printf("\nDo you want to book another appointment? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        book_appointment(); 
    }
}

void view_appointment() {
    int id;
    struct Appointment appt;
    FILE *file;
    int found = 0;

    printf("Enter Appointment ID to search: ");
    scanf("%d", &id);

    file = fopen(APPOINTMENTS_FILE, "rb");
    if (file == NULL) {
        printf("No appointments found (file missing).\n");
        char log_msg[200];
        snprintf(log_msg, sizeof(log_msg),
                "Failed View: Appointment ID %d not found", id);
        write_log(log_msg);
        return;
    }

    while (fread(&appt, sizeof(struct Appointment), 1, file)) {
        if (appt.appointmentID == id) {
            printf("\n--- Appointment Found ---\n");
            printf("Appointment ID: %d\n", appt.appointmentID);
            printf("Patient ID    : %d\n", appt.patientID);
            printf("Doctor ID     : %d\n", appt.doctorID);
            printf("Date          : %s\n", appt.appointment_date);
            printf("Notes         : %s\n", appt.medicalNotes);
            printf("-----------------------------\n");
            found = 1;
            char log_msg[200];
            snprintf(log_msg, sizeof(log_msg),
                    "Viewed Appointment (ID: %d)", appt.appointmentID);
            write_log(log_msg);
            break; 
        }
    }

    fclose(file);

    if (!found) {
        printf("Appointment with ID %d not found.\n", id);
    }
    char choice;
    printf("\nDo you want to view another appointment? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        view_appointment(); 
    }
}

void cancel_appointment() {
    int target_id;
    struct Appointment current_record;
    FILE *original_file = NULL;
    FILE *temp_file = NULL;
    int record_found = 0;

    printf("Enter Appointment ID to cancel: ");
    if (scanf("%d", &target_id) != 1) {
        fprintf(stderr, "Error: Invalid input for Appointment ID.\n");
        while (getchar() != '\n');
        return;
    }

    original_file = fopen(APPOINTMENTS_FILE, "rb");
    temp_file = fopen("temp.dat", "wb");

    if (original_file == NULL) {
        printf("Error: Appointments file not found or could not be opened for reading.\n");
        if (temp_file != NULL) fclose(temp_file);
        return;
    }

    if (temp_file == NULL) {
        printf("Error: Could not create temporary file for cancellation process.\n");
        fclose(original_file);
        return;
    }

    while (fread(&current_record, sizeof(struct Appointment), 1, original_file)) {
        if (current_record.appointmentID == target_id) {
            record_found = 1;
        } else {
            if (fwrite(&current_record, sizeof(struct Appointment), 1, temp_file) != 1) {
                fprintf(stderr, "Error: Failed to write record to temporary file.\n");
                break;
            }
        }
    }

    fclose(original_file);
    fclose(temp_file);

    if (record_found) {
        if (remove(APPOINTMENTS_FILE) != 0) {
            fprintf(stderr, "Fatal Error: Could not delete the original file.\n");
            return;
        }

        if (rename("temp.dat", APPOINTMENTS_FILE) != 0) {
            fprintf(stderr, "Fatal Error: Could not rename temporary file.\n");
            return;
        }

        printf("Appointment with ID %d cancelled successfully!\n", target_id);
        char log_msg[200];
        snprintf(log_msg, sizeof(log_msg),
                "Cancelled Appointment (ID: %d)", target_id);
        write_log(log_msg);
    } else {
        remove("temp.dat");
        printf("Appointment ID %d not found!\n", target_id);
        char log_msg[200];
        snprintf(log_msg, sizeof(log_msg),
                "Failed Cancel: Appointment ID %d not found", target_id);
        write_log(log_msg);
    }
    char choice;
    printf("\nDo you want to cancel another appointment? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        cancel_appointment(); 
    }
}

void display_appointments() {
    struct Appointment appt;
    FILE *file = fopen(APPOINTMENTS_FILE, "rb");

    if (file == NULL) {
        printf("No appointments found.\n");
        return;
    }

    printf("\n--- Appointment List ---\n");
    while (fread(&appt, sizeof(struct Appointment), 1, file)) {
        printf("ID: %d | Patient: %d | Doctor: %d | Date: %s\nNotes: %s\n\n",
               appt.appointmentID, appt.patientID, appt.doctorID,
               appt.appointment_date, appt.medicalNotes);
    }
    write_log("Displayed all appointments list");
    fclose(file);
}