FROM gcc:11-bullseye

# Install basic dev tools
RUN apt-get update && apt-get install -y \
    make \
    vim \
    nano \
    less \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /workspace

# Copy project files
COPY . /workspace/

# Default to bash shell for development
CMD ["/bin/bash"]