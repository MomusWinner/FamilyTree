#pragma once

#include <functional>
#include "base/handle_map.h"

struct ActionHandle {
	// ActionHandle() = default;
	unsigned int generation;
	unsigned int index;
};

template<typename T>
class Action {
public:
	ActionHandle add(const std::function<void(T)>& action) {
		// m_actions.push_back(action);
		return m_actions.insert(action);
	}

	void remove(ActionHandle handle) {
		m_actions.remove(handle);
	}

	void invoke(T args) {
		for (ActionHandle handle: m_actions.getHandles()) {
			std::pair<std::function<void(T)>*, bool> action = m_actions.get(handle);
			if (action.second) {
				std::function<void(T)> callback = *action.first;
				callback(args);
			}
		}
	}

	void clear() {
		m_actions.clear();
	}

	size_t count() const {
		return m_actions.size();
	}

	bool empty() const {
		return m_actions.empty();
	}

private:
	HandleMap<std::function<void(T)>, ActionHandle> m_actions;
};
