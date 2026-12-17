#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

DB_VOLUME="sis-data"
LOG_VOLUME="sis-logs"

echo "WARNING: This operation will delete all student data and logs."
echo "This action cannot be undone."

read -r -p "Type RESET to confirm: " confirmation

if [[ "$confirmation" != "RESET" ]]; then
    echo "Reset cancelled."
    exit 0
fi

"$SCRIPT_DIR/stop.sh"

for volume in "$DB_VOLUME" "$LOG_VOLUME"; do
    if docker volume inspect "$volume" > /dev/null 2>&1; then
        docker volume rm "$volume"
        echo "$volume removed."
    else
        echo "$volume does not exist."
    fi
done

echo "System reset successfully."
echo "Run scripts/start.sh to initialize the system again."