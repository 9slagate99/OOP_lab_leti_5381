#ifndef TARGET_SELECTOR_H_
#define TARGET_SELECTOR_H_

#include "core/geometry/Position.h"

class InputSystem;
class Renderer;

class TargetSelector {
public:
    bool TryRead(Position& target, InputSystem& input_system, Renderer& renderer) const;
};

#endif