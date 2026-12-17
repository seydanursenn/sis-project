# Student Information System (SIS)

![CI](https://github.com/seydanursenn/sis-project/actions/workflows/ci.yml/badge.svg)

## Project Overview

I developed this Student Information System as my individual
System Programming term project at Fenerbahce University.

The application is a command-line system written in C++ that
allows users to manage student records stored in PostgreSQL.
Docker and Bash scripts are used to automate system management.

## Student Information

- Name: Seyda Nur Şen
- Student Number: 250304502
- Department: Computer Engineering
- Course: System Programming

## Features

- Add, list, search, update, and delete student records.
- Store student information in PostgreSQL.
- Validate student IDs, names, departments, and email addresses.
- Prevent duplicate student IDs and email addresses.
- Use parameterized SQL queries.
- Support database transactions and rollback.
- Record application events using a logging system.
- Preserve database records and logs using Docker volumes.
- Automate system management using Bash scripts.
- Run automated tests using CMake, CTest, and GitHub Actions.

## Technologies

| Technology | Purpose |
|---|---|
| C++17 | Application development |
| PostgreSQL | Database management |
| libpqxx | C++ database communication |
| CMake | Build configuration |
| CTest | Automated testing |
| Docker | Containerization |
| Bash | System automation |
| Git and GitHub | Version control |
| GitHub Actions | Continuous integration |
| ShellCheck | Bash script analysis |
| Docker Hub | Image distribution |

## System Architecture

The application uses two Docker containers connected through
a private Docker bridge network.

    User
      |
      v
    C++ CLI Application (sis-app)
      |
      | libpqxx / sis-network
      v
    PostgreSQL (sis-db)
      |
      v
    Persistent Database Volume (sis-data)

Application logs are stored in a separate volume called sis-logs.

## Project Structure

    sis-project/
    ├── .github/workflows/ci.yml
    ├── database/init.sql
    ├── docs/
    ├── include/
    ├── scripts/
    │   ├── start.sh
    │   ├── stop.sh
    │   ├── reset.sh
    │   ├── status.sh
    │   └── push.sh
    ├── src/
    ├── tests/
    ├── .dockerignore
    ├── .env.example
    ├── .gitignore
    ├── CMakeLists.txt
    ├── Dockerfile
    ├── INSTALL.md
    ├── MANUAL.md
    ├── LICENSE
    └── README.md

## Quick Start

Clone the repository:

    git clone https://github.com/seydanursenn/sis-project.git
    cd sis-project

Create the environment configuration:

    cp .env.example .env

Replace the example password in .env with a secure password
before starting the application.

Start the system:

    ./scripts/start.sh

Stop the system:

    ./scripts/stop.sh

## Management Scripts

| Script | Description |
|---|---|
| start.sh | Initializes and starts the system |
| stop.sh | Stops containers while preserving data |
| reset.sh | Removes containers and persistent volumes after confirmation |
| status.sh | Displays system resources and database health |
| push.sh | Publishes application images to Docker Hub |

## Testing and Continuous Integration

The project contains nine automated test groups:

1. Database connection
2. Student insertion
3. Student listing
4. Student search
5. Student update and transaction rollback
6. Student deletion
7. Input validation
8. Application logging
9. Database connection failure

The validation test includes 41 individual checks.

All nine test groups passed during local testing.
The GitHub Actions workflow also completed successfully.

The CI workflow automatically builds the application,
initializes a separate test database, runs CTest, checks
Bash scripts, and builds the Docker image.

## Docker Hub

The application image is publicly available at:

https://hub.docker.com/r/seydanursenn/sis-project-app

Available tags:

- v1.0
- latest

Pull the published image:

    docker pull seydanursenn/sis-project-app:v1.0

The image requires a configured PostgreSQL database to run.

## Documentation

- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)

## Development Workflow

I used feature branches, pull requests, self-reviews,
GitHub issues, and meaningful commits to organize development.

## References

- https://docs.docker.com/
- https://www.postgresql.org/docs/
- https://libpqxx.readthedocs.io/
- https://cmake.org/documentation/
- https://docs.github.com/en/actions
- https://www.shellcheck.net/

## License

This project is distributed under the MIT License.
See the LICENSE file for details.
