# Makefile para compilar el chat multiusuario

all: server client

server: tcp-server.cpp
	g++ tcp-server.cpp -o server -lboost_system -pthread

client: tcp-client.cpp
	g++ tcp-client.cpp -o client -lboost_system -pthread

clean:
	rm -f server client