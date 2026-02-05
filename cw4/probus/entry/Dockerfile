FROM nginx:alpine

COPY nginx-prod.conf /etc/nginx/nginx-prod.conf
COPY nginx-dev.conf /etc/nginx/nginx-dev.conf
COPY set-mode.sh /usr/local/bin/set-mode

RUN chmod +x /usr/local/bin/set-mode

RUN rm -f /etc/nginx/conf.d/default.conf \
 && ln -s /etc/nginx/nginx-prod.conf /etc/nginx/conf.d/default.conf
