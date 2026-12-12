#pragma once
#include <iostream>
#include <string>
#include <string>
#include <stdexcept>
#include "ScheduleManager.hpp"
#include "FileStorage.hpp"
#include "Utility.hpp"
#include "FilterLists.hpp"

class ConsoleUI {
private:
	ScheduleManager manager;
	FileStorage storage{"schedule.txt"};

	std::string safeStringInput(const std::string& request) const {
		std::string value;
		std::cout << request;
		std::getline(std::cin, value);
		return value;
	}

	void printMenu() const {
		std::cout << "\n" << "=================== Main menu ====================\n";
		std::cout << "    1. Add a new event\n";
		std::cout << "    2. Show all events by date\n";
		std::cout << "    3. Show all events by priority\n";
		std::cout << "    4. Show only a special type of events\n";
		std::cout << "    5. Show only events with a special priority\n";
		std::cout << "    6. Edit an event\n";
		std::cout << "    7. Delete event\n";
		std::cout << "    8. Display the schedule for the week\n";
		std::cout << "    9. Display the schedule for the date\n";
		std::cout << "    10. Save all and exit\n \n";
	}

	void addEventMenu() {
		std::cout << "\n----------------- Adding an event -----------------\n";
		std::cout << "    1. Lecture\n";
		std::cout << "    2. Seminar\n";
		std::cout << "    3. Deadline\n";
		std::cout << "    4. PersonalTask\n";
		std::cout << "    5. Exam\n \n";
		
		int typeChoice = safeInput<int>("Choose the type please (from 1 to 5): ");
		if (typeChoice < 1 || typeChoice > 5) {
			throw std::invalid_argument("Wrong type of event");
		}

		int id = manager.showNextId();
		std::string name = safeStringInput("Enter the name: ");
		std::string subject = safeStringInput("Enter the subject: ");
		std::string date = safeStringInput("Enter the date (YYYY-MM-DD): ");
		std::string time = safeStringInput("Enter the time (HH:MM): ");
		
		int p = safeInput<int>("Enter the priority (1 - Low, 2 - Middle, 3 - High, 4 - Very High): ");
		if (p < 1 || p > 4) {
			throw std::invalid_argument("Wrong priority. Please choose number from 1 to 4.");
		}
		Priority priority = static_cast<Priority>(p - 1);

		std::unique_ptr<Event> newEvent = nullptr;
		switch (typeChoice) {
		  case 1: newEvent = std::make_unique<Lecture>(id, name, subject, date, time, priority); break;
		  case 2: newEvent = std::make_unique<Seminar>(id, name, subject, date, time, priority); break;
		  case 3: newEvent = std::make_unique<Deadline>(id, name, subject, date, time, priority); break;
		  case 4: newEvent = std::make_unique<PersonalTask>(id, name, subject, date, time, priority); break;
			case 5: newEvent = std::make_unique<Exam>(id, name, subject, date, time, priority); break;
		}

		if (typeChoice == 3) { 
			int isDone = safeInput<int>("Was the task already completed? (1 - Yes, 0 - No): ");
			if (!(isDone == 0 || isDone == 1)) {
				throw std::invalid_argument("Wrong number. Please enter 1 or 0");
			}
			if (auto* dl = dynamic_cast<Deadline*>(newEvent.get())) {
				if (isDone == 1) dl->markCompleted();
			}
		} else if (typeChoice == 4) {
			std::string note = safeStringInput("Enter a note for the task: ");
			if (auto* pt = dynamic_cast<PersonalTask*>(newEvent.get())) {
			  pt->setNote(note);
			}
		} else if (typeChoice == 5) {
			std::cout << "Has the exam already been passed? (If not, enter 0)\n";
			int grade = safeInput<int>("Enter the grade (from 0 to 10): ");
			if (grade < 0 || grade > 10) {
				throw std::invalid_argument("Wrong number. Please enter from 0 to 10");
			}
			if (auto* ex = dynamic_cast<Exam*>(newEvent.get())) {
				if (grade != 0) ex->setGrade(grade);
			}
		}

		manager.addEvent(std::move(newEvent));
		std::cout << "\nThe event has been successfully added. ID: " << id << "\n";
	}

	void showSortedByDate() const {
		const auto& allEvents = manager.getAll();
		if (allEvents.empty()) {
			std::cout << "\nThe list is empty.\n";
			return;
		}

		FilterLists<const Event*> selector(allEvents);
		selector.sort([](const Event& a, const Event& b) {
			if (a.getDate() == b.getDate()) {
				return a.getTime() < b.getTime();
			}
			return a.getDate() < b.getDate();
		});

		auto formattedStrings = selector.extract<std::string>([](const Event& e) {
			std::string prioStr;
			switch (e.getPriority()) {
			  case Priority::Low: prioStr = "Low"; break;
			  case Priority::Medium: prioStr = "Medium"; break;
			  case Priority::High: prioStr = "High"; break;
			  case Priority::VeryHigh: prioStr = "Very High!"; break;
			}
			return "     [" + std::to_string(e.getId()) + "] " + e.getSubject() + ": " + e.getName() + " | " + e.getDate() +
				" " + e.getTime() + " | prio: " + prioStr;
		});

		printCollection(formattedStrings, "Events sorted by date");
	}

	void showSortedByPriority() const {
		const auto& allEvents = manager.getAll();
		if (allEvents.empty()) {
			std::cout << "\nThe list is empty.\n";
			return;
		}

		FilterLists<const Event*> selector(allEvents);
		selector.sort([](const Event& a, const Event& b) {
			return static_cast<int>(a.getPriority()) > static_cast<int>(b.getPriority());
		});

		auto formattedStrings = selector.extract<std::string>([](const Event& e) {
			std::string prioStr;
			switch (e.getPriority()) {
			  case Priority::Low: prioStr = "Low"; break;
			  case Priority::Medium: prioStr = "Medium"; break;
			  case Priority::High: prioStr = "High"; break;
			  case Priority::VeryHigh: prioStr = "Very High!"; break;
			}
			return "     [" + std::to_string(e.getId()) + "] " + e.getSubject() + ": " + e.getName() + " | Priority: " + prioStr;
		});

		printCollection(formattedStrings, "Events sorted by priority");
	}

	void showFilteredByType() const {
		if (manager.getAll().empty()) {
			std::cout << "\nThe list is empty.\n";
			return;
		}

		std::cout << "Choose type for filter: \n";
		std::cout << "    1. Lecture\n    2. Seminar\n    3. Deadline\n    4. PersonalTask\n    5. Exam\n";
		int typeChoice = safeInput<int>("Your choice: ");
		if (typeChoice < 1 || typeChoice > 5) {
			throw std::invalid_argument("Wrong type of event!");
		}

		EventType type = static_cast<EventType>(typeChoice - 1);
		FilterLists<const Event*> selector(manager.getAll());
		selector.filter([type](const Event& a) {
			return a.getType() == type;
		});

		auto formattedStrings = selector.extract<std::string>([](const Event& e) {
			return "     [" + std::to_string(e.getId()) + "] " + e.getName() + " | " + e.getDate();
		});

		printCollection(formattedStrings, "Events of the selected type");
	}

	void showFilteredByPriority() const {
		if (manager.getAll().empty()) {
			std::cout << "\nThe list is empty.\n";
			return;
		}

		std::cout << "Choose priority for filter: \n";
		std::cout << "    1. Low\n    2. Medium\n    3. High\n    4. Very High\n";
		int prioChoice = safeInput<int>("Your choice: ");
		if (prioChoice < 1 || prioChoice > 4) {
			throw std::invalid_argument("Wrong priority of event!");
		}
		Priority prio = static_cast<Priority>(prioChoice - 1);

		FilterLists<const Event*> selector(manager.getAll());
		selector.filter([prio](const Event& a) {
			return a.getPriority() == prio;
			});

		auto formattedStrings = selector.extract<std::string>([](const Event& e) {
			return "     [" + std::to_string(e.getId()) + "] " + e.getName() + " | " + e.getDate();
			});

		printCollection(formattedStrings, "Events with selected priority");
	}

	void deleteEvent() {
	  if (manager.getAll().empty()) {
			throw std::runtime_error("It is impossible to delete from an empty list.");
		}

		int id = safeInput<int>("Enter an ID for deleting: ");

		if (manager.removeEvent(id)) {
			std::cout << "\nThe event has been successfully deleted\n";
		} else {
			throw std::runtime_error("The ID of the event to be deleted was not found.");
		}
	}

	void editEvent() {
		if (manager.getAll().empty()) {
			throw std::runtime_error("It is impossible to edit in empty list.");
		}

		int id = safeInput<int>("Enter an ID for editing: ");

		Event* event = manager.findById(id);
		if (!event) {
			throw std::runtime_error("ID was not found.");
		}

		std::cout << "Editing event: << " << event->getName() << " >>\n";
		std::cout << "What exactly do you want to change?\n";
		std::cout << "    1. Name\n    2. Subject\n    3. Date\n    4. Time\n    5. Priority\n";

		bool hasSpecificField = false;
		if (auto* dl = dynamic_cast<Deadline*>(event)) {
			std::cout << "    6. Status of completion status\n";
			hasSpecificField = true;
		} else if (auto* pt = dynamic_cast<PersonalTask*>(event)) {
			std::cout << "    6. Note\n";
			hasSpecificField = true;
		} else if (auto* ex = dynamic_cast<Exam*>(event)) {
			std::cout << "    6. Grade\n";
			hasSpecificField = true;
		}

		std::cout << "    0. Cancel\n";

		int choice = safeInput<int>("Your choice: ");
		if (choice < 0 || (choice > 5 && hasSpecificField == false) || (choice > 6 && hasSpecificField == true)) {
			throw std::invalid_argument("Wrong number!");
		}
		if (choice == 0) {
			return;
		}

		switch (choice) {
		  case 1:
				event->setName(safeStringInput("New name: "));
				std::cout << "The name has been updated\n";
				break;
			case 2:
				event->setSubject(safeStringInput("New subject: "));
				std::cout << "The subject has been updated\n";
				break;
			case 3:
				event->setDate(safeStringInput("New date: "));
				std::cout << "The date has been updated\n";
				break;
			case 4:
				event->setTime(safeStringInput("New time: "));
				std::cout << "The time has been updated\n";
				break;
			case 5: {
				int p = safeInput<int>("New priority (1 (Low) - 4 (Very high)): ");
				if (p < 1 || p > 4) {
					throw std::invalid_argument("Wrong priority!");
				}
				event->setPriority(static_cast<Priority>(p - 1));
				std::cout << "The priority has been updated\n";
				break;
			}
			case 6:
				if (auto* dl = dynamic_cast<Deadline*>(event)) {
					int isDone = safeInput<int>("New status (1 - completed, 0 - not): ");
					if (isDone == 0) {
						dl->markNotCompleted();
					} else if (isDone == 1) {
						dl->markCompleted();
					} else {
						throw std::invalid_argument("Wrong number!");
					}
				} else if (auto* pt = dynamic_cast<PersonalTask*>(event)) {
					pt->setNote(safeStringInput("New note: "));
					std::cout << "The note has been updated\n";
				} else if (auto* ex = dynamic_cast<Exam*>(event)) {
					int new_grade = safeInput<int>("New grade (from 0 to 10): ");
					if (new_grade < 0 || new_grade > 10) {
						throw std::invalid_argument("Wrong grade!");
					}
					ex->setGrade(new_grade);
					std::cout << "The grade has been updated\n";
				}
				break;
			default:
				throw std::invalid_argument("There is no such item in the menu.");
		}
	}

	void showScheduleForDate() const {
	  if (manager.getAll().empty()) {
			std::cout << "The list is empty";
			return;
		}

		std::string targetDate = safeStringInput("Enter the date: (YYYY-MM-DD): ");
		std::string dayName = getDayOfWeek(targetDate);
		
		FilterLists<const Event*> selector(manager.getAll());
		selector.filter([targetDate](const Event& e) {
			return e.getDate() == targetDate;
		});

		auto formatted = selector.extract<std::string>([](const Event& e) {
			return "[" + std::to_string(e.getId()) + "] " + e.getName() + " | " + e.getTime();
		});
		printCollection(formatted, dayName + ", " + targetDate);
	}

	void showScheduleForWeek() const {
	  if (manager.getAll().empty()) {
			std::cout << "\nThe list is empty\n";
			return;
		}

		std::string startDate = safeStringInput("Enter the start date of the week (YYYY-MM-DD): ");
		std::string endDate;
		try {
			endDate = addDaysToDate(startDate, 6);
		} catch (const std::exception& e) {
			throw std::invalid_argument("Wrong format of date" + std::string(e.what()));
		}

		FilterLists<const Event*> selector(manager.getAll());

		selector.filter([startDate, endDate](const Event& e) {
			return e.getDate() >= startDate && e.getDate() <= endDate;
		});

		selector.sort([](const Event& a, const Event& b) {
			if (a.getDate() == b.getDate()) return a.getTime() < b.getTime();
			return a.getDate() < b.getDate();
		});

		auto formatted = selector.extract<std::string>([](const Event& e) {
			return getDayOfWeek(e.getDate()) + " (" + e.getDate() + ") " + e.getTime() + " | [" +
				std::to_string(e.getId()) + "] " + e.getName();
		});

		printCollection(formatted, "SCHEDULE FOR WEEK (" + startDate + " - " + endDate + ")");

	}


public:

	void run() {
		std::cout << "           Hello to SEMESTER PLANNER!\n";

		try {
			auto loadedEvents = storage.loadAll();
			for (auto& e : loadedEvents) {
				manager.addEvent(std::move(e));
			}
			std::cout << "    " << loadedEvents.size() << " events have been loaded from the file" << "\n";
		} catch (const std::exception& e) {
			std::cout << "Error during file reading: " << e.what() << "\n";
		}

		bool isRunning = true;
		while (isRunning) {

			printMenu();

				int choice = safeInput<int>("Choose the action: ");
			try {
				switch (choice) {
				case 1:
					addEventMenu();
					break;

				case 2:
					showSortedByDate();
					break;

				case 3:
					showSortedByPriority();
					break;

				case 4:
					showFilteredByType();
					break;

				case 5:
					showFilteredByPriority();
					break;

				case 6:
					editEvent();
					break;

				case 7:
					deleteEvent();
					break;

				case 8:
					showScheduleForWeek();
					break;

				case 9:
					showScheduleForDate();
					break;

				case 10:
					if (storage.saveAll(manager.getAll())) {
						std::cout << "The data has been successfully saved." << "\n";
					} else {
						throw std::runtime_error("The data could not be saved.");
					}
					std::cout << "Exit the program" << "\n";
					isRunning = false;
					break;

				default:
					throw std::runtime_error("You have entered an invalid number.");
				}
			}
			catch (const std::invalid_argument& e) {
				std::cout << "\nDATA ERROR! " << e.what() << "\n\n";
			}
			catch (const std::runtime_error& e) {
				std::cout << "\nAN UNEXPECTED ERROR: " << e.what() << "\n\n";
			}
			catch (const std::exception& e) {
				std::cout << "\nSOMETHING WENT WRONG: " << e.what() << "\n\n";
			}

		}
	
	}

};