#!/bin/sh
MODE="$1"

if [ "$MODE" != "prod" ] && [ "$MODE" != "dev" ]; then
  echo "Usage: tvschat-set-mode.sh {prod|dev}"
  exit 1
fi

NETWORK="tvschat-probus_llmnet"
CONTAINER="entry"

if [ "$MODE" = "dev" ]; then
  docker network connect $NETWORK $CONTAINER || true
else
  docker network disconnect $NETWORK $CONTAINER || true
fi

docker compose exec entry set-mode "$MODE"
