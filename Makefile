# Cross-platform Makefile for Chetona single-file compiler

UNAME_S := $(shell uname -s 2>/dev/null || echo Windows)

ifeq ($(UNAME_S),Linux)
    EXE :=
    RM := rm -f
else ifeq ($(UNAME_S),Darwin)
    EXE :=
    RM := rm -f
else
    EXE := .exe
    RM := del /f
endif

CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -O2
SRC := main.cpp
TARGET := chetona$(EXE)

.PHONY: all clean rebuild

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
ifeq ($(EXE),.exe)
	@if exist $(TARGET) $(RM) $(TARGET)
else
	$(RM) $(TARGET)
endif

rebuild: clean all
