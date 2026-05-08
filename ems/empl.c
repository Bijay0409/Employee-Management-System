#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMP 100
#define MAX_USERS 10
#define MAX_NAME 50

typedef struct
{
    int id;
    char name[MAX_NAME];
    char department[30];
    char position[30];
    float salary;
    char join_date[15];
} Employee;

typedef struct
{
    char username[20];
    char password[20];
    char security_q[100];
    char security_a[50];
} User;

Employee employees[MAX_EMP];
User users[MAX_USERS];

int emp_count = 0;
int user_count = 0;

/* Function Prototypes */
void clear_screen();
void show_current_time();
void load_data();
void save_data();
void login();
void register_user();
void main_menu();
void add_employee();
void view_employees();
void search_employee();
void update_employee();
void delete_employee();

/* Clear Screen */
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Show Time */
void show_current_time()
{
    time_t t;
    struct tm *tm_info;

    time(&t);
    tm_info = localtime(&t);

    printf("=================================\n");
    printf(" Time : %02d:%02d:%02d\n",
           tm_info->tm_hour,
           tm_info->tm_min,
           tm_info->tm_sec);

    printf(" Date : %02d/%02d/%04d\n",
           tm_info->tm_mday,
           tm_info->tm_mon + 1,
           tm_info->tm_year + 1900);
    printf("=================================\n");
}

/* Load TXT Files */
void load_data()
{
    FILE *fp;

    fp = fopen("employees.txt", "r");
    if (fp != NULL)
    {
        while (fscanf(fp, "%d,%49[^,],%29[^,],%29[^,],%f,%14s\n",
                      &employees[emp_count].id,
                      employees[emp_count].name,
                      employees[emp_count].department,
                      employees[emp_count].position,
                      &employees[emp_count].salary,
                      employees[emp_count].join_date) == 6)
        {
            emp_count++;
        }
        fclose(fp);
    }

    fp = fopen("users.txt", "r");
    if (fp != NULL)
    {
        while (fscanf(fp, "%19[^,],%19[^,],%99[^,],%49[^\n]\n",
                      users[user_count].username,
                      users[user_count].password,
                      users[user_count].security_q,
                      users[user_count].security_a) == 4)
        {
            user_count++;
        }
        fclose(fp);
    }

    if (user_count == 0)
    {
        strcpy(users[0].username, "admin");
        strcpy(users[0].password, "admin123");
        strcpy(users[0].security_q, "Favorite color?");
        strcpy(users[0].security_a, "blue");
        user_count = 1;
        save_data();
    }
}

/* Save TXT Files */
void save_data()
{
    int i;
    FILE *fp;

    fp = fopen("employees.txt", "w");
    for (i = 0; i < emp_count; i++)
    {
        fprintf(fp, "%d,%s,%s,%s,%.2f,%s\n",
                employees[i].id,
                employees[i].name,
                employees[i].department,
                employees[i].position,
                employees[i].salary,
                employees[i].join_date);
    }
    fclose(fp);

    fp = fopen("users.txt", "w");
    for (i = 0; i < user_count; i++)
    {
        fprintf(fp, "%s,%s,%s,%s\n",
                users[i].username,
                users[i].password,
                users[i].security_q,
                users[i].security_a);
    }
    fclose(fp);
}

/* Login */
void login()
{
    char uname[20], pass[20];
    int i;

    while (1)
    {
        clear_screen();
        show_current_time();

        printf("\n===== LOGIN =====\n");
        printf("Username : ");
        scanf("%s", uname);

        printf("Password : ");
        scanf("%s", pass);

        for (i = 0; i < user_count; i++)
        {
            if (strcmp(uname, users[i].username) == 0 &&
                strcmp(pass, users[i].password) == 0)
            {
                printf("\nLogin Successful!\n");
                getchar();
                getchar();
                main_menu();
                return;
            }
        }

        printf("\nWrong Username or Password!\n");
        getchar();
        getchar();
    }
}

/* Register User */
void register_user()
{
    if (user_count >= MAX_USERS)
    {
        printf("User Limit Reached!\n");
        return;
    }

    getchar();

    printf("Username : ");
    fgets(users[user_count].username, 20, stdin);
    users[user_count].username[strcspn(users[user_count].username, "\n")] = 0;

    printf("Password : ");
    fgets(users[user_count].password, 20, stdin);
    users[user_count].password[strcspn(users[user_count].password, "\n")] = 0;

    printf("Security Question : ");
    fgets(users[user_count].security_q, 100, stdin);
    users[user_count].security_q[strcspn(users[user_count].security_q, "\n")] = 0;

    printf("Security Answer : ");
    fgets(users[user_count].security_a, 50, stdin);
    users[user_count].security_a[strcspn(users[user_count].security_a, "\n")] = 0;

    user_count++;
    save_data();

    printf("User Registered!\n");
}

/* Add Employee */
void add_employee()
{
    getchar();

    employees[emp_count].id = 1001 + emp_count;

    printf("Name : ");
    fgets(employees[emp_count].name, MAX_NAME, stdin);
    employees[emp_count].name[strcspn(employees[emp_count].name, "\n")] = 0;

    printf("Department : ");
    fgets(employees[emp_count].department, 30, stdin);
    employees[emp_count].department[strcspn(employees[emp_count].department, "\n")] = 0;

    printf("Position : ");
    fgets(employees[emp_count].position, 30, stdin);
    employees[emp_count].position[strcspn(employees[emp_count].position, "\n")] = 0;

    printf("Salary : ");
    scanf("%f", &employees[emp_count].salary);

    printf("Join Date : ");
    scanf("%s", employees[emp_count].join_date);

    emp_count++;
    save_data();

    printf("Employee Added!\n");
}

/* View Employees */
void view_employees()
{
    int i;

    for (i = 0; i < emp_count; i++)
    {
        printf("\nID        : %d", employees[i].id);
        printf("\nName      : %s", employees[i].name);
        printf("\nDepartment: %s", employees[i].department);
        printf("\nPosition  : %s", employees[i].position);
        printf("\nSalary    : %.2f", employees[i].salary);
        printf("\nJoin Date : %s\n", employees[i].join_date);
    }
}

/* Search Employee */
void search_employee()
{
    int id, i, found = 0;

    printf("Enter ID : ");
    scanf("%d", &id);

    for (i = 0; i < emp_count; i++)
    {
        if (employees[i].id == id)
        {
            printf("\nEmployee Found");
            printf("\nName : %s\n", employees[i].name);
            found = 1;
        }
    }

    if (!found)
        printf("Not Found!\n");
}

/* Update Employee */
void update_employee()
{
    int id, i;

    printf("Enter ID : ");
    scanf("%d", &id);
    getchar();

    for (i = 0; i < emp_count; i++)
    {
        if (employees[i].id == id)
        {
            printf("New Name : ");
            fgets(employees[i].name, MAX_NAME, stdin);
            employees[i].name[strcspn(employees[i].name, "\n")] = 0;

            save_data();
            printf("Updated!\n");
            return;
        }
    }

    printf("Employee Not Found!\n");
}

/* Delete Employee */
void delete_employee()
{
    int id, i, j;

    printf("Enter ID : ");
    scanf("%d", &id);

    for (i = 0; i < emp_count; i++)
    {
        if (employees[i].id == id)
        {
            for (j = i; j < emp_count - 1; j++)
                employees[j] = employees[j + 1];

            emp_count--;
            save_data();
            printf("Deleted!\n");
            return;
        }
    }

    printf("Employee Not Found!\n");
}

/* Main Menu */
void main_menu()
{
    int choice;

    while (1)
    {
        clear_screen();
        show_current_time();

        printf("\n===== EMPLOYEE MANAGEMENT =====\n");
        printf("1. Add Employee\n");
        printf("2. View Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Register User\n");
        printf("7. Exit\n");
        printf("Choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: add_employee(); break;
        case 2: view_employees(); break;
        case 3: search_employee(); break;
        case 4: update_employee(); break;
        case 5: delete_employee(); break;
        case 6: register_user(); break;
        case 7: save_data(); exit(0);
        default: printf("Invalid Choice!\n");
        }

        printf("\nPress Enter...");
        getchar();
        getchar();
    }
}

/* Main */
int main()
{
    load_data();
    login();
    return 0;
}
