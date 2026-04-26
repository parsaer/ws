CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Werror
TARGET = chat_server
SRCDIR = src
SOURCES = $(SRCDIR)/main.cpp $(SRCDIR)/server.cpp $(SRCDIR)/handler.cpp
HEADERS = $(SRCDIR)/server.hpp $(SRCDIR)/client.hpp $(SRCDIR)/handler.hpp $(SRCDIR)/utils.hpp

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

.PHONY: run clean
run: $(TARGET)
	./$(TARGET)
clean:
	rm -f $(TARGET)