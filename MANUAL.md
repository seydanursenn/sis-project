# Student Information System - User Manual

## 1. Introduction

The Student Information System is an interactive command-line
application for managing student records.

## 2. Starting the Application

From the project directory, run:

    ./scripts/start.sh

The application displays a menu with the following options:

| Option | Operation |
|---|---|
| 1 | Add student |
| 2 | List students |
| 3 | Search student |
| 4 | Update student |
| 5 | Delete student |
| 0 | Exit |

## 3. Add a Student

Select option 1 and enter the requested information.

Example:

    Student ID: DEMO001
    Name: Ali
    Surname: Yilmaz
    Department: Computer Engineering
    Email: demo001@example.com

The application validates the information before saving it.

Duplicate student IDs and email addresses are rejected.

## 4. List Students

Select option 2.

The application displays the stored student records,
including their IDs, names, surnames, departments,
and email addresses.

Records are ordered by student ID.

## 5. Search for a Student

Select option 3 and enter the student ID.

Example:

    DEMO001

If the student exists, the application displays the record.
Otherwise, it displays a message indicating that the
student was not found.

## 6. Update a Student

Select option 4 and enter the existing student ID.

Enter the new name, surname, department, and email address.

The student ID remains unchanged.

If the update fails because of a database constraint,
the transaction is rolled back and the original record
is preserved.

## 7. Delete a Student

Select option 5 and enter the student ID.

Enter y or Y to confirm deletion.

Any other response cancels the operation.

## 8. Input Validation

| Field | Validation Rule |
|---|---|
| Student ID | 1-20 alphanumeric characters |
| Name | Valid supported letters, maximum 100 characters |
| Surname | Valid supported letters, maximum 100 characters |
| Department | Non-blank, maximum 150 characters |
| Email | Valid supported email format, maximum 255 characters |

Turkish letters are supported in names and surnames.

Names may contain single spaces, hyphens, and apostrophes
between groups of letters.

Email validation checks the supported address format.
It does not verify whether an email account exists.

## 9. Error Handling

The application handles common errors, including:

- Invalid menu selections
- Invalid student information
- Duplicate student IDs
- Duplicate email addresses
- Student records that do not exist
- Database connection failures
- Database operation failures

Database transactions help prevent incomplete changes.

## 10. Application Logs

The application records events using three log levels:

- INFO: Normal application events
- WARNING: Invalid input and other handled problems
- ERROR: Application or database errors

Logs are stored in the sis-logs Docker volume.

To inspect the log file:

    docker run --rm \
        -v sis-logs:/logs:ro \
        ubuntu:24.04 cat /logs/sis.log

## 11. System Management

Start the system:

    ./scripts/start.sh

Check system status:

    ./scripts/status.sh

Stop the system while preserving data:

    ./scripts/stop.sh

Reset the system and delete persistent data:

    ./scripts/reset.sh

Publish the application image as the authorized
Docker Hub repository owner:

    ./scripts/push.sh

## 12. Exit the Application

Select option 0 from the main menu.

The application closes, but the PostgreSQL container
remains available until stop.sh is executed.

## 13. Data Persistence

Student records are stored in the sis-data volume.
Application logs are stored in the sis-logs volume.

Normal shutdown preserves both volumes.

The reset script permanently removes both volumes
after explicit confirmation.

## 14. Example Demonstration

1. Start the application.
2. Add a sample student.
3. List all students.
4. Search for the sample student.
5. Update the student's information.
6. Attempt to add a duplicate student ID.
7. Delete the sample student.
8. Exit and stop the system.

This demonstration covers the main application features
and common error-handling behavior.
