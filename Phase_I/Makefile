# Makefile for Phase I Prototype
# Student : Devansh Bindal
# SAP ID  : 590026005
# Course  : CSEG3053 - DAA

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -O2
TARGET = phase1_core
SRC = src/phase1_core.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
