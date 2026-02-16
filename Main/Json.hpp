#ifndef json_hpp
#define json_hpp

#include <string>
#include <vector>

struct lesson {
	std::string course;
	std::string room;
	std::string teacher;
	std::string day;
	int start;
	int end;
};
inline int timeToMin(const std::string& timestr) {
	if (timestr.find(':') == std::string::npos)return 0;
	int hours = std::stoi(timestr.substr(0, timestr.find(':')));
	int minutes = std::stoi(timestr.substr(timestr.find(':') + 1));
	return hours * 60 + minutes;
}
inline std::string minToTime(int m) {
	int h = m / 60;
	int min = m % 60;
	std::string res = (h < 10 ? "0" : "") + std::to_string(h)+ ":" + (min < 10 ? "0" : "") + std::to_string(min);
	return res;
}
std::string findVal(const std::string& line, const std::string& key);
void Generator(const std::string& filename);

#endif
