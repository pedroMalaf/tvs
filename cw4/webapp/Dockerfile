FROM node:alpine

WORKDIR /home/node/chat

ENV NODE_PORT=54312

# Copy only files that exist INSIDE the build context
COPY package.json .
RUN npm install

# Copy the rest of the app (tvschat.js, etc.)
COPY . .

USER node

EXPOSE 54312
CMD ["node", "tvschat.js"]
