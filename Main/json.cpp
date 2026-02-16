#include "json.hpp"
#include <fstream>

void Generator(const std::string& filename) {
	std::ofstream out(filename);
	out << "{ \"course\": \"Программирование\", \"room\": \"101\", \"teacher\": \"Иванов\", \"day\": \"Пн\", \"start\": \"09:00\", \"end\": \"10:30\" }\n";
	out << "{ \"course\": \"Физика\", \"room\": \"101\", \"teacher\": \"Петров\", \"day\": \"Пн\", \"start\": \"10:00\", \"end\": \"11:30\" }\n";
	out << "{ \"course\": \"Математика\", \"room\": \"102\", \"teacher\": \"Сидоров\", \"day\": \"Вт\", \"start\": \"14:00\", \"end\": \"15:30\" }\n";
	out.close();
}
std::string findVal(const std::string& line, const std::string& key) {
	size_t keyPos = line.find("\"" + key + "\"");
	if (keyPos == std::string::npos) return "";
	size_t colonPos = line.find(":", keyPos);
	size_t start = line.find("\"", colonPos + 1);
	size_t end = line.find("\"", start + 1);
	return line.substr(start + 1, end - start - 1);
}