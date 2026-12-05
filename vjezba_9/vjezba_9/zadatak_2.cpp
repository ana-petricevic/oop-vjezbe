#include <iostream>

#include "spider.h"
#include "insect.h"
#include "bird.h"
#include "counter.h"

int main()
{
	Tarantula t;
	Cockroach c;
	Sparrow s;

	Counter counter;

	counter.add(t);
	counter.add(c);
	counter.add(s);

	std::cout << "ukupno nogu: " << counter.total_legs() << std::endl;

	return 0;
}