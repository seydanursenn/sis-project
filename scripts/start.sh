#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

NETWORK="sis-network"
DB_VOLUME="sis-data"
LOG_VOLUME="sis-logs"
DB_CONTAINER="sis-db"
APP_CONTAINER="sis-app"
APP_IMAGE="sis-app:dev"
APP_STARTED=false
cleanup() {
    local exit_code=$?

    if [[ "$exit_code" -ne 0 ]]; then
        echo "Error: System startup failed." >&2

        if [[ "$APP_STARTED" == "true" ]]; then
    docker rm -f "$APP_CONTAINER" > /dev/null 2>&1 || true
fi

        echo "Database and persistent volumes were preserved." >&2
    fi
}

trap cleanup EXIT

echo "Starting Student Information System..."

if ! docker info > /dev/null 2>&1; then
    echo "Error: Docker is not running." >&2
    exit 1
fi

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    echo "Create it using .env.example." >&2
    exit 1
fi

if ! docker network inspect "$NETWORK" > /dev/null 2>&1; then
    docker network create "$NETWORK"
fi

docker volume create "$DB_VOLUME" > /dev/null
docker volume create "$LOG_VOLUME" > /dev/null

echo "Docker network and volumes are ready."
if docker container inspect "$DB_CONTAINER" > /dev/null 2>&1; then
    if [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
        docker start "$DB_CONTAINER"
    fi
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK" \
        --env-file .env \
        -v "$DB_VOLUME:/var/lib/postgresql" \
        postgres:latest
fi

echo "Waiting for PostgreSQL..."

for ((attempt=1; attempt<=30; attempt++)); do
    if docker exec "$DB_CONTAINER" sh -c \
        'pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB"' \
        > /dev/null 2>&1; then
        break
    fi

    if [[ "$attempt" -eq 30 ]]; then
        echo "Error: PostgreSQL is not ready." >&2
        exit 1
    fi

    sleep 2
done

echo "PostgreSQL is ready."
echo "Initializing database schema..."

docker exec -i "$DB_CONTAINER" sh -c \
    'psql -v ON_ERROR_STOP=1 -U "$POSTGRES_USER" -d "$POSTGRES_DB"' \
    < database/init.sql

echo "Database schema is ready."

echo "Building application image..."

docker build -t "$APP_IMAGE" .

echo "Application image is ready."
echo "Starting application container..."

if docker container inspect "$APP_CONTAINER" > /dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" > /dev/null
fi
APP_STARTED=true
docker run --rm -it \
    --name "$APP_CONTAINER" \
    --network "$NETWORK" \
    --env-file .env \
    -v "$LOG_VOLUME:/app/logs" \
    "$APP_IMAGE" \
    sh -c '
        export PGHOST=sis-db
        export PGPORT=5432
        export PGDATABASE="$POSTGRES_DB"
        export PGUSER="$POSTGRES_USER"
        export PGPASSWORD="$POSTGRES_PASSWORD"
        export PGCONNECT_TIMEOUT=5
        exec /usr/local/bin/sis
    '

echo "Application closed."
