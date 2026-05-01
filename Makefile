# Define the C++ compiler and flags
CXX = g++
CXXFLAGS = -std=c++17

# Define your source files and output name
SRCS = main.cpp chatbot.cpp
TARGET = chatbot.exe

all: embeddings build

embeddings:
	python embedder.py

build:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: all
	.\$(TARGET)

# ---------------------------------------------------------
# 'clean' deletes the executable and math files to start fresh
clean:
	del /Q $(TARGET) *_embeddings.txt