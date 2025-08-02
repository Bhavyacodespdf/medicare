#include <gtk/gtk.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define MAX_LEN 100
#define DOCTOR_FILE "doctors.txt"
#define APPOINTMENT_FILE "appointments.txt"
#define PATIENT_FILE"patients.txt"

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

// Define a structure to hold the GTK entry widgets
typedef struct {
    GtkWidget *firstNameEntry;
    GtkWidget *lastNameEntry;
    GtkWidget *ageEntry;
    GtkWidget *medicalIssueEntry;
    GtkWidget *contactEntry;
    GtkWidget *patientIdEntry;
} PatientEntryWidgets;

typedef struct {
    GtkWidget *entry_patient_id;
    GtkWidget *entry_first_name;
    GtkWidget *entry_last_name;
    GtkWidget *entry_age;
    GtkWidget *entry_medical_issue;
    GtkWidget *entry_contact;
} PatientUpdateData;



FILE *file;
FILE *file1;
FILE *sched;


// Declare necessary files for managing records
GtkWidget *main_window;
GtkWidget *loading_window,*login_window;
GtkWidget *progress_bar;
GtkWidget *welcome_label;
GtkWidget *system_label;


void clearBuffer() {
    while (getchar() != '\n');  
}
void create_main_window();
void create_login_window();
void on_login_button_clicked(GtkWidget *widget, gpointer data);
void apply_css(GtkWidget *widget);
void on_window_destroy(GtkWidget *widget, gpointer data);
void on_patient_manage_clicked(GtkWidget *widget, gpointer data);
void on_appointment_manage_clicked(GtkWidget *widget, gpointer data);
void on_doctor_manage_clicked(GtkWidget *widget, gpointer data);
void on_exit_clicked(GtkWidget *widget, gpointer data);
void create_patient_window();
void create_appointment_window();
void create_doctor_window();
void add_patient(GtkWidget *widget, gpointer data);
void delete_patient(GtkWidget *widget, gpointer data);
void update_patient(GtkWidget *widget, gpointer data);
void display_patients(GtkWidget *widget, gpointer data);
void view_specific_patient(GtkWidget *widget, gpointer data);
void on_patient_id_button_clicked(GtkWidget *button, gpointer user_data);
void create_appointment(GtkWidget *button, gpointer user_data);
void load_doctors(GtkWidget *combo_box);
void delete_appointment(GtkWidget *button, gpointer user_data);
void show_all_appointments(GtkWidget *widget, gpointer data);
void on_show_all_appointments_clicked(GtkWidget *widget, gpointer data);
void add_doctor(GtkWidget *widget, gpointer data);
void delete_doctor(GtkWidget *widget, gpointer data);
void update_doctor(GtkWidget *widget, gpointer data);
void display_doctors(GtkWidget *widget, gpointer data);
void view_specific_doctor(GtkWidget *widget, gpointer data) ;


void create_login_window() {
    GtkWidget *login_window, *username_entry, *password_entry, *login_button, *box, *gif_image;
    GtkCssProvider *provider;
    GdkDisplay *display;
    GdkScreen *screen;

    // Create the login window
    login_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(login_window), "Login");
    gtk_window_set_default_size(GTK_WINDOW(login_window), 900, 800);
    g_signal_connect(login_window, "destroy", G_CALLBACK(on_window_destroy), NULL);

    // Create a vertical box to hold widgets
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(login_window), box);

    // Apply CSS for light red and white theme
    provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, 
                                    "* {"
                                    "  background-color: white;"
                                    "  color: black;"
                                    "}"
                                    "#login-box {"
                                    "  background-color: #9DD9F3;" /* Light Red */
                                    "  padding: 20px;"
                                    "  border-radius: 10px;"
                                    "}"
                                    "GtkEntry {"
                                    "  background-color: #9DD9F3 ;"
                                    "  border-radius: 5px;"
                                    "  padding: 10px;"
                                    "}"
                                    "GtkButton {"
                                    "  background-color: #FF6666;" /* Light Red Button */
                                    "  color: white;"
                                    "  border-radius: 5px;"
                                    "  padding: 10px;"
                                    "}"
                                    "GtkButton:hover {"
                                    "  background-color: #FF4444;" /* Darker Red on Hover */
                                    "}", -1, NULL);

    // Get the default GDK display and screen (fixing the error)
    display = gdk_display_get_default();  // Use this instead of gtk_window_get_display
    screen = gdk_display_get_screen(display, 0);  // Get the default screen

    gtk_style_context_add_provider_for_screen(screen, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    // Create the username entry field
    username_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(username_entry), "Username");
    gtk_box_pack_start(GTK_BOX(box), username_entry, FALSE, FALSE, 30);

    // Create the password entry field
    password_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(password_entry), "Password");
    gtk_entry_set_visibility(GTK_ENTRY(password_entry), FALSE);  // Hide the password
    gtk_box_pack_start(GTK_BOX(box), password_entry, FALSE, FALSE, 30);

    // Create the login button
    login_button = gtk_button_new_with_label("Login");
    g_signal_connect(login_button, "clicked", G_CALLBACK(on_login_button_clicked), username_entry);
    gtk_box_pack_start(GTK_BOX(box), login_button, FALSE, FALSE, 30);

    // Set the style to the box
    gtk_widget_set_name(box, "login-box");

    // Load the GIF image and add it below the login form
    gif_image = gtk_image_new_from_file("/Users/bhavyatiwari/Desktop/HOSP.gif");  // Replace with the actual path to your GIF

    // Step 1: Set the size of the GIF image (you can adjust the size as needed)
    gtk_widget_set_size_request(gif_image, 80, 70);  // Set width and height of the GIF

    gtk_image_set_pixel_size(GTK_IMAGE(gif_image), 100);


    // Add the image to the box with some padding
    gtk_box_pack_start(GTK_BOX(box), gif_image, FALSE, FALSE, 20);  // Adjust the FALSE/TRUE values based on your needs

    // Show all widgets in the window
    gtk_widget_show_all(login_window);
}



void on_login_button_clicked(GtkWidget *widget, gpointer data) {
    const gchar *username = gtk_entry_get_text(GTK_ENTRY(data));  // Assume entry is passed for username
    if (strcmp(username, "medicare") == 0) {
        gtk_widget_hide(GTK_WIDGET(widget)); // Hide login screen
        create_main_window();  // Show main window
    } else {
        g_print("Invalid username!\n");
    }

    const gchar *password = gtk_entry_get_text(GTK_ENTRY(data));  // Assume entry is passed for username
    if (strcmp(password, "12345") == 0) {
        gtk_widget_hide(GTK_WIDGET(widget)); // Hide login screen
        create_main_window();  // Show main window
    } else {
        g_print("Invalid password\n");
    }
}


// Callback for quitting the application
void on_window_destroy(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

void apply_css(GtkWidget *widget) {
    GtkCssProvider *provider = gtk_css_provider_new();
    GdkDisplay *display;
    GdkScreen *screen;

    // CSS content
    const char *css = 
        "* { "
        "   background-color: #E6CFD4; "  // Set background color to black
        "} "
        "button { "
        "   font-size: 16px; "
        "   padding: 10px; "
        "   border-radius: 5px; "
        "   margin: 5px; "
        "} ";

    // Load the CSS and check for errors
    GError *error = NULL;
    gtk_css_provider_load_from_data(provider, css, -1, &error);
    if (error) {
        g_print("CSS Error: %s\n", error->message);
        g_clear_error(&error);
    }

    // Get the display and screen
    display = gdk_display_get_default();
    screen = gdk_display_get_default_screen(display);

    // Apply the CSS to the default screen
    gtk_style_context_add_provider_for_screen(
        screen,
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );

    // Force redraw
    gtk_widget_queue_draw(widget);

    // Cleanup
    g_object_unref(provider);
}


void create_main_window() {
    GtkWidget *box;
    GtkWidget *button_patient, *button_appointment, *button_doctor, *button_exit;
    GtkWidget *gif_image;

    GtkWidget *main_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(main_window), "Medicare - Hospital Management System");
    gtk_window_set_default_size(GTK_WINDOW(main_window), 900, 800);
    g_signal_connect(main_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Apply CSS styling if needed
    apply_css(main_window);

    // Create a vertical box container with reduced spacing
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5); // Reduced spacing between buttons
    gtk_container_add(GTK_CONTAINER(main_window), box);

    // Create and pack the "Patient Management" button
    button_patient = gtk_button_new_with_label("Patient Management");
    g_signal_connect(button_patient, "clicked", G_CALLBACK(on_patient_manage_clicked), NULL);
    gtk_widget_set_hexpand(button_patient, TRUE);
    gtk_widget_set_vexpand(button_patient, FALSE);
    gtk_widget_set_size_request(button_patient, 250, 60); // Set button size
    gtk_box_pack_start(GTK_BOX(box), button_patient, FALSE, FALSE, 0);

    // Create and pack the "Appointment Management" button
    button_appointment = gtk_button_new_with_label("Appointment Management");
    g_signal_connect(button_appointment, "clicked", G_CALLBACK(on_appointment_manage_clicked), NULL);
    gtk_widget_set_hexpand(button_appointment, TRUE);
    gtk_widget_set_vexpand(button_appointment, FALSE);
    gtk_widget_set_size_request(button_appointment, 250, 60);
    gtk_box_pack_start(GTK_BOX(box), button_appointment, FALSE, FALSE, 0);

    // Create and pack the "Doctor Management" button
    button_doctor = gtk_button_new_with_label("Doctor Management");
    g_signal_connect(button_doctor, "clicked", G_CALLBACK(on_doctor_manage_clicked), NULL);
    gtk_widget_set_hexpand(button_doctor, TRUE);
    gtk_widget_set_vexpand(button_doctor, FALSE);
    gtk_widget_set_size_request(button_doctor, 250, 60);
    gtk_box_pack_start(GTK_BOX(box), button_doctor, FALSE, FALSE, 0);

    // Create and pack the "Exit" button
    button_exit = gtk_button_new_with_label("Exit");
    g_signal_connect(button_exit, "clicked", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_set_hexpand(button_exit, TRUE);
    gtk_widget_set_vexpand(button_exit, FALSE);
    gtk_widget_set_size_request(button_exit, 250, 60);
    gtk_box_pack_start(GTK_BOX(box), button_exit, FALSE, FALSE, 0);

    // Create and pack the GIF image
    gif_image = gtk_image_new_from_file("/Users/bhavyatiwari/Desktop/staff.gif"); // Replace with the path to your GIF file
    gtk_box_pack_end(GTK_BOX(box), gif_image, TRUE, TRUE, 0); // Add GIF at the bottom


    // Show all widgets in the main window
    gtk_widget_show_all(main_window);
}


void add_patient(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_patient_id, *entry_first_name, *entry_last_name, *entry_age, *entry_medical_issue, *entry_contact_number;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Add Patient", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // Create entry fields for the patient's details
    entry_patient_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Patient ID");
    
    entry_first_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_first_name), "First Name");
    
    entry_last_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_last_name), "Last Name");
    
    entry_age = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_age), "Age");
    
    entry_medical_issue = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_medical_issue), "Medical Issue");
    
    entry_contact_number = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_contact_number), "Contact Number");
    
    // Pack the entry widgets into the dialog box
    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 10);
    gtk_box_pack_start(GTK_BOX(content_area), entry_first_name, TRUE, TRUE, 10);
    gtk_box_pack_start(GTK_BOX(content_area), entry_last_name, TRUE, TRUE, 10);
    gtk_box_pack_start(GTK_BOX(content_area), entry_age, TRUE, TRUE, 10);
    gtk_box_pack_start(GTK_BOX(content_area), entry_medical_issue, TRUE, TRUE, 10);
    gtk_box_pack_start(GTK_BOX(content_area), entry_contact_number, TRUE, TRUE, 10);
    
    gtk_widget_show_all(dialog);
    
    // Run the dialog and get the response
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        // Retrieve the values entered by the user
        const gchar *patient_id_str = gtk_entry_get_text(GTK_ENTRY(entry_patient_id));
        const gchar *first_name = gtk_entry_get_text(GTK_ENTRY(entry_first_name));
        const gchar *last_name = gtk_entry_get_text(GTK_ENTRY(entry_last_name));
        const gchar *age_str = gtk_entry_get_text(GTK_ENTRY(entry_age));
        const gchar *medical_issue = gtk_entry_get_text(GTK_ENTRY(entry_medical_issue));
        const gchar *contact_number = gtk_entry_get_text(GTK_ENTRY(entry_contact_number));
        
        // Convert patient ID to integer
        int patient_id = atoi(patient_id_str);
        int age = atoi(age_str);
        
        // Create a Patient struct and fill it with the data
        Patient patient;
        patient.patientId = patient_id;
        strncpy(patient.firstName, first_name, MAX_LEN);
        strncpy(patient.lastName, last_name, MAX_LEN);
        patient.age = age;
        strncpy(patient.medicalIssue, medical_issue, MAX_LEN);
        strncpy(patient.contactNumber, contact_number, MAX_LEN);
        
        // Save the new patient to the file
        FILE *file = fopen(PATIENT_FILE, "a");
        if (file) {
            fprintf(file, "%d,%s,%s,%d,%s,%s\n", patient.patientId, patient.firstName, patient.lastName, patient.age, patient.medicalIssue, patient.contactNumber);
            fclose(file);
            g_print("Patient added: %d, %s %s\n", patient.patientId, patient.firstName, patient.lastName);
        } else {
            g_print("Error saving patient data.\n");
        }
    }
    
    gtk_widget_destroy(dialog);
}


void delete_patient(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_patient_id;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Delete Patient", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    entry_patient_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Enter Patient ID to Delete");
    
    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 0);
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        const gchar *patient_id_str = gtk_entry_get_text(GTK_ENTRY(entry_patient_id));
        int patient_id = atoi(patient_id_str);
        
        // Open the patient file and delete the patient by ID
        FILE *file = fopen(PATIENT_FILE, "r");
        FILE *temp_file = fopen("temp.txt", "w");
        
        if (file && temp_file) {
            char line[512];
            int current_patient_id;
            gboolean patient_found = FALSE;

            while (fgets(line, sizeof(line), file)) {
                sscanf(line, "%d", &current_patient_id);

                if (current_patient_id == patient_id) {
                    patient_found = TRUE;
                } else {
                    fputs(line, temp_file);
                }
            }
            
            fclose(file);
            fclose(temp_file);

            if (patient_found) {
                remove(PATIENT_FILE);
                rename("temp.txt", PATIENT_FILE);
                g_print("Patient with ID %d deleted\n", patient_id);
            } else {
                g_print("Patient with ID %d not found\n", patient_id);
            }
        }
    }

    gtk_widget_destroy(dialog);
}
void on_exit_clicked(GtkWidget *widget, gpointer data) {
    // Add code for exiting the application, e.g., close the window
    gtk_main_quit();  // This will terminate the GTK main loop
}

void update_patient(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_patient_id, *entry_first_name, *entry_last_name, *entry_age, *entry_medical_issue, *entry_contact_number;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Update Patient", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    entry_patient_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Enter Patient ID to Update");
    
    entry_first_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_first_name), "First Name");

    entry_last_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_last_name), "Last Name");
    
    entry_age = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_age), "Age");
    
    entry_medical_issue = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_medical_issue), "Medical Issue");
    
    entry_contact_number = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_contact_number), "Contact Number");

    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_first_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_last_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_age, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_medical_issue, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_contact_number, TRUE, TRUE, 0);
    
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        int patient_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_patient_id)));
        const gchar *first_name = gtk_entry_get_text(GTK_ENTRY(entry_first_name));
        const gchar *last_name = gtk_entry_get_text(GTK_ENTRY(entry_last_name));
        const gchar *age_str = gtk_entry_get_text(GTK_ENTRY(entry_age));
        const gchar *medical_issue = gtk_entry_get_text(GTK_ENTRY(entry_medical_issue));
        const gchar *contact_number = gtk_entry_get_text(GTK_ENTRY(entry_contact_number));
        
        // Open the patient file and update the patient by ID
        FILE *file = fopen(PATIENT_FILE, "r");
        FILE *temp_file = fopen("temp.txt", "w");
        
        if (file && temp_file) {
            char line[512];
            int current_patient_id;
            gboolean patient_found = FALSE;

            while (fgets(line, sizeof(line), file)) {
                sscanf(line, "%d", &current_patient_id);

                if (current_patient_id == patient_id) {
                    fprintf(temp_file, "%d,%s,%s,%d,%s,%s\n", patient_id, first_name, last_name, atoi(age_str), medical_issue, contact_number);
                    patient_found = TRUE;
                } else {
                    fputs(line, temp_file);
                }
            }

            fclose(file);
            fclose(temp_file);

            if (patient_found) {
                remove(PATIENT_FILE);
                rename("temp.txt", PATIENT_FILE);
                g_print("Patient with ID %d updated\n", patient_id);
            } else {
                g_print("Patient with ID %d not found\n", patient_id);
            }
        }
    }

    gtk_widget_destroy(dialog);
}


void display_patients(GtkWidget *widget, gpointer data) {
    GtkWidget *display_window;
    GtkWidget *text_view;
    GtkTextBuffer *text_buffer;
    GtkWidget *scroll_window;

    display_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(display_window), "All Patients");
    gtk_window_set_default_size(GTK_WINDOW(display_window), 500, 400);
    
    text_view = gtk_text_view_new();
    text_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
    gtk_text_buffer_set_text(text_buffer, "", -1);  // Clear text initially
    
    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll_window), text_view);
    gtk_container_add(GTK_CONTAINER(display_window), scroll_window);
    
    // Read the file and display patients' information
    FILE *file = fopen(PATIENT_FILE, "r");
    if (file == NULL) {
        g_print("Error opening patient file!\n");
        return;
    }

    char line[512];
    while (fgets(line, sizeof(line), file)) {
        gtk_text_buffer_insert_at_cursor(text_buffer, line, -1);
    }

    fclose(file);
    
    gtk_widget_show_all(display_window);
}

void view_specific_patient(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_patient_id;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("View Specific Patient", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    entry_patient_id = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Enter Patient ID");
    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 0);
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        int patient_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_patient_id)));
        
        // Read patient file to find the specific patient by ID
        FILE *file = fopen(PATIENT_FILE, "r");
        if (file) {
            char line[512];
            int current_patient_id;
            gboolean patient_found = FALSE;
            
            while (fgets(line, sizeof(line), file)) {
                sscanf(line, "%d", &current_patient_id);
                
                if (current_patient_id == patient_id) {
                    g_print("Patient Found: %s", line);
                    patient_found = TRUE;
                    break;
                }
            }
            
            fclose(file);
            
            if (!patient_found) {
                g_print("Patient with ID %d not found\n", patient_id);
            }
        } else {
            g_print("Error opening patient file!\n");
        }
    }

    gtk_widget_destroy(dialog);
}

  
  
void on_patient_manage_clicked(GtkWidget *widget, gpointer data) {
    g_print("Patient management window created!\n");

    // Create a new window for patient management
    GtkWidget *patient_window;
    GtkWidget *vbox;
    GtkWidget *button_add, *button_delete, *button_update, *button_display_all;
    GtkWidget *entry = gtk_entry_new(); 
    GtkWidget *button_view_specific;

    patient_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(patient_window), "Patient Management");
    gtk_window_set_default_size(GTK_WINDOW(patient_window), 500, 450);
    g_signal_connect(patient_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Create a vertical box to hold buttons
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(patient_window), vbox);

    // Create buttons for various patient operations
    button_add = gtk_button_new_with_label("Add Patient");
    button_delete = gtk_button_new_with_label("Delete Patient");
    button_update = gtk_button_new_with_label("Update Patient");
    button_display_all = gtk_button_new_with_label("Display All Patients");
    button_view_specific=gtk_button_new_with_label("View Specifiv Patient");

    // Connect buttons to respective functions
    g_signal_connect(button_add, "clicked", G_CALLBACK(add_patient), NULL);
    g_signal_connect(button_delete, "clicked", G_CALLBACK(delete_patient), NULL);
    g_signal_connect(button_update, "clicked", G_CALLBACK(update_patient), NULL);
    g_signal_connect(button_display_all, "clicked", G_CALLBACK(display_patients), NULL);
    g_signal_connect(button_view_specific, "clicked", G_CALLBACK(view_specific_patient),NULL );

    // Add buttons to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), button_add, TRUE, TRUE, 20);
    gtk_box_pack_start(GTK_BOX(vbox), button_delete, TRUE, TRUE, 20);
    gtk_box_pack_start(GTK_BOX(vbox), button_update, TRUE, TRUE, 20);
    gtk_box_pack_start(GTK_BOX(vbox), button_display_all, TRUE, TRUE, 20);
    gtk_box_pack_start(GTK_BOX(vbox), button_view_specific, TRUE, TRUE,20);

    // Show the patient management window
    gtk_widget_show_all(patient_window);
}


// Function to read doctor names from file and populate the combo box
void load_doctors(GtkWidget *combo_box) {
    FILE *file = fopen(DOCTOR_FILE, "r");
    if (file == NULL) {
        g_print("Error opening doctor file!\n");
        return;
    }

    char doctor_name[100];
    while (fgets(doctor_name, sizeof(doctor_name), file)) {
        // Remove newline character from the doctor name
        doctor_name[strcspn(doctor_name, "\n")] = 0;
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), doctor_name);
    }

    fclose(file);
}

void create_appointment(GtkWidget *widget, gpointer data) {
    GtkWidget *entry_patient_id, *entry_fname, *entry_lname, *entry_emergno, *entry_date, *entry_time;
    GtkWidget *combo_box_doctor;
    gint response;
    
    // Get the top-level window for the dialog
    GtkWindow *parent_window = GTK_WINDOW(gtk_widget_get_toplevel(widget));
    if (!GTK_IS_WINDOW(parent_window)) {
        g_print("Error: Parent window not found!\n");
        return;
    }

    // Create the dialog for creating appointment
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Create Appointment", parent_window,
                                                    GTK_DIALOG_MODAL, "_OK", GTK_RESPONSE_OK,
                                                    "_Cancel", GTK_RESPONSE_CANCEL, NULL);
    GtkWidget *content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));

    // Create input fields for the appointment
    entry_patient_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Patient ID");

    entry_fname = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_fname), "First Name");

    entry_lname = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_lname), "Last Name");

    entry_emergno = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_emergno), "Emergency Contact");

    entry_date = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_date), "Appointment Date (DD/MM/YYYY)");

    entry_time = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_time), "Appointment Time (HH:MM)");

    combo_box_doctor = gtk_combo_box_text_new();
    load_doctors(combo_box_doctor);

    // Pack the widgets into the dialog
    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_fname, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_lname, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_emergno, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_date, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_time, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), combo_box_doctor, TRUE, TRUE, 0);

    gtk_widget_show_all(dialog);

    // Run the dialog and get the response
    response = gtk_dialog_run(GTK_DIALOG(dialog));

    if (response == GTK_RESPONSE_OK) {
        // Retrieve entered data
        const gchar *patient_id_str = gtk_entry_get_text(GTK_ENTRY(entry_patient_id));
        const gchar *first_name = gtk_entry_get_text(GTK_ENTRY(entry_fname));
        const gchar *last_name = gtk_entry_get_text(GTK_ENTRY(entry_lname));
        const gchar *emergency_contact = gtk_entry_get_text(GTK_ENTRY(entry_emergno));
        const gchar *date = gtk_entry_get_text(GTK_ENTRY(entry_date));
        const gchar *time = gtk_entry_get_text(GTK_ENTRY(entry_time));
        const gchar *doctor_name = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo_box_doctor));

        if (doctor_name == NULL || strlen(patient_id_str) == 0 || strlen(first_name) == 0 ||
            strlen(last_name) == 0 || strlen(emergency_contact) == 0 || strlen(date) == 0 || strlen(time) == 0) {
            g_print("Error: All fields are required!\n");
        } else {
            // Create the schedule struct for the appointment
            schedule new_appointment;
            new_appointment.id = atoi(patient_id_str);
            strcpy(new_appointment.patient.fname, first_name);
            strcpy(new_appointment.patient.lname, last_name);
            strcpy(new_appointment.doctorname, doctor_name);
            strcpy(new_appointment.date, date);
            strcpy(new_appointment.emergno, emergency_contact);
            strcpy(new_appointment.time, time);

            // Save the appointment in the appointment file
            FILE *file = fopen(APPOINTMENT_FILE, "a");
            if (file == NULL) {
                g_print("Error opening appointment file: %s\n", APPOINTMENT_FILE);
            } else {
                fprintf(file, "ID: %d\nPatient: %s %s\nDoctor: %s\nDate: %s\nTime: %s\nEmergency: %s\n---------------------------------------\n",
                        new_appointment.id, new_appointment.patient.fname, new_appointment.patient.lname,
                        new_appointment.doctorname, new_appointment.date, new_appointment.time, new_appointment.emergno);
                fclose(file);
                g_print("Appointment created successfully!\n");
            }
        }
    }

    gtk_widget_destroy(dialog);
}



// Function to delete an appointment based on patient ID
void delete_appointment(GtkWidget *widget, gpointer data) {
    GtkWidget *entry_patient_id;
    gint response;
    
    // Create the dialog for deleting appointment
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Delete Appointment", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                                    GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                                    GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    GtkWidget *content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    entry_patient_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_patient_id), "Enter Patient ID to Delete");
    
    gtk_box_pack_start(GTK_BOX(content_area), entry_patient_id, TRUE, TRUE, 0);
    
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        int patient_id_to_delete = atoi(gtk_entry_get_text(GTK_ENTRY(entry_patient_id)));
        
        FILE *file = fopen(APPOINTMENT_FILE, "r");
        FILE *temp_file = fopen("temp.txt", "w");

        if (file && temp_file) {
            char line[512];
            int current_patient_id;
            gboolean found = FALSE;
            
            while (fgets(line, sizeof(line), file)) {
                if (sscanf(line, "ID: %d", &current_patient_id) == 1) {
                    if (current_patient_id == patient_id_to_delete) {
                        found = TRUE;
                        // Skip this appointment
                        while (fgets(line, sizeof(line), file) && strncmp(line, "---------------------------------------", 35) != 0);
                    }
                }
                if (!found) {
                    fputs(line, temp_file);
                }
            }
            
            fclose(file);
            fclose(temp_file);

            if (found) {
                remove(APPOINTMENT_FILE);
                rename("temp.txt", APPOINTMENT_FILE);
                g_print("Appointment deleted successfully!\n");
            } else {
                g_print("Appointment not found.\n");
            }
        } else {
            g_print("Error opening appointment file.\n");
        }
    }

    gtk_widget_destroy(dialog);
}

void show_all_appointments(GtkWidget *widget, gpointer data) {
    FILE *file = fopen("appointments.txt", "r");
    if (file == NULL) {
        g_print("Error opening appointment file!\n");
        return;
    }

    char line[512];
    schedule current_schedule;
    int line_count = 0;

    // Printing a header for aesthetic appeal
    printf("\n==================== All Appointments ====================\n\n");

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "ID:", 3) == 0) {
            sscanf(line, "ID: %d", &current_schedule.id);
            printf("Appointment ID: %d\n", current_schedule.id);
        } else if (strncmp(line, "Patient First Name:", 19) == 0) {
            sscanf(line, "Patient First Name: %s", current_schedule.patient.fname);
            printf("Patient Name: %s ", current_schedule.patient.fname);
        } else if (strncmp(line, "Patient Last Name:", 18) == 0) {
            sscanf(line, "Patient Last Name: %s", current_schedule.patient.lname);
            printf("%s\n", current_schedule.patient.lname);
        } else if (strncmp(line, "Doctor:", 7) == 0) {
            sscanf(line, "Doctor: %[^\n]", current_schedule.doctorname);
            printf("Doctor: Dr. %s\n", current_schedule.doctorname);
        } else if (strncmp(line, "Date:", 5) == 0) {
            sscanf(line, "Date: %s", current_schedule.date);
            printf("Date: %s\n", current_schedule.date);
        } else if (strncmp(line, "Time:", 5) == 0) {
            sscanf(line, "Time: %s", current_schedule.time);
            printf("Time: %s\n", current_schedule.time);
        } else if (strncmp(line, "Emergency Contact:", 18) == 0) {
            sscanf(line, "Emergency Contact: %s", current_schedule.emergno);
            printf("Emergency Contact: %s\n", current_schedule.emergno);
        } else if (strncmp(line, "---------------------------------------", 35) == 0) {
            printf("\n-----------------------------------------------------------\n");
        }
    }

    fclose(file);
    printf("\n===========================================================\n");
}

void on_show_all_appointments_clicked(GtkWidget *widget, gpointer data) {
    show_all_appointments(widget, data);
}


void on_appointment_manage_clicked(GtkWidget *widget, gpointer data) {
    GtkWidget *appointment_window;
    GtkWidget *vbox;
    GtkWidget *create_button, *delete_button, *button;

    // Create the appointment management window
    appointment_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(appointment_window), "Appointment Management");
    gtk_window_set_default_size(GTK_WINDOW(appointment_window), 500, 450);
    
    // Vertical box layout for buttons
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(appointment_window), vbox);

    // Create "Create Appointment" button
    create_button = gtk_button_new_with_label("Create Appointment");
    g_signal_connect(create_button, "clicked", G_CALLBACK(create_appointment), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), create_button, TRUE, TRUE, 20);

    // Create "Delete Appointment" button
    delete_button = gtk_button_new_with_label("Delete Appointment");
    g_signal_connect(delete_button, "clicked", G_CALLBACK(delete_appointment), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), delete_button, TRUE, TRUE, 20);

    // Create "View Specific Appointment" button
    button = gtk_button_new_with_label("Show all appointments");
    g_signal_connect(button, "clicked", G_CALLBACK(on_show_all_appointments_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), button, TRUE, TRUE, 20);

    // Show all widgets
    gtk_widget_show_all(appointment_window);
}

// Function to add a doctor to the file
void add_doctor(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_doctor_id, *entry_first_name, *entry_last_name, *entry_age, *entry_specialty, *entry_time, *entry_yoe;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Add Doctor", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // Create entry fields for the doctor's details
    entry_doctor_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_doctor_id), "Doctor ID");
    
    entry_first_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_first_name), "First Name");
    
    entry_last_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_last_name), "Last Name");
    
    entry_age = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_age), "Age");
    
    entry_specialty = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_specialty), "Specialty");
    
    entry_time = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_time), "Available Time");
    
    entry_yoe = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_yoe), "Years of Experience");
    
    // Pack the entry widgets into the dialog box
    gtk_box_pack_start(GTK_BOX(content_area), entry_doctor_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_first_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_last_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_age, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_specialty, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_time, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_yoe, TRUE, TRUE, 0);
    
    gtk_widget_show_all(dialog);
    
    // Run the dialog and get the response
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        // Retrieve the values entered by the user
        const gchar *doctor_id_str = gtk_entry_get_text(GTK_ENTRY(entry_doctor_id));
        const gchar *first_name = gtk_entry_get_text(GTK_ENTRY(entry_first_name));
        const gchar *last_name = gtk_entry_get_text(GTK_ENTRY(entry_last_name));
        const gchar *age_str = gtk_entry_get_text(GTK_ENTRY(entry_age));
        const gchar *specialty = gtk_entry_get_text(GTK_ENTRY(entry_specialty));
        const gchar *time = gtk_entry_get_text(GTK_ENTRY(entry_time));
        const gchar *yoe_str = gtk_entry_get_text(GTK_ENTRY(entry_yoe));
        
        // Convert doctor ID and years of experience to integers
        int doctor_id = atoi(doctor_id_str);
        int age = atoi(age_str);
        int yoe = atoi(yoe_str);
        
        // Create a Doctor struct and fill it with the data
        Doctor doctor;
        doctor.doctorId = doctor_id;
        strncpy(doctor.firstName, first_name, MAX_LEN);
        strncpy(doctor.lastName, last_name, MAX_LEN);
        doctor.age = age;
        strncpy(doctor.specialty, specialty, MAX_LEN);
        strncpy(doctor.time, time, MAX_LEN);
        doctor.YOE = yoe;
        
        // Save the new doctor to the file
        FILE *file = fopen(DOCTOR_FILE, "a");
        if (file) {
            fprintf(file, "%d,%s,%s,%d,%s,%s,%d\n", doctor.doctorId, doctor.firstName, doctor.lastName, doctor.age, doctor.specialty, doctor.time, doctor.YOE);
            fclose(file);
            g_print("Doctor added: %d, %s %s\n", doctor.doctorId, doctor.firstName, doctor.lastName);
        } else {
            g_print("Error saving doctor data.\n");
        }
    }
    
    gtk_widget_destroy(dialog);
}


// Function to delete a doctor by ID
void delete_doctor(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_doctor_id;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Delete Doctor", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    entry_doctor_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_doctor_id), "Enter Doctor ID to Delete");
    
    gtk_box_pack_start(GTK_BOX(content_area), entry_doctor_id, TRUE, TRUE, 0);
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        const gchar *doctor_id_str = gtk_entry_get_text(GTK_ENTRY(entry_doctor_id));
        int doctor_id = atoi(doctor_id_str);
        
        // Open the doctor file for reading
        FILE *file = fopen(DOCTOR_FILE, "r");
        if (!file) {
            g_print("Error opening the doctor file for reading!\n");
            gtk_widget_destroy(dialog);
            return;
        }
        
        // Create a temporary file to write data
        FILE *temp_file = fopen("temp.txt", "w");
        if (!temp_file) {
            g_print("Error opening temporary file for writing!\n");
            fclose(file);
            gtk_widget_destroy(dialog);
            return;
        }

        char line[512];
        int current_doctor_id;
        gboolean doctor_found = FALSE;

        while (fgets(line, sizeof(line), file)) {
            // Ensure that we properly parse the doctor ID from the line
            sscanf(line, "%d", &current_doctor_id);

            // If the doctor ID doesn't match the one we want to delete, write it to the temp file
            if (current_doctor_id != doctor_id) {
                fputs(line, temp_file);
            } else {
                doctor_found = TRUE; // Mark that the doctor was found and deleted
            }
        }
        
        fclose(file);
        fclose(temp_file);

        if (doctor_found) {
            // Remove the original doctor file and rename the temp file to the original file
            remove(DOCTOR_FILE);
            rename("temp.txt", DOCTOR_FILE);
            g_print("Doctor with ID %d deleted\n", doctor_id);
        } else {
            // If doctor not found, inform the user and leave the file unchanged
            remove("temp.txt"); // Clean up the temp file if no doctor was deleted
            g_print("Doctor with ID %d not found\n", doctor_id);
        }
    }

    gtk_widget_destroy(dialog);
}

// Function to update doctor information
void update_doctor(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_doctor_id, *entry_first_name, *entry_last_name, *entry_age, *entry_specialty, *entry_time, *entry_yoe;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("Update Doctor", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    entry_doctor_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_doctor_id), "Enter Doctor ID to Update");
    
    entry_first_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_first_name), "First Name");

    entry_last_name = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_last_name), "Last Name");
    
    entry_age = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_age), "Age");
    
    entry_specialty = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_specialty), "Specialty");
    
    entry_time = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_time), "Available Time");
    
    entry_yoe = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_yoe), "Years of Experience");

    gtk_box_pack_start(GTK_BOX(content_area), entry_doctor_id, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_first_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_last_name, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_age, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_specialty, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_time, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(content_area), entry_yoe, TRUE, TRUE, 0);
    
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        int doctor_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_doctor_id)));
        const gchar *first_name = gtk_entry_get_text(GTK_ENTRY(entry_first_name));
        const gchar *last_name = gtk_entry_get_text(GTK_ENTRY(entry_last_name));
        const gchar *age_str = gtk_entry_get_text(GTK_ENTRY(entry_age));
        const gchar *specialty = gtk_entry_get_text(GTK_ENTRY(entry_specialty));
        const gchar *time = gtk_entry_get_text(GTK_ENTRY(entry_time));
        const gchar *yoe_str = gtk_entry_get_text(GTK_ENTRY(entry_yoe));
        
        // Open the doctor file and update the doctor by ID
        FILE *file = fopen(DOCTOR_FILE, "r");
        FILE *temp_file = fopen("temp.txt", "w");
        
        if (file && temp_file) {
            char line[512];
            int current_doctor_id;
            gboolean doctor_found = FALSE;

            while (fgets(line, sizeof(line), file)) {
                sscanf(line, "%d", &current_doctor_id);

                if (current_doctor_id == doctor_id) {
                    fprintf(temp_file, "%d,%s,%s,%d,%s,%s,%d\n", doctor_id, first_name, last_name, atoi(age_str), specialty, time, atoi(yoe_str));
                    doctor_found = TRUE;
                } else {
                    fputs(line, temp_file);
                }
            }

            fclose(file);
            fclose(temp_file);

            if (doctor_found) {
                remove(DOCTOR_FILE);
                rename("temp.txt", DOCTOR_FILE);
                g_print("Doctor with ID %d updated\n", doctor_id);
            } else {
                g_print("Doctor with ID %d not found\n", doctor_id);
            }
        }
    }

    gtk_widget_destroy(dialog);
}

// Function to display all doctors
void display_doctors(GtkWidget *widget, gpointer data) {
    GtkWidget *display_window;
    GtkWidget *text_view;
    GtkTextBuffer *text_buffer;
    GtkWidget *scroll_window;

    display_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(display_window), "All Doctors");
    gtk_window_set_default_size(GTK_WINDOW(display_window), 500, 400);
    
    text_view = gtk_text_view_new();
    text_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
    gtk_text_buffer_set_text(text_buffer, "", -1);  // Clear text initially
    
    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll_window), text_view);
    gtk_container_add(GTK_CONTAINER(display_window), scroll_window);
    
    // Read the file and display doctors' information
    FILE *file = fopen(DOCTOR_FILE, "r");
    if (file == NULL) {
        g_print("Error opening doctor file!\n");
        return;
    }

    char line[512];
    while (fgets(line, sizeof(line), file)) {
        gtk_text_buffer_insert_at_cursor(text_buffer, line, -1);
    }

    fclose(file);
    
    gtk_widget_show_all(display_window);
}

// Function to view a specific doctor
void view_specific_doctor(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkWidget *entry_doctor_id;
    GtkWidget *content_area;
    gint response;
    
    dialog = gtk_dialog_new_with_buttons("View Specific Doctor", GTK_WINDOW(gtk_widget_get_toplevel(widget)),
                                        GTK_DIALOG_MODAL, GTK_STOCK_OK, GTK_RESPONSE_OK,
                                        GTK_STOCK_CANCEL, GTK_RESPONSE_CANCEL, NULL);
    
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    entry_doctor_id = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_doctor_id), "Enter Doctor ID");
    
    gtk_box_pack_start(GTK_BOX(content_area), entry_doctor_id, TRUE, TRUE, 0);
    gtk_widget_show_all(dialog);
    
    response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        int doctor_id = atoi(gtk_entry_get_text(GTK_ENTRY(entry_doctor_id)));
        
        // Read doctor file to find the specific doctor by ID
        FILE *file = fopen(DOCTOR_FILE, "r");
        if (file) {
            char line[512];
            int current_doctor_id;
            gboolean doctor_found = FALSE;
            
            while (fgets(line, sizeof(line), file)) {
                sscanf(line, "%d", &current_doctor_id);
                
                if (current_doctor_id == doctor_id) {
                    g_print("Doctor Found: %s", line);
                    doctor_found = TRUE;
                    break;
                }
            }
            
            fclose(file);
            
            if (!doctor_found) {
                g_print("Doctor with ID %d not found\n", doctor_id);
            }
        } else {
            g_print("Error opening doctor file!\n");
        }
    }

    gtk_widget_destroy(dialog);
}

void on_doctor_manage_clicked(GtkWidget *widget, gpointer data) {
    GtkWidget *doctor_window;
    GtkWidget *vbox;
    GtkWidget *add_button, *delete_button, *update_button, *display_button, *view_button;

    // Create the doctor management window
    doctor_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(doctor_window), "Doctor Management");
    gtk_window_set_default_size(GTK_WINDOW(doctor_window), 500, 450);
    g_signal_connect(doctor_window, "destroy", G_CALLBACK(gtk_widget_destroy), NULL);

    // Create a vertical box to organize the buttons
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(doctor_window), vbox);

    // Create button to add a doctor
    add_button = gtk_button_new_with_label("Add Doctor");
    g_signal_connect(add_button, "clicked", G_CALLBACK(add_doctor), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), add_button, TRUE, TRUE, 20);

    // Create button to delete a doctor
    delete_button = gtk_button_new_with_label("Delete Doctor");
    g_signal_connect(delete_button, "clicked", G_CALLBACK(delete_doctor), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), delete_button, TRUE, TRUE, 20);

    // Create button to update a doctor
    update_button = gtk_button_new_with_label("Update Doctor");
    g_signal_connect(update_button, "clicked", G_CALLBACK(update_doctor), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), update_button, TRUE, TRUE, 20);

    // Create button to display all doctors
    display_button = gtk_button_new_with_label("Display Doctors");
    g_signal_connect(display_button, "clicked", G_CALLBACK(display_doctors), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), display_button, TRUE, TRUE, 20);

    // Create button to view specific doctor
    view_button = gtk_button_new_with_label("View Specific Doctor");
    g_signal_connect(view_button, "clicked", G_CALLBACK(view_specific_doctor), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), view_button, TRUE, TRUE, 20);

    // Show all widgets
    gtk_widget_show_all(doctor_window);
}

gboolean load_app(gpointer data) {
    static double progress = 0.0;

    progress += 0.1;
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), progress);

    if (progress >= 1.0) {
        // When loading is complete, destroy the loading window and create the login window
        gtk_widget_destroy(loading_window);
        create_login_window(); // Create login window after loading is done
        return G_SOURCE_REMOVE;  // Stop the timeout after loading is complete
    }

    return G_SOURCE_CONTINUE;  // Continue calling the callback
}

gboolean animate_welcome_text(gpointer data) {
    static float opacity = 0.0;  // Opacity range from 0.0 to 1.0

    // If opacity reaches 1.0, stop the animation
    if (opacity >= 1.0) {
        return FALSE;  // Stop the animation
    }

    // Increment opacity gradually
    opacity += 0.05;  // Increase by 0.05 each time

    // Apply the new opacity to the welcome_label
    gtk_widget_set_opacity(welcome_label, opacity);

    return TRUE; // Continue the animation
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);  // Initialize GTK

    // Create the loading window
    loading_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(loading_window), "Loading...");
    gtk_window_set_default_size(GTK_WINDOW(loading_window), 900, 800);
    gtk_container_set_border_width(GTK_CONTAINER(loading_window), 30);

    // Create a vertical box for the layout
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 30);
    gtk_container_add(GTK_CONTAINER(loading_window), vbox);

    // Add the hospital logo image to the loading window
    GtkWidget *image = gtk_image_new_from_file("/Users/bhavyatiwari/Desktop/medicare.jpeg");  // Replace with actual image path
    if (!image) {
        g_message("Error: Image not found!");
        GtkWidget *error_label = gtk_label_new("Error: Image not found!");
        gtk_box_pack_start(GTK_BOX(vbox), error_label, TRUE, TRUE, 0);
    } else {
        gtk_image_set_pixel_size(GTK_IMAGE(image), 400);  // Scale image
        gtk_box_pack_start(GTK_BOX(vbox), image, TRUE, TRUE, 0);
    }

    // Add the welcome message with custom font and color
    welcome_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(welcome_label), "<span font_desc='Cursive Bold 24' foreground='white'>Welcome to Medicare</span>");
    gtk_box_pack_start(GTK_BOX(vbox), welcome_label, FALSE, FALSE, 0);

    // Create a progress bar
    progress_bar = gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress_bar), 0.0);  // Initial progress
    gtk_widget_set_size_request(progress_bar, 300, 30);  // Make it bold and shorter
    gtk_box_pack_start(GTK_BOX(vbox), progress_bar, FALSE, FALSE, 20);

    // Loading message
    GtkWidget *loading_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(loading_label), "<span font_desc='Serif Bold 18' foreground='black'>Loading, please wait...</span>");
    gtk_box_pack_start(GTK_BOX(vbox), loading_label, FALSE, FALSE, 30);

    // Add "Hospital Management System" label with aesthetic font
    system_label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(system_label), "<span font_desc='Courier 18 italic' foreground='white'>Hospital Management System</span>");
    gtk_box_pack_start(GTK_BOX(vbox), system_label, FALSE, FALSE, 50);

    // Load CSS for background color
    GtkCssProvider *css_provider = gtk_css_provider_new();
    const gchar *css = "window { background-color: #E73C35; }"; // Set background color
    gtk_css_provider_load_from_data(css_provider, css, -1, NULL);

    // Apply CSS style to the loading window
    GtkStyleContext *context = gtk_widget_get_style_context(loading_window);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    // Show the loading window
    gtk_widget_show_all(loading_window);

    // Start the fade-in animation for the welcome text
    g_timeout_add(50, animate_welcome_text, NULL); // Every 50ms to animate

    // Simulate loading using timeout (every 1000ms, or 1 second)
    g_timeout_add(1000, load_app, NULL);

    // Start the GTK main loop
    gtk_main();

    return 0;
}