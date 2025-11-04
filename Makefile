all: lab10

lab10: lab10.cpp
	g++ -o lab10 lab10.cpp

clean:
	rm -f lab10