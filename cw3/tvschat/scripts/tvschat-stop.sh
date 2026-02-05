#!/bin/bash

# 1. Definições de Variáveis (CORREÇÃO DO ERRO 1)
WEBAPP_SERVICE="tvswebapp"
NGINX_ENABLED="/etc/nginx/sites-enabled/tvschat"

# 2. Inicializar a flag de controlo (CORREÇÃO DO ERRO 2)
STOP_LLM=0

# Verificar argumentos
if [ "$1" = "-llm" ]; then
    STOP_LLM=1
    echo "Llama stopping."
else 
    echo "Stopping web app only."
fi

# 3. Meter nginx em modo privado
if [ -L "$NGINX_ENABLED" ]; then
    rm "$NGINX_ENABLED"
    echo "NGINX configuration removed (Private mode activated)."
    
    if systemctl is-active --quiet nginx; then
        systemctl reload nginx
        echo "NGINX reloaded."
    fi
else
    echo "NGINX was already in Private mode."
fi

# 4. Parar o serviço web app
if systemctl is-active --quiet "$WEBAPP_SERVICE"; then
    systemctl stop "$WEBAPP_SERVICE"
    echo "WebApp service ($WEBAPP_SERVICE) stopped."
else
    echo "WebApp service was already stopped."
fi

# 5. Parar o llm APENAS se a flag for 1
if [ "$STOP_LLM" -eq 1 ]; then
    if systemctl is-active --quiet ollama; then
        systemctl stop ollama
        echo "Ollama service stopped."
    else
        echo "Ollama service was already stopped."
    fi
fi