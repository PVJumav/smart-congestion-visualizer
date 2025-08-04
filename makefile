CXX = g++
CXXFLAGS = -IC:/NpcapSDK/Include
LDFLAGS = -LC:/NpcapSDK/Lib/x64 -lwpcap

TARGET = congestion
SRC = congestion.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)
