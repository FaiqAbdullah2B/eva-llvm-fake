FROM ubuntu:22.04

# Prevent interactive prompts during installation
ENV DEBIAN_FRONTEND=noninteractive

# Install dependencies once and bake them into the image
RUN apt update && apt install -y \
    build-essential \
    cmake \
    llvm-14-dev \
    clang-14 \
    && rm -rf /var/lib/apt/lists/*
