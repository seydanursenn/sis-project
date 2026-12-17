#!/usr/bin/env bash

set -euo pipefail

echo "================================"
echo " Student Information System"
echo " System Status"
echo "================================"

if ! docker info > /dev/null 2>&1; then
    echo "Error: Docker is not running." >&2
    exit 1
fi

echo
echo "=== Containers ==="
docker ps -a \
    --filter "name=^/sis-db$" \
    --filter "name=^/sis-app$"

echo
echo "=== Network ==="
docker network ls --filter "name=^sis-network$"

echo
echo "=== Persistent Volumes ==="
docker volume ls \
    --filter "name=^sis-data$" \
    --filter "name=^sis-logs$"

echo
echo "=== Application Image ==="
docker images sis-app:dev

echo
echo "=== Database Health ==="

if [[ "$(docker inspect -f '{{.State.Running}}' sis-db 2>/dev/null || true)" == "true" ]]; then
    if docker exec sis-db sh -c \
        'pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB"'; then
        echo "Database is ready."
    else
        echo "Database is not ready."
    fi
else
    echo "Database container is not running."
fi

echo
echo "Status check completed."