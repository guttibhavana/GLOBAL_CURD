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
    FILE *fp_records = fopen("records.txt", "ab");

    char field_value[VALUE_LENGTH];
    char field_line[100];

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
        field_line[strcspn(field_line, "\n")] = '\0';

        printf("Enter %s: ", field_line);

        fgets(field_value, sizeof(field_value), stdin);

        field_value[strcspn(field_value, "\n")] = '\0';

        fwrite(field_value, VALUE_LENGTH, 1, fp_records);
    }

    fclose(fp_fields);
    fclose(fp_records);

    printf("\nRecord added successfully!\n");
}
