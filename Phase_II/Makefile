# Makefile for Phase II Digital Library Product & Workbench
# Student : Aryan Kumar Maurya
# SAP ID  : 590022160
# Course  : CSEG3053 - DAA

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -O2
TARGET = digital_library_system
SRCS = src/main.c src/catalog.c src/recommend.c src/search.c src/routing.c src/workbench.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o recommendation_report.csv recommendation_report.json

.PHONY: all clean
