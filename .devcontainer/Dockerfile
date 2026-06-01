FROM osrf/ros:jazzy-desktop

ENV DEBIAN_FRONTEND=noninteractive

# Install core build tools, ORB-SLAM2 dependencies, and VS Code server requirements
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    wget \
    curl \
    python3-pip \
    libopencv-dev \
    libglew-dev \
    libgl1-mesa-dev \
    libx11-dev \
    && rm -rf /var/lib/apt/lists/*

# Install PyTorch (CUDA 12.1 for better compatibility with Ubuntu 24.04) and depth estimation dependencies
RUN pip3 install --break-system-packages torch torchvision --index-url https://download.pytorch.org/whl/cu121 \
    && pip3 install --break-system-packages transformers accelerate huggingface_hub scipy
