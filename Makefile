
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread
INCLUDES = -Iinclude

SERVER_SOURCE = src/server.cpp
CLIENT_SOURCE = src/client.cpp

all: server client

server: $(SERVER_SOURCE)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SERVER_SOURCE) -o server

client: $(CLIENT_SOURCE)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(CLIENT_SOURCE) -o client

clean:
	rm -f server client
