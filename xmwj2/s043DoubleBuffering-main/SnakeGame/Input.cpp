#include "Input.h"

#include <conio.h>

InputAction Input::PollAction() const {
    if (!_kbhit()) {
        return InputAction::None;
    }

    int key = _getch();

    if (key == 224 || key == 0) {
        key = _getch();
        switch (key) {
        case 72:
            return InputAction::MoveUp;
        case 80:
            return InputAction::MoveDown;
        case 75:
            return InputAction::MoveLeft;
        case 77:
            return InputAction::MoveRight;
        default:
            return InputAction::None;
        }
    }

    switch (key) {
    case 'a':
    case 'A':
        return InputAction::MoveLeft;
    case 'd':
    case 'D':
        return InputAction::MoveRight;
    case 'w':
    case 'W':
        return InputAction::MoveUp;
    case 's':
    case 'S':
        return InputAction::MoveDown;
    case 'p':
    case 'P':
        return InputAction::PauseToggle;
    case 'k':
    case 'K':
        return InputAction::Save;
    case 'l':
    case 'L':
        return InputAction::Load;
    case 'q':
    case 'Q':
    case 'x':
    case 'X':
        return InputAction::Quit;
    case 13:
        return InputAction::Start;
    default:
        return InputAction::None;
    }
}
