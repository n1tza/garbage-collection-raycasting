FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y \
        g++ \
        cmake \
        make \
        libmysqlcppconn-dev \
        libmysqlclient-dev \
        mysql-client \
        nano \
    && apt-get clean

WORKDIR /app
CMD ["bash"]