FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    openjdk-21-jdk \
    gcc \
    maven \
    python3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app 

COPY pom.xml .
COPY src ./src 
COPY run.sh .

RUN chmod +x run.sh

EXPOSE 8080 3000

CMD ["./run.sh"]
