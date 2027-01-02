
#include <stdio.h>
#include <string.h>

#define VALUE_LENGTH 20

void updateRecord();

int main()
{
    updateRecord();
    return 0;
}

void updateRecord()
{
    FILE *fp_fields, *fp_records;

    char field_line[100];
    char field_values[100][VALUE_LENGTH + 1];
    char new_value[VALUE_LENGTH] = {0};

    int record_number, field_number;
    int record_count = 0;
    int field_count = 0;
    int field_index;
    int incrementer = 1;
    int delete_flag;

    long record_size;
    long position;

    fp_fields = fopen("fields.cfg", "r");
    fp_records = fopen("framework.dat", "rb+");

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

    // Calculate record size.
    record_size = (long)field_count * VALUE_LENGTH + sizeof(int);

    // Display active records.
    while (1)
    {
        rewind(fp_fields);

        for (field_index = 0; field_index < field_count; field_index++)
        {
            if (fgets(field_line, sizeof(field_line), fp_fields) == NULL)
                break;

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

    // Select record.
    printf("\nEnter record number to update: ");
    scanf("%d", &record_number);

    if (record_number < 1 || record_number > record_count)
    {
        printf("Invalid record number.\n");
        fclose(fp_fields);
        fclose(fp_records);
        return;
    }

    // Display available fields.
    printf("\nAvailable fields:\n");

    rewind(fp_fields);

    while (fgets(field_line, sizeof(field_line), fp_fields) != NULL)
    {
        field_line[strcspn(field_line, "\r\n")] = '\0';

        printf("%d. %s\n", incrementer, field_line);

        incrementer++;
    }

    // Select field.
    printf("\nEnter field number to update: ");
    scanf("%d", &field_number);

    if (field_number < 1 || field_number >= incrementer)
    {
        printf("Invalid field number.\n");
        fclose(fp_fields);
        fclose(fp_records);
        return;
    }

    // Find the selected active record.
    rewind(fp_records);
    record_count = 0;

    while (1)
    {
        for (field_index = 0; field_index < field_count; field_index++)
        {
            if (fread(field_values[field_index], VALUE_LENGTH, 1, fp_records) != 1)
                break;
        }

        if (field_index < field_count)
            break;

        position = ftell(fp_records);

        if (fread(&delete_flag, sizeof(int), 1, fp_records) != 1)
            break;

        if (delete_flag == 0)
        {
            record_count++;

            if (record_count == record_number)
                break;
        }
    }

    // Calculate the position of the selected field.
    position = position - (long)field_count * VALUE_LENGTH
               + (long)(field_number - 1) * VALUE_LENGTH;

    // Move to the selected field.
    fseek(fp_records, position, SEEK_SET);

    printf("Enter new value: ");

    getchar();

    if (fgets(new_value, sizeof(new_value), stdin) == NULL)
    {
        fclose(fp_fields);
        fclose(fp_records);
        return;
    }

    new_value[strcspn(new_value, "\r\n")] = '\0';

    // Update exactly VALUE_LENGTH bytes.
    fwrite(new_value, VALUE_LENGTH, 1, fp_records);

    fclose(fp_fields);
    fclose(fp_records);

    printf("\nRecord updated successfully!\n");
}
