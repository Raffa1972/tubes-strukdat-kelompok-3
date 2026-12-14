FROM gcc:14-bookworm AS build
WORKDIR /app
COPY main.cpp .
RUN g++ -std=c++17 -O2 main.cpp -o pokemon

FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y libstdc++6 && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /app/pokemon .
ENV PORT=8080
EXPOSE 8080
CMD ["./pokemon"]

