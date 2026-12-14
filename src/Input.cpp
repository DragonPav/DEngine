#include "Input.h"
#ifdef __ANDROID__
	bool Input::handleAndroidInput(const AInputEvent* event) {
		int32_t type = AInputEvent_getType(event);
		if (type == AINPUT_EVENT_TYPE_MOTION) {
			int32_t action = AMotionEvent_getAction(event);
			int32_t actionMasked = action & AMOTION_EVENT_ACTION_MASK;
			if (actionMasked == AMOTION_EVENT_ACTION_MOVE) {
				size_t pointerCount = AMotionEvent_getPointerCount(event);
				for (size_t i = 0; i < pointerCount; ++i) {
					pointerLast = AMotionEvent_getPointerId(event, i);
					double x = AMotionEvent_getX(event, i);
					double y = AMotionEvent_getY(event, i);
					for (const auto& [id, cb] : mousePosCallbacks) {
						if (cb(x, y)) break;
					}
				}
				return true;
			}
			int32_t pointerIndex = (action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
			double x = AMotionEvent_getX(event, pointerIndex);
			double y = AMotionEvent_getY(event, pointerIndex);
			pointerLast = AMotionEvent_getPointerId(event, pointerIndex);
			for (const auto& [id, cb] : mousePosCallbacks) {
				if (cb(x, y)) break;
			}
			if (actionMasked == AMOTION_EVENT_ACTION_DOWN || actionMasked == AMOTION_EVENT_ACTION_POINTER_DOWN) {
				for (const auto& [id, cb] : mouseButtonCallbacks) {
					if (cb(0, KEY_PRESSED)) break;
				}
			} else if (actionMasked == AMOTION_EVENT_ACTION_UP || actionMasked == AMOTION_EVENT_ACTION_POINTER_UP) {
				for (const auto& [id, cb] : mouseButtonCallbacks) {
					if (cb(0, KEY_RELEASED)) break;
				}
			}
			return true;
		} else if (type == AINPUT_EVENT_TYPE_KEY) {
			int32_t action = AKeyEvent_getAction(event);
			int32_t keyCode = AKeyEvent_getKeyCode(event);
			if (action == AKEY_EVENT_ACTION_DOWN) {
				for (const auto& [id, cb] : keyboardCallbacks) {
					cb(keyCode, KEY_PRESSED);
				}
			} else if (action == AKEY_EVENT_ACTION_UP) {
				for (const auto& [id, cb] : keyboardCallbacks) {
					cb(keyCode, KEY_RELEASED);
				}
			}
			return true;
		}
		return false;
	}
#else
	void Input::mouse_button(GLFWwindow* win, int button, int action, int mods) {
		for (const auto& [id, cb] : mouseButtonCallbacks) {
			if (cb(button, action)) break;
		}
	}
	void Input::mouse_move(GLFWwindow* win, double xpos, double ypos) {
		for (const auto& [id, cb] : mousePosCallbacks) {
			if (cb(xpos, ypos)) break;
		}
	}
	void Input::key_callback(GLFWwindow* win, int key, int action, int mods) {
		for (const auto& [id, cb] : keyboardCallbacks) {
			cb(key, action);
		}
	}
#endif
int Input::addMouseButtonCallback(std::function<bool(int, int)> cb) {
	int id = nextMouseButtonId++;
	mouseButtonCallbacks[id] = cb;
	return id;
}
void Input::removeMouseButtonCallback(int id) {
	mouseButtonCallbacks.erase(id);
}
int Input::addMousePosCallback(std::function<bool(double, double)> cb) {
	int id = nextMousePosId++;
	mousePosCallbacks[id] = cb;
	return id;
}
void Input::removeMousePosCallback(int id) {
	mousePosCallbacks.erase(id);
}
int Input::addKeyboardCallback(std::function<void(int, int)> cb) {
	int id = nextKeyboardId++;
	keyboardCallbacks[id] = cb;
	return id;
}
void Input::removeKeyboardCallback(int id) {
	keyboardCallbacks.erase(id);
}
#ifdef __ANDROID__
	Input::Input(void* win) {}
	Input::~Input() {
		mouseButtonCallbacks.clear();
		mousePosCallbacks.clear();
		keyboardCallbacks.clear();
	}
	uint32_t Input::getLastPointerId() {
		return pointerLast;
	}
#else
	Input::Input(GLFWwindow* win) {
		window = win;
		glfwSetWindowUserPointer(window, this);
		glfwSetMouseButtonCallback(window, [](GLFWwindow* w, int b, int a, int m) {
			if (auto* self = static_cast<Input*>(glfwGetWindowUserPointer(w))) {
				self->mouse_button(w, b, a, m);
			}
		});
		glfwSetCursorPosCallback(window, [](GLFWwindow* w, double x, double y) {
			if (auto* self = static_cast<Input*>(glfwGetWindowUserPointer(w))) {
				self->mouse_move(w, x, y);
			}
		});
		glfwSetKeyCallback(window, [](GLFWwindow* w, int k, int s, int a, int m) {
			if (auto* self = static_cast<Input*>(glfwGetWindowUserPointer(w))) {
				self->key_callback(w, k, a, m);
			}
		});
	}
	Input::~Input() {
		mouseButtonCallbacks.clear();
		mousePosCallbacks.clear();
		keyboardCallbacks.clear();
		glfwSetWindowUserPointer(window, nullptr);
		glfwSetMouseButtonCallback(window, nullptr);
		glfwSetCursorPosCallback(window, nullptr);
		glfwSetKeyCallback(window, nullptr);
	}
#endif