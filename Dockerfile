FROM ubuntu:24.04

WORKDIR /app

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

COPY . .

RUN mkdir build && \
    cd build && \
    cmake -DBUILD_GUI=OFF .. && \
    cmake --build .

WORKDIR /app/build

CMD ["./cli/storage-scheduler"]