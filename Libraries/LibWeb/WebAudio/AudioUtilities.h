/*
 * Copyright (c) 2025, Greg Zanchelli <zanchelli.greg@gmail.com>.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <LibJS/Forward.h>

namespace Web::WebAudio {
    namespace AudioUtilities {
        // https://www.w3.org/TR/webaudio/#render-quantum-size
        constexpr size_t render_quantum_size = 128;
    }
}
