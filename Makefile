all:
	g++ main.cpp -o pong -lsfml-graphics -lsfml-window -lsfml-system

run:
	./pong