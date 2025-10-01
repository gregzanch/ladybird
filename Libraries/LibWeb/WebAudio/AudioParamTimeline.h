/*
 * Copyright (c) 2025, Greg Zanchelli <zanchelli.greg@gmail.com>.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <LibWeb/WebIDL/ExceptionOr.h>
#include <LibJS/Forward.h>

namespace Web::WebAudio {

// AudioParamTimeline essentially is the automation graph for AudioParams
class AudioParamTimeline {
public:

    AudioParamTimeline() = default;

    WebIDL::ExceptionOr<void> set_value_at_time(float value, double start_time);
    WebIDL::ExceptionOr<void> linear_ramp_to_value_at_time(float value, double end_time);
    // WebIDL::ExceptionOr<void> exponential_ramp_to_value_at_time(float value, double end_time);
    // WebIDL::ExceptionOr<void> set_target_at_time(float target, double start_time, float time_constant);
    // WebIDL::ExceptionOr<void> set_value_curve_at_time(Span<float> values, double start_time, double duration);
    // WebIDL::ExceptionOr<void> cancel_scheduled_values(double cancel_time);
    // WebIDL::ExceptionOr<void> cancel_and_hold_at_time(double cancel_time);

    Optional<float> value_for_context_time(BaseAudioContext& context, float default_value, float min_value, float max_value);

    // Given the time range, calculates parameter values into the `values` buffer
    // and returns the last parameter value calculated for "values" or the `default_value` if none were calculated.
    // `control_rate` is the rate (number per second) at which parameter values will be calculated.
    // It should equal `sample_rate` for sample-accurate parameter changes, and otherwise will usually match
    // the render quantum size such that the parameter value changes once per render quantum.
    float values_for_frame_range(size_t start_frame, size_t end_frame, float default_value, float min_value, float max_value, Span<float> values, double sample_rate, double control_rate);


private:

    class AudioParamEvent {
    public:
        enum Type : u8 {
            SetValueAtTime,
            LinearRampToValueAtTime,
            // ExponentialRampToValueAtTime,
            // SetTargetAtTime,
            // SetValueCurveAtTime,
            // CancelScheduledValues,
            // CancelAndHoldAtTime,
        };
        
        AudioParamEvent(Type type, float value, double time)
            : m_type(type)
            , m_value(value)
            , m_time(time)
        {
        };
        
        static AudioParamEvent create_set_value_at_time_event(float value, double start_time);
        static AudioParamEvent create_linear_ramp_to_value_at_time_event(float value, double end_time);
        // static AudioParamEvent create_exponential_ramp_to_value_at_time_event(float value, double end_time);
        // static AudioParamEvent create_set_target_at_time_event(float target, double start_time, float time_constant);
        // static AudioParamEvent create_set_value_curve_at_time_event(Span<float> values, double start_time, double duration);
        // static AudioParamEvent create_cancel_scheduled_values_event(double cancel_time);
        // static AudioParamEvent create_cancel_and_hold_at_time_event(double cancel_time);
        
        Type type() const { return m_type; }
        float value() const { return m_value; }
        double time() const { return m_time; }
        
    private:
        Type m_type;
        float m_value;
        double m_time;
    };

    Vector<AudioParamEvent> m_event_list;

    WebIDL::ExceptionOr<void> insert_event(AudioParamEvent&&);
};

}
