# Installation Guide

## 1. System Requirements

- Linux or Windows with WSL2
- Docker Engine or Docker Desktop
- Git
- Bash
- Internet connection for the initial image download

The project was developed using Windows, WSL Ubuntu,
and Docker Desktop.

The application Docker image uses Ubuntu 24.04
to provide a compatible C++ and libpqxx environment.

## 2. Download the Project

    git clone https://github.com/seydanursenn/sis-project.git
    cd sis-project

## 3. Verify Docker

Start Docker Desktop if necessary.

    docker --version
    docker info

Docker must be running before executing the management scripts.

## 4. Configure the Environment

    cp .env.example .env
    nano .env

The configuration contains:

    POSTGRES_DB=sis_db
    POSTGRES_USER=sis_user
    POSTGRES_PASSWORD=your_password_here

Replace the example password with a secure password.

The .env file contains local configuration and must not
be committed to GitHub.

## 5. Start the Application

    ./scripts/start.sh

The startup script automatically:

1. Checks Docker and the environment configuration.
2. Creates the Docker network and persistent volumes.
3. Starts the PostgreSQL container.
4. Waits for PostgreSQL to become ready.
5. Initializes the database schema.
6. Builds the application image.
7. Starts the interactive CLI application.

No Docker Compose configuration is required.

## 6. Verify the Installation

The application should display its main menu.

Select option 2 to list student records.

To inspect system resources from another terminal:

    ./scripts/status.sh

## 7. Stop the System

Exit the application using option 0.

Then run:

    ./scripts/stop.sh

Student records and logs are preserved.

## 8. Reset the System

    ./scripts/reset.sh

Type RESET only if you intend to permanently delete
all student records and application logs.

Start the system again to initialize a fresh database.

## 9. Published Docker Image

The application image can also be downloaded from Docker Hub:

    docker pull seydanursenn/sis-project-app:v1.0

The published image contains the application and its runtime
dependencies. A PostgreSQL database and connection environment
variables are still required.

The recommended complete installation method is start.sh.

## 10. Troubleshooting

### Docker is not running

Start Docker Desktop and verify Docker availability.

    docker info

### Environment file not found

    cp .env.example .env

Configure the database password before restarting.

### Permission denied

Ensure that the management scripts are executable.

    chmod +x scripts/*.sh

### Database connection failure

Check the system status:

    ./scripts/status.sh

Inspect PostgreSQL logs:

    docker logs sis-db

Verify the environment configuration and database readiness.

Changing the password in .env does not automatically change
the password stored in an existing PostgreSQL volume.

### Interactive keyboard input problems

If the application does not accept keyboard input inside
the VS Code terminal, try running start.sh directly
from the Ubuntu terminal.

### Insufficient disk space

Check available disk space and Docker storage usage:

    df -h
    docker system df

Do not remove persistent database volumes unless you intend
to delete their contents.
