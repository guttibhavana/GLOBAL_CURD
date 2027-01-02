
#include <stdio.h>
#include <string.h>

#define VALUE_LENGTH 20

void searchRecord();

int main()
{
    searchRecord();
    return 0;
}

void searchRecord()
{
    FILE *fp_fields, *fp_records;

    char field_line[100];
    char field_values[100][VALUE_LENGTH + 1];
    char search_value[VALUE_LENGTH];

    int field_number;
    int field_count = 0;
    int field_index;
    int record_count = 0;
    int delete_flag;
    int found = 0;

    fp_fields = fopen("fields.cfg", "r");
    fp_records = fopen("framework.dat", "rb");

    if (fp_fields == NULL || fp_records == NULL)
    {
        printf("Error opening files.\n");

        if (fp_fields != NULL)
            fclose(fp_fields);

        if (fp_records != NULL)
            fclose(fp_records);

        return;
    }

    // Count the number of fields.
    while (fgets(field_line, sizeof(field_line), fp_fields) != NULL)
    {
        field_count++;
    }

    if (field_count == 0)
    {
        printf("No fields available.\n");
        fclose(fp_fields);
        fclose(fp_records);
        return;
    }

    // Display available fields.
    printf("\nAvailable fields:\n");

    rewind(fp_fields);

    for (field_index = 0; field_index < field_count; field_index++)
    {
        fgets(field_line, sizeof(field_line), fp_fields);
        field_line[strcspn(field_line, "\r\n")] = '\0';

        printf("%d. %s\n", field_index + 1, field_line);
    }

    // Select field.
    printf("\nEnter field number to search: ");
    scanf("%d", &field_number);

    if (field_number < 1 || field_number > field_count)
    {
        printf("Invalid field number.\n");
        fclose(fp_fields);
        fclose(fp_records);
        return;
    }

    // Enter search value.
    printf("Enter value to search: ");

    getchar();

    fgets(search_value, sizeof(search_value), stdin);
    search_value[strcspn(search_value, "\r\n")] = '\0';

    // Search records.
    while (1)
    {
        for (field_index = 0; field_index < field_count; field_index++)
        {
            if (fread(field_values[field_index], VALUE_LENGTH, 1, fp_records) != 1)
                break;

            field_values[field_index][VALUE_LENGTH] = '\0';
        }

        if (field_index < field_count)
            break;

        if (fread(&delete_flag, sizeof(int), 1, fp_records) != 1)
            break;

        if (delete_flag == 0)
        {
            record_count++;

            if (strcmp(field_values[field_number - 1], search_value) == 0)
            {
                found = 1;

                printf("\n----- Record %d -----\n", record_count);

                rewind(fp_fields);

                for (field_index = 0; field_index < field_count; field_index++)
                {
                    fgets(field_line, sizeof(field_line), fp_fields);
                    field_line[strcspn(field_line, "\r\n")] = '\0';

                    printf("%s: %s\n",
                           field_line,
                           field_values[field_index]);
                }
            }
        }
    }

    if (found == 0)
    {
        printf("\nNo matching record found.\n");
    }

    fclose(fp_fields);
    fclose(fp_records);
}
