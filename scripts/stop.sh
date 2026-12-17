#!/usr/bin/env bash

set -euo pipefail

NETWORK="sis-network"
APP_CONTAINER="sis-app"
DB_CONTAINER="sis-db"

echo "Stopping Student Information System..."

if ! docker info > /dev/null 2>&1; then
    echo "Error: Docker is not running." >&2
    exit 1
fi

for container in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if docker container inspect "$container" > /dev/null 2>&1; then
        docker stop "$container" > /dev/null

        if docker container inspect "$container" > /dev/null 2>&1; then
            docker rm "$container" > /dev/null
        fi

        echo "$container stopped and removed."
    else
        echo "$container does not exist."
    fi
done

if docker network inspect "$NETWORK" > /dev/null 2>&1; then
    docker network rm "$NETWORK" > /dev/null
    echo "Docker network removed."
fi

echo "System stopped successfully."
echo "Database and log volumes were preserved."