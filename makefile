# Makefile for Advanced Shell

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g

TARGET = shell
OBJS = shell.o builtins.o redirection.o pipeline.o signals.o autocomplete.o history.o utils.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

shell.o: shell.cpp builtins.h redirection.h pipeline.h signals.h autocomplete.h history.h utils.h
	$(CXX) $(CXXFLAGS) -c shell.cpp

builtins.o: builtins.cpp builtins.h utils.h
	$(CXX) $(CXXFLAGS) -c builtins.cpp

redirection.o: redirection.cpp redirection.h
	$(CXX) $(CXXFLAGS) -c redirection.cpp

pipeline.o: pipeline.cpp pipeline.h redirection.h utils.h
	$(CXX) $(CXXFLAGS) -c pipeline.cpp

signals.o: signals.cpp signals.h
	$(CXX) $(CXXFLAGS) -c signals.cpp

autocomplete.o: autocomplete.cpp autocomplete.h
	$(CXX) $(CXXFLAGS) -c autocomplete.cpp

history.o: history.cpp history.h
	$(CXX) $(CXXFLAGS) -c history.cpp

utils.o: utils.cpp utils.h
	$(CXX) $(CXXFLAGS) -c utils.cpp

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean