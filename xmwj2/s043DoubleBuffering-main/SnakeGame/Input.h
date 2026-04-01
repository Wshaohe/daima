#pragma once

#include "Common.h"

enum class InputAction {
    None = 0,
    MoveLeft,
    MoveRight,
    MoveUp,
    MoveDown,
    Start,
    PauseToggle,
    Save,
    Load,
    Quit
};

class Input {
public:
    InputAction PollAction() const;
};
