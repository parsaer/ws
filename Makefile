CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Werror
TARGET = echo_server
SOURCE = echo.cpp

$(TARGET): $(SOURCE) 
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

.PHONY: run clean

run: $(TARGET)
	./$(TARGET)

clean: 
	rm -f $(TARGET)