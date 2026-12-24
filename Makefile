CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = takip
SRCS = src/main.cpp src/TakipSistemi.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o src/*.o
