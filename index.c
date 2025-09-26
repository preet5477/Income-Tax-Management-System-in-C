#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct Person {
    char fname[50];
    char lname[50];
    char pan[11]; 
    int age;
    int salary;
    int grossSal;
    int deduction;
    int taxAbleSal;    
    int tatalTaxAmt;
    int paydTax;
    int dueTaxAmt;
} p;

int isValidPAN(char* pan) {
    // Check if the PAN length is exactly 10 characters
    if (strlen(pan) != 10) {
        printf("PAN number must be exactly 10 characters long.\n");
        return 0; // Invalid PAN
    }
    // Check the first 5 characters: Must be uppercase letters (A-Z)
    for (int i = 0; i < 5; i++) {
        if (!isupper(pan[i])) {
            printf("First 5 characters must be uppercase letters (A-Z).\n");
            return 0; // Invalid PAN
        }
    }
    // Check the next 4 characters: Must be digits (0-9)
    for (int i = 5; i < 9; i++) {
        if (!isdigit(pan[i])) {
            printf("Characters 6 to 9 must be digits (0-9).\n");
            return 0; // Invalid PAN
        }
    }
    // Check the last character: Must be an uppercase letter (A-Z)
    if (!isupper(pan[9])) {
        printf("Last character must be an uppercase letter (A-Z).\n");
        return 0; // Invalid PAN
    }
    return 1; // Valid PAN
}

void addRecord(const char* filename) {
    printf("Enter First Name: ");
    scanf("%s", p.fname);
    printf("Enter Last Name: ");
    scanf("%s", p.lname);
    printf("Enter your PAN number: ");
    scanf("%s", p.pan); 
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Salary(Monthly): ");
    scanf("%d", &p.salary);
    
    // Convert names to uppercase
    for (int i = 0; p.fname[i] != '\0'; i++) {
        p.fname[i] = toupper(p.fname[i]);
    }

    for (int i = 0; p.lname[i] != '\0'; i++) {
        p.lname[i] = toupper(p.lname[i]);
    }

    p.grossSal=(p.salary*12);//assign gross salary    

     char yN; 
    int insAmt = 0; char insu; // for insurance
    int loanAmt = 0;char loan; // for loan
    int pfAmt = 0;  char pf; // for PF
    int othAmt = 0; char oth; // for other deductions

    printf("If Any Loan/Insurance - Y OR N: ");
    scanf(" %c", &yN);  // added space to avoid input buffer issues

    if (yN == 'Y' || yN == 'y') { // If any deduction
        // For Medical Insurance
        printf("Medical Insurance - Y OR N: ");
        scanf(" %c", &insu);

        if (insu == 'y' || insu == 'Y') { // If any insurance
            printf("Enter amount of Insurance (Monthly): ");
            scanf("%d", &insAmt);
        }

        // For Loan
        printf("Loan - Y OR N: ");
        scanf(" %c", &loan);
        if (loan == 'y' || loan == 'Y') { // If any loan
            printf("Enter amount of Loan (Monthly): ");
            scanf("%d", &loanAmt);
        }

        // For PF
        printf("PF - Y OR N: ");
        scanf(" %c", &pf);
        if (pf == 'y' || pf == 'Y') { // If PF
            printf("Enter amount of PF (Monthly): ");
            scanf("%d", &pfAmt);
        }

        // For Other Deductions
        printf("If Other Deduction - Y OR N: ");
        scanf(" %c", &oth);
        if (oth == 'y' || oth == 'Y') { // If other deduction
            printf("Enter amount of Other Deduction (Monthly): ");
            scanf("%d", &othAmt);
        }
    }

    int totDed = othAmt+pfAmt+loanAmt+insAmt;//Total Deduction monthly
    int totDedYear=totDed*12;                //Total Deduction yearly
    int txablSal=p.grossSal-totDedYear;      //Total taxable salary(after deduction)
    
    p.taxAbleSal=txablSal;//assign .
    p.deduction=totDedYear;
   // p.grossSal=grossSal;

    
    int currsal=txablSal;
    int taxamt=0;

    if (currsal > 1000000) {//10 lakh 
        taxamt += (currsal - 1000000) * 0.30; 
        currsal = 1000000; 
        //p.taxPer = 30; 
    }

    if (currsal > 500000) {
        taxamt += (currsal - 500000) * 0.20; 
        currsal = 500000; 
       // p.taxPer = 20; 
    }

    if (currsal > 250000) {
        taxamt += (currsal - 250000) * 0.05; 
        currsal = 250000;
       // p.taxPer = 5;
    }

    p.tatalTaxAmt=taxamt;//assign taxamt;


    printf("\n-------------------------------------------------\n");
    printf("\nYour Gross Salary is : %d Rs.\n",p.grossSal);
    printf("Total Deduction(Yearly) is : %d Rs.\n",totDedYear);
    printf("Total Taxable Salary(Yearly) is : %d Rs.\n",txablSal);
    printf("Total tax = %d",taxamt);    
    printf("\n-------------------------------------------------\n");

    p.paydTax=0;
    p.dueTaxAmt=p.tatalTaxAmt;    

    FILE* file = fopen(filename, "a+");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

   // if (isValidPAN(p.pan)) {
        fwrite(&p, sizeof(struct Person), 1, file);
    // } else {
    //     printf("Invalid PAN number. Please try again.\n");
    // }
    fclose(file);
}

void  showAllRecord(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fseek(file, 0, SEEK_END); 
    long file_size = ftell(file);  

    if (file_size == 0) {
        printf("No customer data found. The file is empty.\n");
    } else {
        printf("\n----------------------------------------------------------------------------------------------------------------------\n");
        printf("|SNo.| NAME   \t | PAN NUMBER |  AGE  |    SALARY   | GROSS SAL | DEDUCTION | TAXABLE SAL | TAX AMT  | PAID TAX | DUE TAX\n----------------------------------------------------------------------------------------------------------------------\n");
        int i = 1;
        rewind(file);  

        while (fread(&p, sizeof(struct Person), 1, file)) {
            printf("|%d.  | %s %s | %s |  %d  |  %dRS. | %dRS. | %dRS.| %dRS.| %dRS.| %dRS.| %dRS.|\n\n",i, p.fname, p.lname, p.pan, p.age, p.salary, p.grossSal,p.deduction,p.taxAbleSal,p.tatalTaxAmt,p.paydTax,p.dueTaxAmt);
            i++;
        }
        printf("----------------------------------------------------------------------------------------------------------------------\n");
    }

    fclose(file);
}

void deleteAllRecord(const char* filename) {
    FILE* file = fopen(filename, "w"); 
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fclose(file);
    printf("All Data Deleted.\n");
}

void updateRecord(const char* filename) {
    
    FILE *file = fopen(filename, "r+"); // Open file for both reading and writing
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char panToUpdate[11];
    int found = 0;

    printf("Enter PAN number of the customer to update: ");
    scanf("%s", panToUpdate); // Get PAN of the customer to update

    while (fread(&p, sizeof(struct Person), 1, file)) {
        if (strcmp(p.pan, panToUpdate) == 0) { // PAN found, proceed with update
            found = 1;
            printf("\n--------------------Customer Found--------------------\nName : %s %s\nAge : %d\nPan No. : %s\nGross Salary : %d\nTotal Tax : %d\nPaid Tax : %d\nDue Tax : %d\n", p.fname, p.lname,p.age,p.pan,p.grossSal,p.tatalTaxAmt,p.paydTax,p.dueTaxAmt);
           // printf("Updating details for PAN: %s\n", p.pan);
         
             //Update Name-
            char namY ;
            printf("Update Name - y or n.");
            scanf(" %c",&namY);
            if(namY=='y'|| namY=='Y'){
                printf("Enter First Name : ");
                scanf("%s",p.fname);
                printf("Enter Last Name : ");
                scanf("%s",p.lname);
            }

            //update salary-
            char salY ;
            printf("Update Salary - y or n.");
            scanf(" %c",&salY);
            // Allow user to update details
            if(salY=='y'|| salY=='Y'){
                printf("Enter new Salary (Monthly): ");
                scanf("%d", &p.salary);

                // Update deductions and taxable salary
                int insAmt = 0, loanAmt = 0, pfAmt = 0, othAmt = 0;

                printf("If Any Loan/Insurance - Y OR N: ");
                char yN;
                scanf(" %c", &yN);  // added space to avoid input buffer issues

                if (yN == 'Y' || yN == 'y') { // If any deduction
                    // For Medical Insurance
                    printf("Medical Insurance - Y OR N: ");
                    char insu;
                    scanf(" %c", &insu);

                    if (insu == 'y' || insu == 'Y') { // If any insurance
                        printf("Enter amount of Insurance (Monthly): ");
                        scanf("%d", &insAmt);
                    }

                    // For Loan
                    printf("Loan - Y OR N: ");
                    char loan;
                    scanf(" %c", &loan);
                    if (loan == 'y' || loan == 'Y') { // If any loan
                        printf("Enter amount of Loan (Monthly): ");
                        scanf("%d", &loanAmt);
                    }

                    // For PF
                    printf("PF - Y OR N: ");
                    char pf;
                    scanf(" %c", &pf);
                    if (pf == 'y' || pf == 'Y') { // If PF
                        printf("Enter amount of PF (Monthly): ");
                        scanf("%d", &pfAmt);
                    }

                    // For Other Deductions
                    printf("If Other Deduction - Y OR N: ");
                    char oth;
                    scanf(" %c", &oth);
                    if (oth == 'y' || oth == 'Y') { // If other deduction
                        printf("Enter amount of Other Deduction (Monthly): ");
                        scanf("%d", &othAmt);
                    }
                }

                int totDed = othAmt + pfAmt + loanAmt + insAmt; // Total Deduction monthly
                int totDedYear = totDed * 12;                    // Total Deduction yearly
                p.grossSal=(p.salary*12);                     //assign gross salary  
                int txablSal = p.grossSal - totDedYear;           // Total taxable salary(after deduction)

                p.taxAbleSal = txablSal;
                p.deduction = totDedYear;

                int currsal = txablSal;
                int taxamt = 0;

                if (currsal > 1000000) { // 10 lakh
                    taxamt += (currsal - 1000000) * 0.30;
                    currsal = 1000000;
                }

                if (currsal > 500000) {
                    taxamt += (currsal - 500000) * 0.20;
                    currsal = 500000;
                }

                if (currsal > 250000) {
                    taxamt += (currsal - 250000) * 0.05;
                    currsal = 250000;
                }

                p.tatalTaxAmt = taxamt;
                p.dueTaxAmt=p.tatalTaxAmt-p.paydTax;
            }
                           
          //Update Age-
            char ageY ;
            printf("Update Age - y or n.");
            scanf(" %c",&ageY);
            if(ageY=='Y' || ageY=='y'){
                printf("Enter  Age : ");
                scanf("%d",&p.age);
            }

            // Move the file pointer back to the start of the current record and update it
            fseek(file, -sizeof(struct Person), SEEK_CUR);
            fwrite(&p, sizeof(struct Person), 1, file); // Update the record in the file
            printf("Record updated successfully.\n");
            break;
        }
    }

    if (!found) {
        printf("Customer with PAN %s not found.\n", panToUpdate);
    }

    fclose(file);
}

// Function to delete a particular record by PAN number
void deleteOneRecord(const char* filename) {
    FILE *file = fopen(filename, "r"); // Open file in read mode
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    FILE *tempFile = fopen("temp.txt", "w"); // Create a temporary file to store the updated data
    if (tempFile == NULL) {
        printf("Error creating temporary file.\n");
        fclose(file);
        return;
    }

    char panToDelete[11];
    int found = 0;

    printf("Enter PAN number of the customer to delete: ");
    scanf("%s", panToDelete); // Get PAN of the customer to delete

    // Read all records from the file and write to the temporary file, except the one to delete
    while (fread(&p, sizeof(struct Person), 1, file)) {
        if (strcmp(p.pan, panToDelete) != 0) {
            // If PAN doesn't match, write the record to the temporary file
            fwrite(&p, sizeof(struct Person), 1, tempFile);
        } else {
            found = 1; // Mark as found if the record matches
        }
    }

    if (!found) {
        printf("Customer with PAN %s not found.\n", panToDelete);
    } else {
        printf("Record with PAN %s deleted successfully.\n", panToDelete);
    }

    // Close both the files
    fclose(file);
    fclose(tempFile);

    // Remove the original file and rename the temporary file to the original file name
    if (remove(filename) == 0) {
        if (rename("temp.txt", filename) == 0) {
            printf("Record successfully deleted from the file.\n");
        } else {
            printf("Error renaming the temporary file.\n");
        }
    } else {
        printf("Error deleting the original file.\n");
    }
}

//Function to Pay Tax
void payTax(const char* filename) {
    
    FILE *file = fopen(filename, "r+"); // Open file for both reading and writing
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char panToUpdate[11];
    int found = 0;

    printf("Enter PAN number of the customer to pay tax: ");
    scanf("%s", panToUpdate); // Get PAN of the customer to update

    while (fread(&p, sizeof(struct Person), 1, file)) {
        if (strcmp(p.pan, panToUpdate) == 0) { // PAN found, proceed with update
            found = 1;
            printf("\n--------------------Customer Found--------------------\nName : %s %s\nPan No. : %s\nDue Tax : %d\n", p.fname, p.lname,p.pan,p.dueTaxAmt);
           
           int amt;
           printf("Enter Amount - ");
           scanf("%d",&amt);  

           p.dueTaxAmt-=amt;
           p.paydTax+=amt;          

            // Move the file pointer back to the start of the current record and update it
            fseek(file, -sizeof(struct Person), SEEK_CUR);
            fwrite(&p, sizeof(struct Person), 1, file); // Update the record in the file
            printf("Tax Pay successfully.\n");
            break;
        }
    }

    if (!found) {
        printf("Customer with PAN %s not found.\n", panToUpdate);
    }

    fclose(file);
}


//Function to show one record
void showOneRecord(const char* filename) {
    
    FILE *file = fopen(filename, "r+"); // Open file for both reading and writing
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char panToUpdate[11];
    int found = 0;

    printf("Enter PAN number of Show Record: ");
    scanf("%s", panToUpdate); // Get PAN of the customer to update

    while (fread(&p, sizeof(struct Person), 1, file)) {
        if (strcmp(p.pan, panToUpdate) == 0) { // PAN found, proceed with update
            found = 1;
            printf("\n--------------------Customer --------------------\nName : %s %s\nPan No. : %s\nAge : %d\nSalary : %d\nGross Salary: %d\nDeduction: %d\nDue Tax : %d\nPaid Tax: %d\n", p.fname,p.lname,p.pan,p.age,p.salary,p.grossSal,p.deduction,p.dueTaxAmt,p.paydTax);
        }
    }

    if (!found) {
        printf("Customer with PAN %s not found.\n", panToUpdate);
    }

    fclose(file);
}

int main() {
    int choice;
    const char* filename = "person.txt";

    while (1) {
        printf("*****----------------------MENU----------------------*****\n");
        printf("1. Add Customer\n");
        printf("2. Show Customers\n");
        printf("3. Delete All Data\n");
        printf("4. Update Data\n");
        printf("5. Delete Customer\n");
        printf("6. Pay Tax\n");
        printf("7. Show One Record\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord(filename); // Write to file
                break;
            case 2:
                 showAllRecord(filename); // Read from file
                break;
            case 3:
                deleteAllRecord(filename); // Delete all data
                break;
            case 4:
                updateRecord(filename); // Update data
                break;                
            case 5:
                deleteOneRecord(filename); // Delete a customer's record
                break;
             case 6:
                payTax(filename); // Pay Tax
                break; 
            case 7:
                showOneRecord(filename); // Show a perticular Record
                break;              
            case 0:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}