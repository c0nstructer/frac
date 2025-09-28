# Makefile
CXX = g++
ISPC = ispc
CXXFLAGS = -std=c++17 -O3 -Wall
ISPCFLAGS = --arch=aarch64 --target=neon-i32x8 #change accordingly to custom arch

TARGET = newton_fractal
ISPC_OBJ = newton_fractal.o
NEWTON_IMAGES = newton_z*

all: $(TARGET)

newton_fractal.o: newton_fractal.ispc
	$(ISPC) $(ISPCFLAGS) newton_fractal.ispc -o newton_fractal.o

$(TARGET): main.cpp newton_fractal.o newton_fractal_ispc.h
	$(CXX) $(CXXFLAGS) main.cpp newton_fractal.o -o $(TARGET)

clean:
	rm -f $(TARGET) $(ISPC_OBJ) $(NEWTON_IMAGES) 

.PHONY: all clean
