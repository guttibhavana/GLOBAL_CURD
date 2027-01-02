
#include <stdio.h>
#include <string.h>

#define VALUE_LENGTH 20

void createRecord();

int main()
{
    createRecord();
    return 0;
}

void createRecord()
{
    FILE *fp_fields = fopen("fields.cfg", "r");
    FILE *fp_records = fopen("framework.dat", "ab");

    char field_value[VALUE_LENGTH] = {0};
    char field_line[100];

    int delete_flag = 0;

    if (fp_fields == NULL || fp_records == NULL)
    {
        printf("Error opening files.\n");

        if (fp_fields != NULL)
            fclose(fp_fields);

        if (fp_records != NULL)
            fclose(fp_records);

        return;
    }

    while (fgets(field_line, sizeof(field_line), fp_fields) != NULL)
    {
        field_line[strcspn(field_line, "\r\n")] = '\0';

        printf("Enter %s: ", field_line);

        memset(field_value, 0, sizeof(field_value));

        if (fgets(field_value, sizeof(field_value), stdin) == NULL)
            break;

        field_value[strcspn(field_value, "\r\n")] = '\0';

        fwrite(field_value, VALUE_LENGTH, 1, fp_records);
    }

    // Write delete flag after all field values.
    fwrite(&delete_flag, sizeof(int), 1, fp_records);

    fclose(fp_fields);
    fclose(fp_records);

    printf("\nRecord added successfully!\n");
}
