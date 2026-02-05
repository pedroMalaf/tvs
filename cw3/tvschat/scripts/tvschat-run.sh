#!/bin/bash

# Define o modo (default: private se não for passado argumento)
MODE=${1:-"private"}

NGINX_ENABLED="/etc/nginx/sites-enabled"
NGINX_AVAILABLE="/etc/nginx/sites-available"
LINK_NAME="tvschat"

# Garante que as apps estão a correr antes de expor
systemctl start tvswebapp
systemctl start ollama

echo "Configuring mode: $MODE"

case "$MODE" in 
    private)
        # Modo Privado: Remove o link simbólico para cortar o acesso externo
        rm -f "$NGINX_ENABLED/$LINK_NAME"
        echo "Private mode active (NGINX link removed)."
    ;;

    dev)
        # Modo Dev: Cria link simbólico para tvschat-dev
        # ln -sf: Cria link Simbólico (-s) e Força (-f) a substituição se já existir
        ln -sf "$NGINX_AVAILABLE/tvschat-dev" "$NGINX_ENABLED/$LINK_NAME"
        echo "Dev mode active (Link created for tvschat-dev)."
    ;;
    
    prod)
        # Modo Prod: Cria link simbólico para tvschat-prod
        ln -sf "$NGINX_AVAILABLE/tvschat-prod" "$NGINX_ENABLED/$LINK_NAME"
        echo "Prod mode active (Link created for tvschat-prod)."
    ;;

    *)
        echo "Error: Unknown mode '$MODE'. Use 'private', 'dev', or 'prod'."
        exit 1
    ;;
esac

# Recarregar o NGINX para aplicar as alterações
echo "Applying changes to NGINX..."
if systemctl is-active --quiet nginx; then
    systemctl reload nginx
    echo "NGINX reloaded."
else
    systemctl start nginx
    echo "NGINX started."
fi