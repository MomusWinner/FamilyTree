#include <cassert>
#include <cstddef>
#include <vector>
#include <climits>

#define assertm(exp, msg) assert((void(msg), exp))

struct SparseIndex {
	unsigned int generation;
	unsigned int index_or_next;
};

// template<typename T> // TODO: 
// concept Handle = requires(T t) {
// 	{t.generation} -> std::same_as<unsigned int>;
// 	{t.index} -> std::same_as<unsigned int>;
// };

template<typename T, typename HT>
class HandleMap {
public:
	HandleMap() {
		m_next = 0;
	}

	void clear() {
		m_handles.clear();
 		m_values.clear();
		m_sparseIndices.clear();
	}


	bool hasHandle(HT handle) const {
		if (handle.index < static_cast<unsigned int>(m_sparseIndices.size())) {
			return m_sparseIndices[handle.index].generation == handle.generation;
		}

		return false;
	}

	std::pair<T*, bool> get(HT handle) {
		if (handle.index < static_cast<unsigned int>(m_sparseIndices.size())) {
			SparseIndex entry = m_sparseIndices[handle.index];
			if  (entry.generation == handle.generation) {
				return {&m_values[entry.index_or_next], true};
			}
		}

		return {nullptr, false};
	}

	HT insert(T value) {
		if (m_next < static_cast<unsigned int>(m_sparseIndices.size())) {
			SparseIndex* entry = &m_sparseIndices[m_next];
			assertm(entry->generation < UINT_MAX, "Generation sparse indices overflow");

			entry->generation += 1;
			HT handle = HT {
				.generation =  entry->generation,
				.index = m_next
			};

			m_next = entry->index_or_next;
			m_handles.push_back(handle);
			m_values.push_back(value);

			return handle;
		} else {
			assertm(m_next < UINT_MAX, "Index sparse indices overflow");

			HT handle = HT {
				.index = static_cast<unsigned int>(m_sparseIndices.size())
			};

			m_sparseIndices.push_back(SparseIndex {.index_or_next = static_cast<unsigned int>(m_handles.size())});
			m_handles.push_back(handle);
			m_values.push_back(value);
			++m_next;

			return handle;
		}
	}

	std::pair<T, bool> remove(HT handle) {
		if (handle.index < static_cast<unsigned int>(m_sparseIndices.size())) {
			SparseIndex entry = m_sparseIndices[handle.index];
			if (entry.generation != handle.generation) {
				return {T{}, false};
			}

			unsigned int index = entry.index_or_next;
			entry.generation += 1;
			entry.index_or_next = m_next;
			m_next = handle.index;
			T value = m_values[index];
			m_handles.erase(m_handles.begin() + index);
			m_values.erase(m_values.begin() + index);

			if (index < static_cast<unsigned int>(m_handles.size())) {
				m_sparseIndices[m_handles[index].index].index_or_next = index;
			}

			return {value, true};
		}

		return {T{}, false};
	}

	std::vector<T> getValues() const {
		return m_values;
	}

	std::vector<HT> getHandles() const {
		return m_handles;
	}
	
	std::size_t size() const {
		return m_values.size(); 
	}

	bool empty() const {
		return size() == 0;
	}

private:
	std::vector<HT> m_handles;
	std::vector<T> m_values;
	std::vector<SparseIndex> m_sparseIndices;
	unsigned int m_next;
};
