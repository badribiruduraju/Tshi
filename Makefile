CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

app: src/main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)