#!/bin/bash
# install-all.sh - Configura a solução TVS Chat, incluindo binários C, systemd, e permissões.

# O diretório atual (raiz do repositório)
filename=$(pwd)

DEST_DIR="/opt/isel/tvs"
BIN_DIR="$DEST_DIR/bin"
SOCKET_RUN_DIR="/run/isel/tvschat"

## 1. Configuração Inicial e Criação de Diretórios

# Verifica e cria o grupo tvsgrp
if ! getent group tvsgrp > /dev/null; then
  groupadd tvsgrp
fi

# Verifica e adiciona o utilizador isel ao grupo tvsgrp (assumindo que o utilizador isel já existe)
if id "isel" &>/dev/null; then
  usermod -aG tvsgrp isel
fi

# Cria as diretorias de destino
mkdir -p "$DEST_DIR/webapp"
mkdir -p "$DEST_DIR/nginx"
mkdir -p "$BIN_DIR"
mkdir -p "$SOCKET_RUN_DIR" # Diretório necessário para o Unix Domain Socket

## 2. Compilação dos Binários C (CRÍTICO)

echo "--- Compiling C binaries ---"

# Caminho Corrigido para tvschat.c (Cliente): cw3/tvschat/manager/client/src/
gcc -Wall "$filename/tvschat/manager/client/src/tvschat.c" -o "$BIN_DIR/tvschat"
if [ $? -ne 0 ]; then 
  echo "ERROR: tvschat.c compilation failed. Check path."
  exit 1
fi

# Caminho Corrigido para tvschatd.c (Daemon): cw3/tvschat/manager/daemon/src/
gcc -Wall "$filename/tvschat/manager/daemon/src/tvschatd.c" -o "$BIN_DIR/tvschatd"
if [ $? -ne 0 ]; then 
  echo "ERROR: tvschatd.c compilation failed. Check path."
  exit 1
fi

## 3. Setup da Webapp (Node.js)

echo "Installing needed dependencies..." 
cd "$filename/tvschat/webapp" || exit
npm install
# Copiar tudo (incluindo node_modules) para o destino
cp -r . "$DEST_DIR/tvschat/webapp"
cd "$filename" # Voltar ao diretório raiz

## 4. Cópia de Ficheiros de Configuração e Scripts

echo "Setting up systemd and NGINX files..."
# NGINX
cp "$filename/nginx/tvschat-dev" /etc/nginx/sites-available/
cp "$filename/nginx/tvschat-prod" /etc/nginx/sites-available/

# Systemd Units
cp "$filename/systemd/tvswebapp.service" /etc/systemd/system/
cp "$filename/systemd/tvschatd.service" /etc/systemd/system/
cp "$filename/systemd/tvschatd.socket" /etc/systemd/system/ # CRÍTICO: Cópia do socket

# Scripts Bash
echo "Copying scripts"
cp "$filename/tvschat/scripts/tvschat-run.sh" "$BIN_DIR/"
cp "$filename/tvschat/scripts/tvschat-stop.sh" "$BIN_DIR/"
cp "$filename/tvschat/scripts/tvschat-status.sh" "$BIN_DIR/"

## 5. Definição de Permissões (SEGURANÇA CRÍTICA)

echo "--- Setting secure permissions ---"

# 1. Binário Cliente (tvschat): Acessível apenas a root e membros de tvsgrp.
chown root:tvsgrp "$BIN_DIR/tvschat"
chmod 750 "$BIN_DIR/tvschat" # rwxr-x---

# 2. Binário Daemon (tvschatd): Executado pelo systemd como root.
chown root:root "$BIN_DIR/tvschatd"
chmod 755 "$BIN_DIR/tvschatd" # rwxr-xr-x

# 3. Scripts Bash: Executáveis por isel/tvsgrp.
chown isel:tvsgrp "$BIN_DIR/"*.sh
chmod 770 "$BIN_DIR/"*.sh

# 4. Diretório do Socket em /run: Permite ao tvsgrp escrever/aceder.
chown root:tvsgrp "$SOCKET_RUN_DIR"
chmod 770 "$SOCKET_RUN_DIR"

## 6. Ativação do Systemd

echo "--- Activating systemd services ---"
# Dar reload ao systemd para reconhecer os novos ficheiros
systemctl daemon-reload

# Habilitar e iniciar o socket (isto é o ponto de entrada da arquitetura)
systemctl enable tvschatd.socket
systemctl start tvschatd.socket

# Habilitar o serviço da web app (se for para correr sempre)
systemctl enable tvswebapp.service

echo "--- Creating system-wide symlinks ---"

ln -sf "$BIN_DIR/tvschat" /usr/local/bin/tvschat

echo "Installation and setup completed. The tvschatd.socket is running."