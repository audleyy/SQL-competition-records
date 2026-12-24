CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -fPIC
CXXFLAGS += $(shell pkg-config --cflags Qt6Widgets Qt6Sql)

LIBS = $(shell pkg-config --libs Qt6Widgets Qt6Sql)

QT_BIN = $(shell pkg-config --variable=libexecdir Qt6Core)

TARGET = ctf-manager

all: cpp go

cpp: $(TARGET)

go:
	cd Go && go build -buildvcs=false -o ../ctf-go .

$(TARGET): main.cpp mainwindow.cpp mainwindow.h ui_mainwindow.h
	$(CXX) $(CXXFLAGS) main.cpp mainwindow.cpp -o $(TARGET) $(LIBS)

ui_mainwindow.h: mainwindow.ui
	$(QT_BIN)/uic mainwindow.ui -o ui_mainwindow.h

clean:
	rm -f $(TARGET) ctf-go ui_mainwindow.h

.PHONY: all cpp go clean
