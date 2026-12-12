#pragma once

#include <vector>
#include <algorithm>
#include <utility>
#include <memory>
#include "Event.hpp"
#include "Types.hpp"

class ScheduleManager {
private:
	std::vector<std::unique_ptr<Event>> events;
	int next_id = 1;

public:
	int getNextId() {
		return next_id++;
	}

	void addEvent(std::unique_ptr<Event> event) {
		if (event) {
			if (event->getId() >= next_id) {
				next_id = event->getId() + 1;
			}
			events.push_back(std::move(event));
		}
	}

	bool removeEvent(int id_) {
		auto predicate = [id_](const std::unique_ptr<Event>& e) {
			return e->getId() == id_;
		};

		auto iter = std::remove_if(events.begin(), events.end(), predicate);
		if (iter != events.end()) {
			events.erase(iter, events.end());
			return true;
		}
	  return false;
	}

	Event* findById(int id_) const {
	  for (const auto& e : events) {
		  if (e->getId() == id_) {
				return e.get();
			}
		}
		return nullptr;
	}

	const std::vector<std::unique_ptr<Event>>& getAll() const {
		return events;
	}

};