#ifndef MENU_PRESENTER_H_
#define MENU_PRESENTER_H_

#include <cstddef>
#include <string>
#include <vector>

class InputSystem;
class Renderer;

class MenuPresenter {
public:
    std::size_t Choose(const std::string& title, const std::vector<std::string>& options,
                       InputSystem& input_system, Renderer& renderer) const;
};

#endif