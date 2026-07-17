FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt update && apt install -y \
    build-essential \
    gcc \
    make \
    perl \
    qemu-system-x86 \
    qemu-utils

WORKDIR /xv6

COPY . .

RUN chmod +x *.pl || true

CMD ["/bin/bash"]