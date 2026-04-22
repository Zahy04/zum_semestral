# Název výsledného programu
TARGET = engines/montecarlo3.1.exe

# Kompilátor a příznaky
CXX = x86_64-w64-mingw32-g++
CXXFLAGS =  -O3 -std=c++20 -Wall -pedantic -Wshadow -static

# Seznam všech .cpp souborů
SRCS = main.cpp gtp.cpp

# Seznam objektových souborů (vytvoří se ze seznamu SRCS)
OBJS = $(SRCS:.cpp=.o)

# Hlavní pravidlo: sestavení výsledné binárky
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Pravidlo pro kompilaci .cpp na .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Smazání vygenerovaných souborů
clean:
	rm -f $(TARGET) $(OBJS)

# Phony cíle (nejsou to názvy souborů)
.PHONY: all clean