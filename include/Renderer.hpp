#pragma once

#include "Buffer.hpp"

namespace kikoo {

class Renderer {
public:
    void render(const Buffer& buf, int rows, int cols) const;
};

} // namespace kikoo