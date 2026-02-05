#!/bin/sh
set -e

# Roda Ollama apenas dentro do container
/bin/ollama serve &
pid=$!
sleep 5

# Checa e instala o modelo se necessário
if ! /bin/ollama list | grep -q "smollm2:135m"; then
    /bin/ollama pull smollm2:135m
fi

wait $pid
