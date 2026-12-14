FROM gcc:14-bookworm AS build
WORKDIR /app
COPY main.cpp .
RUN g++ -std=c++17 -O2 main.cpp -o pokemon
FROM gcc:14-bookworm
WORKDIR /app
COPY --from=build /app/pokemon .
ENV PORT=8080 PUBLIC_BIND=1
EXPOSE 8080
CMD ["./pokemon"]
