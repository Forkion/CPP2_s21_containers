#Dockerfile
FROM ubuntu:20.04

RUN apt-get update && apt-get install -y --no-install-recommends \
        g++ \
        make \
        build-essential \
        libgtest-dev \
        valgrind \
        clang-format \
        lcov \
        check && \
        apt-get clean && \
        rm -rf /var/lib/apt/lists/* && \
        mkdir -p /app

WORKDIR /app

HEALTHCHECK NONE
