#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <filesystem>
#include <chrono>
#include "Json.hpp"

class JsonGenerator {
private:
	std::vector<lesson> les;
	std::vector<std::string> courses;
	std::vector<std::string> rooms;
	std::vector<std::string> teachers;
	std::vector<std::string> days;
	int goodfiles;
	int badfiles;
public:
	JsonGenerator() {//База данных
		courses = { "Физика","Русский","Прога","Физра","ЭВМ","История","Английский"};
		rooms = { "101","102","103","201","202","203","301" };
		teachers = { "Петров","Иванов","Попова","Зоркова","Пупкин","ЛяляКолобок","Морозов"};
		days = { "Пн", "Вт","Ср","Чт","Пт","Сб"};
		goodfiles = 0;
		badfiles = 0;
		srand(time(NULL));
		for (int i = 0; i < 100; i++) {//Рандом заполнение
			lesson l;
			l.course = courses[rand() % courses.size()];
			l.room = rooms[rand() % rooms.size()];
			l.teacher = teachers[rand() % teachers.size()];
			l.day = days[rand() % days.size()];
			l.start = 8 + (rand()%11);
			l.end = l.start + 1 + (rand() % 3);
			les.push_back(l);
		}
	}
	lesson getRandomLesson() {//Рандом урок из базы
		return les[rand() % les.size()];
	}
	void saveJson(lesson les, std::string filename, bool corrupt = false) {
		std::ofstream file(filename);
		if (!file.is_open()) {
			std::cout << "ОШИБКА открытия файла\n";
			return;
		}
		std::string json = "{\n";
		json += "  \"course\": \"" + les.course + "\",\n";
		json += "  \"room\": \"" + les.room + "\",\n";
		json += "  \"teacher\": \"" + les.teacher + "\",\n";
		json += "  \"day\": \"" + les.day + "\",\n";
		json += "  \"start\": " + std::to_string(les.start) + ",\n";
		json += "  \"end\": " + std::to_string(les.end) + "\n";
		json += "}";

		if (corrupt) {
			int r = rand() % 3;
			if (r == 0)json = "";//Пустой
			else if (r == 1)json = "{broken}";//Не json
			else json = json.substr(0, 30);//Обрезанный
		}
		file << json;
		file.close();
	}
	bool jsonGood(std::string filename) {
		std::ifstream file(filename);
		if (!file.is_open())return false;
		std::string content;
		char c;
		while (file.get(c)) content += c;
		file.close();

		if (content.empty())return false;
		if (content.length() < 20) return false;
		if (content[0] != '{')return false;
		if (content[content.length() - 1] != '}') return false;

		if (content.find("course") == -1) return false;
		if (content.find("room") == -1) return false;
		if (content.find("teacher") == -1) return false;
		if (content.find("day") == -1) return false;
		if (content.find("start") == -1) return false;
		if (content.find("end") == -1) return false;

		return true;
	}
	void GenFile(int count,std::string folder = "Data") {
		std::filesystem::create_directories(folder);
		goodfiles = 0;
		badfiles = 0;
		for (int i = 0; i < count; i++) {
			std::string filename = folder + "/lesson_" + std::to_string(i) + ".json";
			lesson les = getRandomLesson();
			bool corrupt = (i % 5 == 0);//Каждый 5й битый
			saveJson(les, filename, corrupt);
			if (jsonGood(filename)) goodfiles++;
			else {
				badfiles++;
			}
		}
	}
	void Result() {
		std::cout << "\n========== РЕЗУЛЬТАТ ==========\n";
		std::cout << "   Хороших: " << goodfiles << "\n";
		std::cout << "   Битых:   " << badfiles << "\n";
		std::cout << "   Всего:   " << goodfiles + badfiles << "\n";
		std::cout << "================================\n";
	}
};

int main() {
	setlocale(LC_ALL, "Russian");
	JsonGenerator gen;
	auto s = std::chrono::high_resolution_clock::now();
	gen.GenFile(20, "Data");
	gen.Result();
	auto e = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> d = e - s;
	std::cout << "Время работы: " << d.count() << ".sec\n";
	return 0;
}