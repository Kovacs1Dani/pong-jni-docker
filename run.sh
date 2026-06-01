#!/bin/bash

echo "Starting Docker Build & Run Pipeline..."

LINUX_JAVA_HOME=$(dirname $(dirname $(readlink -f $(which javac))))
echo "Found Java at: $LINUX_JAVA_HOME"

echo "Compiling C Engine to Linux .so library..."
gcc -shared -fPIC -O3 \
    -I"$LINUX_JAVA_HOME/include" \
    -I"$LINUX_JAVA_HOME/include/linux" \
    src/main/c/pong_engine.c src/main/c/PongJNI.c \
    -o src/main/c/libpongengine.so


echo "Starting Frontend Web Server on port 3000..."
cd src/main/resources/web
python3 -m http.server 3000 &
cd ../../../../


echo "Compiling and Starting Java Server..."
mvn clean compile && MAVEN_OPTS="-Djava.library.path=src/main/c" mvn exec:java -Dexec.mainClass="PongServer"
