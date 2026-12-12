#pragma once
#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>


enum class Priority {
	Low,
	Medium,
	High,
	VeryHigh
};

enum class EventType {
	Lecture, Seminar, Deadline, PersonalTask, Exam
};

class Event {

private:
	const int id = 0;
	std::string name;
	std::string subject;
	std::string date;
	std::string time;
	Priority priority = Priority::Medium;

	static bool isValidDate(const std::string& dateStr) {
		if (dateStr.length() != 10) return false;
		if (dateStr[4] != '-' || dateStr[7] != '-') return false;
		for (size_t i = 0; i < dateStr.length(); ++i) {
			if (i == 4 || i == 7) continue;
			if (!std::isdigit(dateStr[i])) return false;
		}
		int year = std::stoi(dateStr.substr(0, 4));
		int month = std::stoi(dateStr.substr(5, 2));
		int day = std::stoi(dateStr.substr(8, 2));
		if (month < 1 || month > 12) return false;
		int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
		if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
			daysInMonth[1] = 29;
		}
		if (day < 1 || day > daysInMonth[month - 1]) return false;
		return true;
	}

	static bool isValidTime(const std::string& timeStr) {
		if (timeStr.length() != 5) return false;
		if (timeStr[2] != ':') return false;
		for (size_t i = 0; i < 5; ++i) {
			if (i == 2) continue;
			if (!std::isdigit(timeStr[i])) return false;
		}
		int hours = std::stoi(timeStr.substr(0, 2));
		int minutes = std::stoi(timeStr.substr(3, 2));
		if (hours < 0 || hours > 23) return false;
		if (minutes < 0 || minutes > 59) return false;
		return true;
	}

public:

	explicit Event(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		id(id_), priority(priority_) {
		if (name_.empty()) {
			throw std::invalid_argument("The name of event can't be empty");
		}
		if (subject_.empty()) {
			throw std::invalid_argument("The name of subject can't be empty");
		}
		if (!isValidDate(date_)) {
			throw std::invalid_argument("Wrong date. Please use format YYYY-MM-DD");
		}
		if (!isValidTime(time_)) {
			throw std::invalid_argument("Wrong time. Please use format HH:MM");
		}
		name = std::move(name_);
		subject = std::move(subject_);
		date = std::move(date_);
		time = std::move(time_);
	}

	Event(const Event&) = delete;
	Event& operator=(const Event&) = delete;
	Event(Event&&) = delete;
	Event& operator=(Event&&) = delete;

	void setName(std::string name_) {
		if (name_.empty()) {
			throw std::invalid_argument("The name of event can't be empty");
		}
		name = std::move(name_);
	}
	void setSubject(std::string subject_) {
		if (subject_.empty()) {
			throw std::invalid_argument("The name of subject can't be empty");
		}
		subject = std::move(subject_);
	}
	void setDate(std::string date_) {
		if (!isValidDate(date_)) {
			throw std::invalid_argument("Wrong date. Please use format YYYY-MM-DD");
		}
		date = std::move(date_);
	}
	void setTime(std::string time_) {
		if (!isValidTime(time_)) {
			throw std::invalid_argument("Wrong time. Please use format HH:MM");
		}
		time = std::move(time_);
	}
	void setPriority(Priority priority_) {
		priority = priority_;
	}

	int getId() const { return id; }
	const std::string& getName() const { return name; }
	const std::string& getSubject() const { return subject; }
	const std::string& getDate() const { return date; }
	const std::string& getTime() const { return time; }
	Priority getPriority() const { return priority; }

	virtual EventType getType() const = 0;

	virtual void save(std::ostream& out) const {
		out << static_cast<int>(getType()) << "|" << id << "|" << name << "|" << subject << "|"
			<< date << "|" << time << "|" << static_cast<int>(priority);
	}

	virtual ~Event() = default;

};