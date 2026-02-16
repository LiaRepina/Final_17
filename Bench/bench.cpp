#include <chrono>
#include <iostream>
#include <vector>
#include <locale>
#include <windows.h> 
#include "json.hpp"

int main() {
	//SetConsoleCP(1251);
	//SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	std::vector<lesson> testData(5000, { "С","101","Т","пн",600,700 });
	auto s = std::chrono::high_resolution_clock::now();
	int c = 0;
	for (size_t i = 0; i < testData.size(); ++i)
		for (size_t j = i + 1; j < testData.size(); ++j) {
			if (testData[i].day == testData[j].day && testData[i].room == testData[j].room) c++;
		}
	auto e = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> d = e - s;
	std::cout << "Benchmark (N = 5000): " << d.count() << " sec. Горлышко: вложенный цикл O(N^2)\n";
	return 0;
}