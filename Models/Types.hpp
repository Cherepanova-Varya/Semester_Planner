#pragma once

#include <utility>
#include <string>
#include "Event.hpp"

class Lecture final : public Event {
public:
	explicit Lecture(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		Event(id_, std::move(name_), std::move(subject_), std::move(date_), std::move(time_), priority_) {}
	EventType getType() const override { return EventType::Lecture; }
};



class Seminar final : public Event {
public:
	explicit Seminar(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		Event(id_, std::move(name_), std::move(subject_), std::move(date_), std::move(time_), priority_) {
	}
	EventType getType() const override { return EventType::Seminar; }
};



class Deadline final : public Event {
private:
	bool complete = false;
public:
	explicit Deadline(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		Event(id_, std::move(name_), std::move(subject_), std::move(date_), std::move(time_), priority_) {
	}

	void markCompleted() { complete = true; }
	void markNotCompleted() { complete = false; }
	bool getComplete() const { return complete; }

	EventType getType() const override { return EventType::Deadline; }

	void save(std::ostream& out) const override {
		Event::save(out);
		std::string completeStr;
		if (complete) {
			completeStr = "1";
		} else {
			completeStr = "0";
		}
		out << "|" << completeStr;
	}

};



class PersonalTask final : public Event {
private:
	std::string note;

public:
	explicit PersonalTask(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		Event(id_, std::move(name_), std::move(subject_), std::move(date_), std::move(time_), priority_) {
	}

	void setNote(std::string note_) { note = std::move(note_); }
	const std::string& getNote() const { return note; }

	EventType getType() const override { return EventType::PersonalTask; }

	void save(std::ostream& out) const override {
		Event::save(out);
		out << "|" << note;
	}

};



class Exam final : public Event {
private:
	int grade = 0;

public:
	explicit Exam(int id_, std::string name_, std::string subject_, std::string date_, std::string time_, Priority priority_):
		Event(id_, std::move(name_), std::move(subject_), std::move(date_), std::move(time_), priority_) {
	}

	void setGrade(int grade_) { 
		if (grade_ < 0 || grade_ > 10) {
			throw std::invalid_argument("Wrong grade. Please write number from 0 to 10");
		}
		grade = grade_;
	}
	int getGrade() const { return grade; }

	EventType getType() const override { return EventType::Exam; }

	void save(std::ostream& out) const override {
		Event::save(out);
		out << "|" << grade;
	}

};

