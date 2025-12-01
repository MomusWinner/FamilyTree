// #include "base/action.h"
// #include <vector>

struct ITreeRenderer {
	virtual void update(float dt) = 0;
	virtual void draw() = 0;

	// virtual void moveSelected() = 0;
	// virtual void selectUser() = 0;
	// virtual void startGroup() = 0;
	// virtual void endGroup() = 0;
	// Action<std::vector<>> OnDeleteUsers;
};
