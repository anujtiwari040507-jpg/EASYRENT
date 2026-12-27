# Node 24 includes node:sqlite; C++17 build uses the supplied original OOP sources.
FROM node:24-bookworm-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ tar gzip \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY package.json ./
COPY scripts/ ./scripts/
COPY cpp/ ./cpp/
COPY web/ ./web/
COPY worker/ ./worker/
COPY drizzle/ ./drizzle/
RUN npm run build && npm run build:cpp

FROM node:24-bookworm-slim AS runtime
RUN apt-get update && apt-get install -y --no-install-recommends libstdc++6 libgcc-s1 \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /app/package.json ./
COPY --from=build /app/dist ./dist
COPY --from=build /app/drizzle ./drizzle
COPY --from=build /app/scripts ./scripts
COPY --from=build /app/cpp/bin ./cpp/bin
RUN mkdir -p /app/data && chown node:node /app/data
ENV NODE_ENV=production \
    PORT=10000 \
    EASYRENT_BIND_HOST=0.0.0.0 \
    EASYRENT_DB_PATH=/app/data/easyrent.sqlite
USER node
EXPOSE 10000
CMD ["node","scripts/start-cpp.mjs"]
