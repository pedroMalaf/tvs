#!/bin/bash

LINK_PATH="/etc/nginx/sites-enabled/tvschat"

if systemctl is-active --quiet nginx; then
    NGINX_STATE="Active"
else
    NGINX_STATE="Inactive"
fi

MODE="Private (App and Ollama not exposed)"

# Se o link simbólico existir, então o NGINX está em modo dev ou prod, caso contrário está em modo privado
if [ -L "$LINK_PATH" ]; then
    TARGET=$(readlink -f "$LINK_PATH")
    if [[ "$TARGET" == *"dev"* ]]; then
        MODE="Development (App + Ollama exposed)"
    elif [[ "$TARGET" == *"prod"* ]]; then
        MODE="Production (App only exposed)"
    fi
fi

echo "NGINX: $NGINX_STATE (Mode: $MODE)"

# verificar o estado do serviço web app
if systemctl is-active --quiet tvswebapp; then
    APP_STATUS="Running"
else
    APP_STATUS="Stopped"
fi

echo -e "Web App: $APP_STATUS"

# verificar o estado do serviço ollama
if systemctl is-active --quiet ollama; then
    OLLAMA_STATUS="Running"
else
    OLLAMA_STATUS="Stopped"
fi

echo -e "Ollama: $OLLAMA_STATUS"