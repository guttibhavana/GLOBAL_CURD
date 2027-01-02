#include <stdio.h>
#include <string.h>

#define VALUE_LENGTH 20

void displayRecord();

int main()
{
    displayRecord();
    return 0;
}

void displayRecord()
{
    FILE *fp_fields = fopen("fields.cfg", "r");
    FILE *fp_details = fopen("framework.dat", "rb");

    char field_line[100];
    char field_values[100][VALUE_LENGTH + 1];

    int record_count = 0;
    int field_count = 0;
    int field_index;
    int delete_flag;

    if (fp_fields == NULL || fp_details == NULL)
    {
        printf("Error opening files.\n");

        if (fp_fields != NULL)
            fclose(fp_fields);

        if (fp_details != NULL)
            fclose(fp_details);

        return;
    }

    // Count the fields.
    while (fgets(field_line, sizeof(field_line), fp_fields) != NULL)
    {
        field_count++;
    }

    // Read multiple records.
    while (1)
    {
        rewind(fp_fields);

        for (field_index = 0; field_index < field_count; field_index++)
        {
            if (fgets(field_line, sizeof(field_line), fp_fields) == NULL)
                break;

            if (fread(field_values[field_index], VALUE_LENGTH, 1, fp_details) != 1)
                break;

            field_values[field_index][VALUE_LENGTH] = '\0';
        }

        if (field_index < field_count)
            break;

        // Read delete flag.
        if (fread(&delete_flag, sizeof(int), 1, fp_details) != 1)
            break;


        // Display only active records.
        if (delete_flag == 0)
        {
             record_count++;
            printf("\n----- Record %d -----\n", record_count);

            rewind(fp_fields);

            for (field_index = 0; field_index < field_count; field_index++)
            {
                fgets(field_line, sizeof(field_line), fp_fields);
                field_line[strcspn(field_line, "\r\n")] = '\0';

                printf("%s: %s\n", field_line, field_values[field_index]);
            }
        }
    }

    fclose(fp_fields);
    fclose(fp_details);
}
