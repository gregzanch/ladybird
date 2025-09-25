/*
 * Copyright (c) 2025, Greg Zanchelli <zanchelli.greg@gmail.com>.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */


#include <AK/Format.h>
#include "./AudioParamTimeline.h"
#include "LibWeb/WebAudio/BaseAudioContext.h"

namespace Web::WebAudio {

template <typename T>
static inline bool is_valid_number(T number) {
    static_assert(AK::Detail::IsFloatingPoint<T>, "T must be a floating point type");
    return !isnan(number) && !isinf(number);
}

WebIDL::ExceptionOr<void> AudioParamTimeline::insert_event(AudioParamEvent&& event) {
    // Validity check
    bool is_valid = is_valid_number(event.time()) && is_valid_number(event.value());
    if(!is_valid) {
         return WebIDL::SimpleException {
            WebIDL::SimpleExceptionType::TypeError, 
            "Event contains invalid values (NaN or Inf)"sv
        };
    }

    // Go insert the event
    unsigned insert_index = 0;
    double const inserted_event_time = event.time();
    for(AudioParamEvent& current_event : m_event_list) {
        if(inserted_event_time < current_event.time()) {
            break;
        }
        // TODO check for overlapping events with set value curve events
        insert_index++;
    }

    m_event_list.insert(insert_index, event);
    return { };
}

// Set Value
auto AudioParamTimeline::AudioParamEvent::create_set_value_at_time_event(float value, double start_time) -> AudioParamEvent {
    return AudioParamEvent { AudioParamEvent::SetValueAtTime, value, start_time };
}

WebIDL::ExceptionOr<void> AudioParamTimeline::set_value_at_time(float value, double start_time) {
    // FIXME add mutex here when inserting the event
    auto insertion_result = insert_event(AudioParamEvent::create_set_value_at_time_event(value, start_time));
    return insertion_result;
}

// Linear Ramps
auto AudioParamTimeline::AudioParamEvent::create_linear_ramp_to_value_at_time_event(float value, double end_time) -> AudioParamEvent {
    return AudioParamEvent { AudioParamEvent::LinearRampToValueAtTime, value, end_time };
}

WebIDL::ExceptionOr<void> AudioParamTimeline::linear_ramp_to_value_at_time(float value, double end_time) {
    // FIXME add mutex here when inserting the event
    auto insertion_result = insert_event(AudioParamEvent::create_linear_ramp_to_value_at_time_event(value, end_time));
    return insertion_result;
}

Optional<float> AudioParamTimeline::value_for_context_time(BaseAudioContext& context, float default_value, float min_value, float max_value) {
    
    // FIXME add mutex and try lock, return OptionalNone if !try_lock
    if(!m_event_list.size() || context.current_time() < m_event_list[0].time()) {
        return OptionalNone();
    }

    float value;
    double const sample_rate = context.sample_rate();
    size_t const start_frame = context.
}

}
