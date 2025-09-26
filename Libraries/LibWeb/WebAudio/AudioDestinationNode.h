/*
 * Copyright (c) 2024, Shannon Booth <shannon@serenityos.org>
 * Copyright (c) 2024, Bar Yemini <bar.ye651@gmail.com>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <LibWeb/Bindings/AudioDestinationNodePrototype.h>
#include <LibWeb/WebAudio/AudioNode.h>
#include <LibWeb/WebIDL/Types.h>

namespace Web::WebAudio {

class BaseAudioContext;

// https://webaudio.github.io/web-audio-api/#AudioDestinationNode
class AudioDestinationNode : public AudioNode {
    WEB_PLATFORM_OBJECT(AudioDestinationNode, AudioNode);
    GC_DECLARE_ALLOCATOR(AudioDestinationNode);

public:
    virtual ~AudioDestinationNode() override;

    WebIDL::UnsignedLong max_channel_count();
    WebIDL::UnsignedLong number_of_inputs() override { return 1; }
    WebIDL::UnsignedLong number_of_outputs() override { return 1; }
    WebIDL::ExceptionOr<void> set_channel_count(WebIDL::UnsignedLong) override;

    static WebIDL::ExceptionOr<GC::Ref<AudioDestinationNode>> construct_impl(JS::Realm& realm, GC::Ref<BaseAudioContext> context, WebIDL::UnsignedLong channel_count = 2);

    size_t current_sample_frame() const { return m_current_sample_frame; }
    float sample_rate() const { return m_sample_rate; }
    double current_time() const { return current_sample_frame() / static_cast<double>(sample_rate()); }

protected:
    AudioDestinationNode(JS::Realm&, GC::Ref<BaseAudioContext>, WebIDL::UnsignedLong channel_count);

    virtual void initialize(JS::Realm&) override;
    virtual void visit_edges(Cell::Visitor&) override;

private:
    // Counts the number of sample-frames processed by the destination.
    Atomic<size_t> m_current_sample_frame { 0 };
    float m_sample_rate;
};

}
