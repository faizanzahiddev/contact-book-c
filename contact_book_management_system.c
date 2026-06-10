#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

struct Contact {
    char name[100];
    char phone[20];
};

int main() {

    FILE *fp, *temp;
    struct Contact c;
    char line[200];

    int choice;

    while (1) {

        printf("\n==== CONTACT BOOK MENU ====\n");
        printf("1. Add Contact\n");
        printf("2. View All Contacts\n");
        printf("3. Search Contact by Name\n");
        printf("4. Delete Contact by Name\n"); // UPDATED
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // no problem occurs

        if (choice == 1) {
            //               ADD CONTACT
            printf("Enter Name: ");
            fgets(c.name, sizeof(c.name), stdin);
            c.name[strcspn(c.name, "\n")] = 0;

            printf("Enter Phone: ");
            fgets(c.phone, sizeof(c.phone), stdin);
            c.phone[strcspn(c.phone, "\n")] = 0;

            // Validate phone number
            int valid = 1;
            int len = strlen(c.phone);

            if (len == 11) {
                for (int i = 0; i < 11; i++)
                    if (!isdigit(c.phone[i])) valid = 0;
            }
            else if (len == 13 && c.phone[0] == '+' && c.phone[1] == '9' && c.phone[2] == '2') {
                for (int i = 3; i < 13; i++)
                    if (!isdigit(c.phone[i])) valid = 0;
            }
            else valid = 0;

            if (!valid) {
                printf("Invalid phone number format!\n");
                continue;
            }

            // Check duplicates
            fp = fopen("contacts.txt", "r");
            int duplicatePhone = 0, duplicateName = 0;

            if (fp != NULL) {
                while (fgets(line, sizeof(line), fp)) {
                    char fileName[100], filePhone[20];
                    sscanf(line, "%[^|]|%s", fileName, filePhone);

                    if (strcmp(filePhone, c.phone) == 0)
                        duplicatePhone = 1;

                    if (strcasecmp(fileName, c.name) == 0)
                        duplicateName = 1;
                }
                fclose(fp);
            }

            if (duplicatePhone) {
                printf("Error: Phone number already exists!\n");
                continue;
            }

            if (duplicateName) {
                printf("Warning: Name already exists. Continue adding? (y/n): ");
                char ch;
                scanf(" %c", &ch);
                getchar();
                if (ch != 'y' && ch != 'Y') continue;
            }

            // Add contact
            fp = fopen("contacts.txt", "a");
            fprintf(fp, "%s|%s\n", c.name, c.phone);
            fclose(fp);

            printf("Contact Added Successfully!\n");
        }

        else if (choice == 2) {
            // ---------- VIEW CONTACTS ----------
            fp = fopen("contacts.txt", "r");
            if (!fp) {
                printf("No contacts found!\n");
                continue;
            }

            printf("\n--- CONTACT LIST ---\n");
            int count = 0;

            while (fgets(line, sizeof(line), fp)) {
                char fileName[100], filePhone[20];
                sscanf(line, "%[^|]|%s", fileName, filePhone);
                printf("%d) %s | %s\n", ++count, fileName, filePhone);
            }

            if (count == 0) printf("No contacts available.\n");

            fclose(fp);
        }

        else if (choice == 3) {
            // ---------- SEARCH ----------
            char searchName[100];
            printf("Enter name to search: ");
            fgets(searchName, sizeof(searchName), stdin);
            searchName[strcspn(searchName, "\n")] = 0;

            char searchLower[100];
            for (int i = 0; i <= strlen(searchName); i++)
                searchLower[i] = tolower(searchName[i]);

            fp = fopen("contacts.txt", "r");
            if (!fp) {
                printf("No contacts available.\n");
                continue;
            }

            int found = 0;
            while (fgets(line, sizeof(line), fp)) {
                char fileName[100], filePhone[20];
                sscanf(line, "%[^|]|%s", fileName, filePhone);

                char fileLower[100];
                for (int i = 0; i <= strlen(fileName); i++)
                    fileLower[i] = tolower(fileName[i]);

                if (strstr(fileLower, searchLower)) {
                    printf("Found: %s | %s\n", fileName, filePhone);
                    found = 1;
                }
            }

            if (!found) printf("No matching contact found.\n");

            fclose(fp);
        }

        else if (choice == 4) {
            // ---------- DELETE BY NAME ----------
            char delName[100];
            printf("Enter name to delete: ");
            fgets(delName, sizeof(delName), stdin);
            delName[strcspn(delName, "\n")] = 0;

            char delLower[100];
            for (int i = 0; i <= strlen(delName); i++)
                delLower[i] = tolower(delName[i]);

            fp = fopen("contacts.txt", "r");
            if (!fp) {
                printf("No contacts found.\n");
                continue;
            }

            temp = fopen("temp.txt", "w");

            int deleted = 0;
            while (fgets(line, sizeof(line), fp)) {
                char fileName[100], filePhone[20];
                sscanf(line, "%[^|]|%s", fileName, filePhone);

                char fileLower[100];
                for (int i = 0; i <= strlen(fileName); i++)
                    fileLower[i] = tolower(fileName[i]);

                if (strcmp(fileLower, delLower) != 0)
                    fprintf(temp, "%s|%s\n", fileName, filePhone);
                else
                    deleted = 1;
            }

            fclose(fp);
            fclose(temp);

            remove("contacts.txt");
            rename("temp.txt", "contacts.txt");

            if (deleted)
                printf("Contact deleted successfully!\n");
            else
                printf("No contact found with that name.\n");
        }

        else if (choice == 5) {
            printf("Exiting...\n");
            break;
        }

        else {
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
