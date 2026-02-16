#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <windows.h> 
#include "json.hpp"

extern void Generator(const std::string& filename);
extern std::string findVal(const std::string& line, const std::string& key);
void printCMD() {
	std::cout << "\nКоманды:\n"
		<< "1. Помощь\n"
		<< "2. Загрузить\n"
		<< "3. Вывести расписание\n"
		<< "4. Поиск конфликтов\n"
		<< "5. Выход\n";
}
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	std::vector<lesson> db;
	int cmd;
	std::cout << "=== Меню ===\n";
	printCMD();
	while (true) {
		std::cout << ">";
		std::cin >> cmd;

		if (cmd == 1) {
			std::cout << "Загрузить - добавление уроков в расписание\n"
				<< "Вывести расписание - выводятся все данные об уроках\n"
				<< "Поиск конфликтов - находит пересчения уроков в расписании\n"
				<< "Выход - выходит из приложения\n";
		}
		else if (cmd == 2) {
			Generator("data.json");
			std::ifstream f("data.json");
			if (!f.is_open()) {
				std::cout << "ОШИБКА: Не удалось открыть файл data.json\n";
				continue;
			}
			std::string line;
			db.clear();
			while (std::getline(f, line)) {
				if (line.find("course") != std::string::npos) {
					lesson l;
					l.course = findVal(line, "course");
					l.room = findVal(line, "room");
					l.teacher = findVal(line, "teacher");
					l.day = findVal(line, "day");
					l.start = timeToMin(findVal(line, "start"));
					l.end = timeToMin(findVal(line, "end"));
					if (l.start < l.end)db.push_back(l);
				}
			}
			std::cout << "Загруженно записей: " << db.size() << std::endl;
		}
		else if (cmd == 3) {
			std::cout << std::left << std::setw(20) << "Предмет" << std::setw(15) << "Аудитория" << std::setw(20) << "Преподаватель" << std::setw(15) << "День" << "Время\n";
			for (auto& l : db) {
				std::cout << std::left << std::setw(20) << l.course << std::setw(15) << l.room << std::setw(20) << l.teacher <<std::setw(15) << l.day << minToTime(l.start) << "-" << minToTime(l.end) << std::endl;
			}
		}
		else if (cmd == 4) {
			bool found = false;
			for (size_t i = 0; i < db.size(); ++i) {
				for (size_t j = i + 1; j < db.size(); ++j) {
					if (db[i].day == db[j].day && db[i].room == db[j].room) {
						if (max(db[i].start, db[j].start) < min(db[i].end, db[j].end)) {
							std::cout << "[!] Конфликт: " << db[i].course << " и " << db[j].course << " в " << db[i].room << " (" << db[i].day << ")\n";
							found = true;
						}
					}
				}
			}
			if (!found) std::cout << "Конфликтов не найдено.\n";
		}
		else if (cmd == 5) break;
		else {
			std::cout << "Неизвестная команда. Введите номер команды из списка." << std::endl;
		}
	}
	return 0;
}