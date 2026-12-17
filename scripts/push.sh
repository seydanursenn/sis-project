#!/usr/bin/env bash

set -euo pipefail

APP_IMAGE="sis-app:dev"
DOCKER_REPOSITORY="seydanursenn/sis-project-app"
VERSION="v1.0"

echo "Preparing application image for Docker Hub..."

if ! docker info > /dev/null 2>&1; then
    echo "Error: Docker is not running." >&2
    exit 1
fi

if ! docker image inspect "$APP_IMAGE" > /dev/null 2>&1; then
    echo "Error: Application image not found." >&2
    echo "Run scripts/start.sh to build the image first."
    exit 1
fi

echo "Tagging application image..."

docker tag "$APP_IMAGE" "$DOCKER_REPOSITORY:$VERSION"
docker tag "$APP_IMAGE" "$DOCKER_REPOSITORY:latest"

echo "Pushing version $VERSION..."
docker push "$DOCKER_REPOSITORY:$VERSION"

echo "Pushing latest version..."
docker push "$DOCKER_REPOSITORY:latest"

echo "Application image published successfully."
echo "Docker Hub repository:"
echo "https://hub.docker.com/r/$DOCKER_REPOSITORY"