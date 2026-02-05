# cw4/probus/llm/Dockerfile
FROM ollama/ollama:latest

# Copia o script de start customizado
COPY ollama-entrypoint.sh /usr/local/bin/ollama-entrypoint.sh
RUN chmod +x /usr/local/bin/ollama-entrypoint.sh

# Substitui o entrypoint
ENTRYPOINT ["/usr/local/bin/ollama-entrypoint.sh"]
