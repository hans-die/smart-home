CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 -I include/

SRCS = src/testing.cpp src/devices.cpp src/dominio.cpp src/factory.cpp src/escena.cpp src/ControlHub.cpp
TARGET = tp1

.PHONY: run clean

tp1:
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

run: tp1
	./$(TARGET)

clean:
	rm -f $(TARGET)