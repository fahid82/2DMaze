# Makefile for Maze OpenGL Project (macOS version)
TARGET = maze_opengl
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# For macOS, use the frameworks
LIBS = -framework GLUT -framework OpenGL

all: $(TARGET)

$(TARGET): maze_opengl.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) maze_opengl.o $(LIBS)

maze_opengl.o: maze_opengl.cpp
	$(CXX) $(CXXFLAGS) -c maze_opengl.cpp

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
