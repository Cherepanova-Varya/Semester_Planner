#pragma once
#include <algorithm>
#include <concepts>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include "Event.hpp"

template <typename T>
class FilterLists {
private:
	std::vector<T> selection;

public:
	explicit FilterLists(const std::vector<T>& list) : selection(list) {}

	template <typename SmartPtr>
	requires requires(SmartPtr p) { p.get(); }
	explicit FilterLists(const std::vector<SmartPtr>& list) {
		selection.reserve(list.size());
		for (const auto& ptr : list) {
			selection.push_back(ptr.get());
		}
	}

	template <typename Predicate>
	FilterLists& filter(Predicate pred) {
		std::vector<T> result;
		for (const auto& c : selection) {
		  if (pred(*c)) {
				result.push_back(c);
			}
		}
		selection = std::move(result);
		return *this;
	}

	template <typename Comparator>
	FilterLists& sort(Comparator comp) {
		std::sort(selection.begin(), selection.end(), [&comp](const T& a, const T& b) {
			return comp(*a, *b);
		});
		return *this;
	}

	template <typename ResultType, typename Extractor>
	std::vector<ResultType> extract(Extractor extract) const {
		std::vector<ResultType> result;
		for (const auto& e : selection) {
			result.push_back(extract(*e));
		}
		return result;
	}
};