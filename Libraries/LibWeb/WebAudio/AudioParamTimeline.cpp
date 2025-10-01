/*
 * Copyright (c) 2025, Greg Zanchelli <zanchelli.greg@gmail.com>.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */


#include <AK/Format.h>
#include <LibWeb/WebAudio/AudioParamTimeline.h>
#include <LibWeb/WebAudio/BaseAudioContext.h>
#include <LibWeb/WebAudio/AudioUtilities.h>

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

    dbgln("abc");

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
    size_t const start_frame = context.current_sample_frame();
    size_t const end_frame = start_frame + 1;
    double control_rate = sample_rate / AudioUtilities::render_quantum_size;
    value = values_for_frame_range(start_frame, end_frame, default_value, min_value, max_value, Span<float> {&value, 1}, sample_rate, control_rate);
    return value;

}

float AudioParamTimeline::values_for_frame_range(size_t start_frame, size_t end_frame, float default_value, float min_value, float max_value, Span<float> values, double sample_rate, double control_rate) {
    // FIXME add mutex lock thing, return default if !try_lock

    (void)min_value;
    (void)max_value;
    (void)control_rate;

    if(!values.data()) {
        return default_value;
    }

    double sampling_period = 1. / sample_rate;

    // Return `default_value` if range is outside any events
    if(!m_event_list.size() || static_cast<double>(end_frame) * sampling_period <= m_event_list[0].time()) {
        values.fill(default_value);
        return default_value;
    }

    // Keep track of the current frame and index for values buffer
    size_t current_frame = start_frame; 
    unsigned write_index = 0;

    (void)current_frame;
    (void)write_index;

    // Fill with `default_value` until the first event time
    auto first_event_time = m_event_list[0].time();
    if(first_event_time > static_cast<double>(start_frame) * sampling_period) {
        size_t fill_to_end_frame = end_frame;
        size_t first_event_frame = ceil(first_event_time * sample_rate);
        if(end_frame > first_event_frame) {
            fill_to_end_frame = first_event_frame;
        }
        ASSERT(fill_to_end_frame >= start_frame);
        size_t fill_to_frame = fill_to_end_frame - start_frame;
        fill_to_frame = min(fill_to_frame, values.size());
        current_frame += fill_to_frame;
    }

    float value = default_value;
    size_t number_of_skiped_events = 0;
    (void)number_of_skiped_events;


    // TODO clamp values between min and mix

    return value;

}

}
