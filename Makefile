compile:./main.cpp
	g++ -c ./main.cpp -g
	g++ main.o -o app -lsfml-graphics -lsfml-window -lsfml-system

run:
	./app
