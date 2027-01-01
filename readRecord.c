#include <stdio.h>
#include <string.h>

#define VALUE_LENGTH 20

void displayRecord();

int main() {
    displayRecord();
    return 0;
}

void displayRecord() {
    FILE *fp_fields = fopen("fields.cfg", "r");
    FILE *fp_details = fopen("records.txt", "rb");
    char field_line[100];
    char field_value[VALUE_LENGTH + 1];
    int record_count = 0;

    if (fp_fields == NULL || fp_details == NULL) {
        printf("Error opening files.\n");
        if (fp_fields != NULL) fclose(fp_fields);
        if (fp_details != NULL) fclose(fp_details);
        return;
    }

    while (1) {
        rewind(fp_fields);
        int field_found = 0;

        while (fgets(field_line, sizeof(field_line), fp_fields) != NULL) {
            if (fread(field_value, VALUE_LENGTH, 1, fp_details) != 1) {
                field_found = 0;
                break;
            }

            // Print the header only after confirming the first field exists
            if (field_found == 0) {
                printf("\n----- Record %d -----\n", ++record_count);
            }

            field_value[VALUE_LENGTH] = '\0';
            field_line[strcspn(field_line, "\r\n")] = '\0'; // Handles both \n and \r\n
            printf("%s: %s\n", field_line, field_value);
            field_found = 1;
        }

        if (field_found == 0) break;
    }

    fclose(fp_fields);
    fclose(fp_details);
}
