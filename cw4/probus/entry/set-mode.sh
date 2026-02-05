#!/bin/sh
set -e

MODE="$1"

if [ "$MODE" != "prod" ] && [ "$MODE" != "dev" ]; then
  echo "Usage: set-mode {prod|dev}"
  exit 1
fi

rm -f /etc/nginx/conf.d/default.conf

if [ "$MODE" = "prod" ]; then
  ln -s /etc/nginx/nginx-prod.conf /etc/nginx/conf.d/default.conf
else
  ln -s /etc/nginx/nginx-dev.conf /etc/nginx/conf.d/default.conf
fi

nginx -s reload
