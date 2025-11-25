CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Object files
OBJS = Regra.o Grammar.o AutomatoGramatica.o LR0.o SLR.o Utils.o SLRParser.o SymbolTable.o main.o

# Executable name
TARGET = parser

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile source files to object files
Regra.o: Regra.cpp Regra.h
	$(CXX) $(CXXFLAGS) -c Regra.cpp

Grammar.o: Grammar.cpp Grammar.h Regra.h
	$(CXX) $(CXXFLAGS) -c Grammar.cpp

AutomatoGramatica.o: AutomatoGramatica.cpp AutomatoGramatica.h Grammar.h Regra.h
	$(CXX) $(CXXFLAGS) -c AutomatoGramatica.cpp

LR0.o: LR0.cpp LR0.h Grammar.h AutomatoGramatica.h
	$(CXX) $(CXXFLAGS) -c LR0.cpp

SLR.o: SLR.cpp SLR.h Grammar.h AutomatoGramatica.h
	$(CXX) $(CXXFLAGS) -c SLR.cpp

Utils.o: Utils.cpp Utils.h
	$(CXX) $(CXXFLAGS) -c Utils.cpp

SLRParser.o: SLRParser.cpp SLRParser.h
	$(CXX) $(CXXFLAGS) -c SLRParser.cpp

SymbolTable.o: SymbolTable.cpp SymbolTable.h
	$(CXX) $(CXXFLAGS) -c SymbolTable.cpp

main.o: main.cpp Tests.cpp Grammar.h AutomatoGramatica.h LR0.h Utils.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Phony targets
.PHONY: all clean run