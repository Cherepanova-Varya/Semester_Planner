#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include "Event.hpp"
#include "Types.hpp"

class FileStorage {
private:
	std::string filename;
	static std::unique_ptr<Event> createEvent(EventType type, int id, std::string name, std::string subject, std::string date, std::string time, Priority priority) {
	  switch (type) {
		  case EventType::Lecture: return std::make_unique<Lecture>(id, name, subject, date, time, priority);
			case EventType::Seminar: return std::make_unique<Seminar>(id, name, subject, date, time, priority);
			case EventType::Deadline: return std::make_unique<Deadline>(id, name, subject, date, time, priority);
			case EventType::PersonalTask: return std::make_unique<PersonalTask>(id, name, subject, date, time, priority);
			case EventType::Exam: return std::make_unique<Exam>(id, name, subject, date, time, priority);
		}
		return nullptr;
	}

public:
	explicit FileStorage(std::string filename_): filename(std::move(filename_)) {}
	
	bool saveAll(const std::vector<std::unique_ptr<Event>>& events) const {
		std::ofstream out(filename);
		if (!out.is_open()) return false;

		for (const auto& e : events) {
			e->save(out);
			out << "\n";
		}

		out.close();
		return true;
	}

	std::vector<std::unique_ptr<Event>> loadAll() const {
		std::vector<std::unique_ptr<Event>> loaded;
		std::ifstream in(filename);
		if (!in.is_open()) return loaded;
		int lineNum = 0;

		std::string line;
		while (std::getline(in, line)) {
			lineNum++;
			if (line.empty()) continue;
			
			try {
				std::stringstream ss(line);
				std::string typeStr, id, name, subject, date, time, priorityStr;
				if (!std::getline(ss, typeStr, '|') || !std::getline(ss, id, '|') || !std::getline(ss, name, '|') || !std::getline(ss, subject, '|') ||
					!std::getline(ss, date, '|') || !std::getline(ss, time, '|') || !std::getline(ss, priorityStr, '|')) {
					throw std::runtime_error("There are not enough fields for initialization. The file is corrupted.");
				}
				EventType type = static_cast<EventType>(std::stoi(typeStr));
				Priority priority = static_cast<Priority>(std::stoi(priorityStr));

				int Id = std::stoi(id);
				auto event = createEvent(type, Id, name, subject, date, time, priority);
				if (event) {
					std::string extra;
					if (std::getline(ss, extra, '|')) {
						if (type == EventType::Deadline) {
							auto* dead = dynamic_cast<Deadline*>(event.get());
							if (dead && extra == "1") dead->markCompleted();
						} else if (type == EventType::PersonalTask) {
							auto* pt = dynamic_cast<PersonalTask*>(event.get());
							if (pt) pt->setNote(extra);
						} else if (type == EventType::Exam) {
							auto* ex = dynamic_cast<Exam*>(event.get());
							if (ex) {
								try { ex->setGrade(std::stoi(extra)); }
								catch (const std::exception& e) {
									std::cout << "Warning: grade in line " << lineNum << "is wrong\n";
								}
							}
						}
					}
					loaded.push_back(std::move(event));
				} else {
					throw std::runtime_error("Unknown type");
				}
			} catch (const std::exception& e) {
				std::cout << "Attention! The line " << lineNum << "was missing. The reason: " << e.what() << "\n";
				continue;
			}
		}
		in.close();
		return loaded;
	}
};