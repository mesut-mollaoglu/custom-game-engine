CXX=g++
CC=gcc

INCLUDES = -Iinclude/external

LINKER_FLAGS = -lglfw3dll -lassimp -lopengl32 -lgdi -lmingw

COMPILER_FLAGS = -Wall -Wextra -std=c++17 -Wno-unused-parameters

LIB_FILES = -Llib

SOURCE_FILES = src/glad.c \
	src/stb_image.c \
	src/stb_truetype.c \
	example.cpp

all:
	$(CXX) $(SOURCE_FILES) $(INCLUDES) $(LIB_FILES) $(COMPILER_FLAGS) -o main $(LINKER_FLAGS)