// SPDX-License-Identifier: AGPL-3.0-or-later
// Original AudIO four-slot insert model with the two Airwindows processors
// already validated by the Windows prototype.
#include <set>
#include <stdexcept>
#include "airwindows/audioeffectx.h"
#define __audioeffect__
namespace awlow {
#include "airwindows/src/Lowpass/Lowpass.h"
#include "airwindows/src/Lowpass/Lowpass.cpp"
#include "airwindows/src/Lowpass/LowpassProc.cpp"
} // namespace awlow
namespace awdrive {
#include "airwindows/src/PurestDrive/PurestDrive.h"
#include "airwindows/src/PurestDrive/PurestDrive.cpp"
#include "airwindows/src/PurestDrive/PurestDriveProc.cpp"
} // namespace awdrive
namespace awhighpass {
#include "airwindows/src/Highpass/Highpass.h"
#include "airwindows/src/Highpass/Highpass.cpp"
#include "airwindows/src/Highpass/HighpassProc.cpp"
} // namespace awhighpass
namespace awisolator {
#include "airwindows/src/Isolator/Isolator.h"
#include "airwindows/src/Isolator/Isolator.cpp"
#include "airwindows/src/Isolator/IsolatorProc.cpp"
} // namespace awisolator
namespace awtube2 {
#include "airwindows/src/Tube2/Tube2.h"
#include "airwindows/src/Tube2/Tube2.cpp"
#include "airwindows/src/Tube2/Tube2Proc.cpp"
} // namespace awtube2
namespace awmojo {
#include "airwindows/src/Mojo/Mojo.h"
#include "airwindows/src/Mojo/Mojo.cpp"
#include "airwindows/src/Mojo/MojoProc.cpp"
} // namespace awmojo
namespace awdrumslam {
#include "airwindows/src/DrumSlam/DrumSlam.h"
#include "airwindows/src/DrumSlam/DrumSlam.cpp"
#include "airwindows/src/DrumSlam/DrumSlamProc.cpp"
} // namespace awdrumslam
namespace awbuttercomp2 {
#include "airwindows/src/ButterComp2/ButterComp2.h"
#include "airwindows/src/ButterComp2/ButterComp2.cpp"
#include "airwindows/src/ButterComp2/ButterComp2Proc.cpp"
} // namespace awbuttercomp2
namespace awsoftgate {
#include "airwindows/src/SoftGate/SoftGate.h"
#include "airwindows/src/SoftGate/SoftGate.cpp"
#include "airwindows/src/SoftGate/SoftGateProc.cpp"
} // namespace awsoftgate
namespace awchorus {
#include "airwindows/src/Chorus/Chorus.h"
#include "airwindows/src/Chorus/Chorus.cpp"
#include "airwindows/src/Chorus/ChorusProc.cpp"
} // namespace awchorus
namespace awstarchild {
#include "airwindows/src/StarChild/StarChild.h"
#include "airwindows/src/StarChild/StarChild.cpp"
#include "airwindows/src/StarChild/StarChildProc.cpp"
} // namespace awstarchild
namespace awreverb {
#include "airwindows/src/Reverb/Reverb.h"
#include "airwindows/src/Reverb/Reverb.cpp"
#include "airwindows/src/Reverb/ReverbProc.cpp"
} // namespace awreverb
namespace awloud {
#include "airwindows/src/Loud/Loud.h"
#include "airwindows/src/Loud/Loud.cpp"
#include "airwindows/src/Loud/LoudProc.cpp"
} // namespace awloud
namespace awmackity {
#include "airwindows/src/Mackity/Mackity.h"
#include "airwindows/src/Mackity/Mackity.cpp"
#include "airwindows/src/Mackity/MackityProc.cpp"
} // namespace awmackity
namespace awbaxandall2 {
#include "airwindows/src/Baxandall2/Baxandall2.h"
#include "airwindows/src/Baxandall2/Baxandall2.cpp"
#include "airwindows/src/Baxandall2/Baxandall2Proc.cpp"
} // namespace awbaxandall2
namespace awbiquad2 {
#include "airwindows/src/Biquad2/Biquad2.h"
#include "airwindows/src/Biquad2/Biquad2.cpp"
#include "airwindows/src/Biquad2/Biquad2Proc.cpp"
} // namespace awbiquad2
namespace awpressure5 {
#include "airwindows/src/Pressure5/Pressure5.h"
#include "airwindows/src/Pressure5/Pressure5.cpp"
#include "airwindows/src/Pressure5/Pressure5Proc.cpp"
} // namespace awpressure5
namespace awpop2 {
#include "airwindows/src/Pop2/Pop2.h"
#include "airwindows/src/Pop2/Pop2.cpp"
#include "airwindows/src/Pop2/Pop2Proc.cpp"
} // namespace awpop2
namespace awautopan {
#include "airwindows/src/AutoPan/AutoPan.h"
#include "airwindows/src/AutoPan/AutoPan.cpp"
#include "airwindows/src/AutoPan/AutoPanProc.cpp"
} // namespace awautopan
namespace awchorusensemble {
#include "airwindows/src/ChorusEnsemble/ChorusEnsemble.h"
#include "airwindows/src/ChorusEnsemble/ChorusEnsemble.cpp"
#include "airwindows/src/ChorusEnsemble/ChorusEnsembleProc.cpp"
} // namespace awchorusensemble
namespace awpurestecho {
#include "airwindows/src/PurestEcho/PurestEcho.h"
#include "airwindows/src/PurestEcho/PurestEcho.cpp"
#include "airwindows/src/PurestEcho/PurestEchoProc.cpp"
} // namespace awpurestecho
namespace awtapedelay2 {
#include "airwindows/src/TapeDelay2/TapeDelay2.h"
#include "airwindows/src/TapeDelay2/TapeDelay2.cpp"
#include "airwindows/src/TapeDelay2/TapeDelay2Proc.cpp"
} // namespace awtapedelay2
namespace awchamber2 {
#include "airwindows/src/Chamber2/Chamber2.h"
#include "airwindows/src/Chamber2/Chamber2.cpp"
#include "airwindows/src/Chamber2/Chamber2Proc.cpp"
} // namespace awchamber2
namespace awgalactic {
#include "airwindows/src/Galactic/Galactic.h"
#include "airwindows/src/Galactic/Galactic.cpp"
#include "airwindows/src/Galactic/GalacticProc.cpp"
} // namespace awgalactic
namespace awderez2 {
#include "airwindows/src/DeRez2/DeRez2.h"
#include "airwindows/src/DeRez2/DeRez2.cpp"
#include "airwindows/src/DeRez2/DeRez2Proc.cpp"
} // namespace awderez2
namespace awbitglitter {
#include "airwindows/src/BitGlitter/BitGlitter.h"
#include "airwindows/src/BitGlitter/BitGlitter.cpp"
#include "airwindows/src/BitGlitter/BitGlitterProc.cpp"
} // namespace awbitglitter
namespace awpurestgain {
#include "airwindows/src/PurestGain/PurestGain.h"
#include "airwindows/src/PurestGain/PurestGain.cpp"
#include "airwindows/src/PurestGain/PurestGainProc.cpp"
} // namespace awpurestgain
namespace aweverytrim {
#include "airwindows/src/EveryTrim/EveryTrim.h"
#include "airwindows/src/EveryTrim/EveryTrim.cpp"
#include "airwindows/src/EveryTrim/EveryTrimProc.cpp"
} // namespace aweverytrim
namespace awglitchshifter {
#include "airwindows/src/GlitchShifter/GlitchShifter.h"
#include "airwindows/src/GlitchShifter/GlitchShifter.cpp"
#include "airwindows/src/GlitchShifter/GlitchShifterProc.cpp"
} // namespace awglitchshifter
namespace awtremosquare {
#include "airwindows/src/TremoSquare/TremoSquare.h"
#include "airwindows/src/TremoSquare/TremoSquare.cpp"
#include "airwindows/src/TremoSquare/TremoSquareProc.cpp"
} // namespace awtremosquare
namespace awfracture {
#include "airwindows/src/Fracture/Fracture.h"
#include "airwindows/src/Fracture/Fracture.cpp"
#include "airwindows/src/Fracture/FractureProc.cpp"
} // namespace awfracture
#undef __audioeffect__

static AudIO::ObjectFactoryRegistration<awlow::Lowpass> registerLowpass("Lowpass", 1, "AirWindows", "Plugin", "Filter");
static AudIO::ObjectFactoryRegistration<awdrive::PurestDrive> registerPurestDrive("PurestDrive", 1, "AirWindows", "Plugin", "Saturation");
static AudIO::ObjectFactoryRegistration<awhighpass::Highpass> registerHighpass("Highpass", 1, "AirWindows", "Plugin", "Filter");
static AudIO::ObjectFactoryRegistration<awisolator::Isolator> registerIsolator("Isolator", 1, "AirWindows", "Plugin", "Filter");
static AudIO::ObjectFactoryRegistration<awtube2::Tube2> registerTube2("Tube2", 1, "AirWindows", "Plugin", "Saturation");
static AudIO::ObjectFactoryRegistration<awmojo::Mojo> registerMojo("Mojo", 1, "AirWindows", "Plugin", "Saturation");
static AudIO::ObjectFactoryRegistration<awdrumslam::DrumSlam> registerDrumSlam("DrumSlam", 1, "AirWindows", "Plugin", "Dynamics");
static AudIO::ObjectFactoryRegistration<awbuttercomp2::ButterComp2> registerButterComp2("ButterComp2", 1, "AirWindows", "Plugin",
                                                                                        "Dynamics");
static AudIO::ObjectFactoryRegistration<awsoftgate::SoftGate> registerSoftGate("SoftGate", 1, "AirWindows", "Plugin", "Dynamics");
static AudIO::ObjectFactoryRegistration<awchorus::Chorus> registerChorus("Chorus", 1, "AirWindows", "Plugin", "Ambience");
static AudIO::ObjectFactoryRegistration<awstarchild::StarChild> registerStarChild("StarChild", 1, "AirWindows", "Plugin", "Ambience");
static AudIO::ObjectFactoryRegistration<awreverb::Reverb> registerReverb("Reverb", 1, "AirWindows", "Plugin", "Reverb");
static AudIO::ObjectFactoryRegistration<awloud::Loud> registerLoud("Loud", 1, "AirWindows", "Plugin", "Distortion");
static AudIO::ObjectFactoryRegistration<awmackity::Mackity> registerMackity("Mackity", 1, "AirWindows", "Plugin", "Distortion");
static AudIO::ObjectFactoryRegistration<awbaxandall2::Baxandall2> registerBaxandall2("Baxandall2", 1, "AirWindows", "Plugin", "EQ");
static AudIO::ObjectFactoryRegistration<awbiquad2::Biquad2> registerBiquad2("Biquad2", 1, "AirWindows", "Plugin", "Filter");
static AudIO::ObjectFactoryRegistration<awpressure5::Pressure5> registerPressure5("Pressure5", 1, "AirWindows", "Plugin", "Dynamics");
static AudIO::ObjectFactoryRegistration<awpop2::Pop2> registerPop2("Pop2", 1, "AirWindows", "Plugin", "Dynamics");
static AudIO::ObjectFactoryRegistration<awautopan::AutoPan> registerAutoPan("AutoPan", 1, "AirWindows", "Plugin", "Modulation");
static AudIO::ObjectFactoryRegistration<awchorusensemble::ChorusEnsemble> registerChorusEnsemble("ChorusEnsemble", 1, "AirWindows",
                                                                                                 "Plugin", "Modulation");
static AudIO::ObjectFactoryRegistration<awpurestecho::PurestEcho> registerPurestEcho("PurestEcho", 1, "AirWindows", "Plugin", "Delay");
static AudIO::ObjectFactoryRegistration<awtapedelay2::TapeDelay2> registerTapeDelay2("TapeDelay2", 1, "AirWindows", "Plugin", "Delay");
static AudIO::ObjectFactoryRegistration<awchamber2::Chamber2> registerChamber2("Chamber2", 1, "AirWindows", "Plugin", "Reverb");
static AudIO::ObjectFactoryRegistration<awgalactic::Galactic> registerGalactic("Galactic", 1, "AirWindows", "Plugin", "Reverb");
static AudIO::ObjectFactoryRegistration<awderez2::DeRez2> registerDeRez2("DeRez2", 1, "AirWindows", "Plugin", "Lo-Fi");
static AudIO::ObjectFactoryRegistration<awbitglitter::BitGlitter> registerBitGlitter("BitGlitter", 1, "AirWindows", "Plugin", "Lo-Fi");
static AudIO::ObjectFactoryRegistration<awpurestgain::PurestGain> registerPurestGain("PurestGain", 1, "AirWindows", "Plugin",
                                                                                     "Utility / Gain");
static AudIO::ObjectFactoryRegistration<aweverytrim::EveryTrim> registerEveryTrim("EveryTrim", 1, "AirWindows", "Plugin", "Utility / Gain");
static AudIO::ObjectFactoryRegistration<awglitchshifter::GlitchShifter> registerGlitchShifter("GlitchShifter", 1, "AirWindows", "Plugin",
                                                                                              "Pitch / Glitch");
static AudIO::ObjectFactoryRegistration<awtremosquare::TremoSquare> registerTremoSquare("TremoSquare", 1, "AirWindows", "Plugin",
                                                                                        "Rhythmic");
static AudIO::ObjectFactoryRegistration<awfracture::Fracture> registerFracture("Fracture", 1, "AirWindows", "Plugin", "Creative");

struct PadEffects : public AudIO::DawInserts {
    static_assert(lab::InsertSlots == AudIO::DawInserts::MAX_INSERTS, "KICK insert count changed");
    std::array<lab::InsertEffect, lab::InsertSlots> types{};
    explicit PadEffects(const lab::PadEdit& edit) {
        for (int slot = 0; slot < lab::InsertSlots; ++slot) {
            types[slot] = edit.inserts[slot].effect;
            if (types[slot] != lab::InsertEffect::None && addEffect(lab::insertEffectName(types[slot]), slot))
                throw std::runtime_error("Effet AudIO introuvable.");
        }
        sync(edit);
        prepareToPlay(lab::Rate, lab::Block);
    }
    void sync(const lab::PadEdit& edit) {
        setBypassAllEffects(edit.insertsBypass);
        for (int slot = 0; slot < lab::InsertSlots; ++slot) {
            setEffectBypass(slot, edit.inserts[slot].bypass);
            int count = lab::insertParameterCount(edit.inserts[slot].effect);
            for (int parameter = 0; parameter < count; ++parameter)
                setEffectParameter(slot, parameter, float(edit.inserts[slot].parameters[parameter]));
        }
    }
    int tailBlocks() const {
        int result = 32;
        for (auto type : types)
            for (const auto& info : lab::insertEffectCatalog())
                if (type == info.effect) result = std::max(result, info.tailBlocks);
        return result;
    }
    void render(AudIO::Buffer<float>& buffer) { process(buffer); }
};

// Per-track filter (Elektron FLTR page): zero-delay state-variable filter with its own envelope.
struct VoiceFilter {
    int type = 0; // 0 low-pass 4 poles, 1 low-pass 2, 2 high-pass, 3 band-pass, 4 notch
    double freq = 1, reso = 0, attack = 0, decay = .4, sustain = 0, release = .2, depth = .5;
    bool neutral() const { return type <= 1 && freq >= .999 && std::abs(depth - .5) < .001; }
};
class PadPlayback : public AudIO::AudioPlayback {
public:
    lab::PadEdit edit;
    VoiceFilter filter;
    const AudioFile<float>* nextOverride = nullptr; // sample lock for the next trigger
    const AudioFile<float>* currentOverride = nullptr;
    double projectTempo = 120;
    std::unique_ptr<PadEffects> effects = std::make_unique<PadEffects>(edit);
    void trigger(double transpose = 0, double velocity = 1., bool reverse = false) {
        const double tempoRatio = edit.loopSync ? projectTempo / std::clamp(edit.sourceBpm, 40., 240.) : 1.;
        setSlice(edit.start, edit.end, std::pow(2., (edit.semitones + transpose) / 12.) * tempoRatio, edit.fadeMs);
        setReverse(reverse);
        velocityGain = std::clamp(velocity, 0., 1.);
        // Pads are one-shots. Looping must only ever be enabled by a future,
        // explicit KICK loop mode, never by importing or auditioning a WAV.
        setLooping(false);
        gain = edit.gain; // TRIG: every trig starts at its own (possibly locked) level.
        setStartDelay(nextStartDelay);
        nextStartDelay = 0;
        setOverride(nextOverride);
        currentOverride = nextOverride;
        nextOverride = nullptr;
        play(true);
        tail = effects->tailBlocks();
        filterEnvelope = filter.attack <= 0 ? 1. : 0.;
        filterStage = filter.attack <= 0 ? 1 : 0;
        envelope = edit.attack <= 0 ? 1. : 0.;
        envelopeStage = edit.attack <= 0 ? (edit.decay <= 0 ? EnvelopeStage::Sustain : EnvelopeStage::Decay) : EnvelopeStage::Attack;
    }
    void release() {
        filterStage = 3;
        if (envelopeStage == EnvelopeStage::Idle || envelopeStage == EnvelopeStage::Release) return;
        if (edit.release <= 0) {
            envelope = 0;
            envelopeStage = EnvelopeStage::Idle;
            AudIO::AudioPlayback::stop();
            tail = effects->tailBlocks();
            return;
        }
        releaseStep = envelope / (std::max(.0001, edit.release * edit.release * 4.) * lab::Rate);
        envelopeStage = EnvelopeStage::Release;
    }
    void stop() {
        AudIO::AudioPlayback::stop();
        tail = 0;
        envelope = 0;
        envelopeStage = EnvelopeStage::Idle;
    }
    void resetMix() {
        gain = edit.gain;
        tail = 0;
        envelope = 0;
        envelopeStage = EnvelopeStage::Idle;
    }
    // Plugin multi-out: the last block of this pad, and whether it leaves the main mix.
    bool direct = false;
    uint32_t nextStartDelay = 0; // frames before the next trigger sounds (sample-accurate sequencing)
    std::array<std::array<float, lab::Block>, 2> capture{};
    void setTrackMix(double levelValue, double panValue) {
        trackLevel = std::clamp(levelValue, 0., 1.);
        trackPan = std::clamp(panValue, -1., 1.);
    }
    float outputPeak() const { return meterPeak; }

protected:
    void process(AudIO::Buffer<float>& buffer) override {
        AudIO::AudioPlayback::process(buffer);
        const bool envelopeWasRunning = envelopeStage != EnvelopeStage::Idle;
        float* out[2] = {buffer.getOutputBuffer(0), buffer.getOutputBuffer(1)};
        if (!filter.neutral() && (isPlaying() || envelopeWasRunning))
            runFilter(out);
        else {
            for (auto& stage : state)
                for (auto& v : stage) v = 0;
        }
        for (int n = 0; n < lab::Block; ++n) {
            advanceEnvelope();
            for (int c = 0; c < 2; ++c) out[c][n] = float(out[c][n] * envelope);
        }
        const bool sounded = isPlaying() || envelopeWasRunning;
        if (!isPlaying() && envelopeStage != EnvelopeStage::Release) {
            envelope = 0;
            envelopeStage = EnvelopeStage::Idle;
        }
        if (sounded)
            tail = effects->tailBlocks();
        else if (tail > 0)
            --tail;
        if (tail > 0) effects->render(buffer);
        const double left = trackLevel * (trackPan > 0 ? 1. - trackPan : 1.);
        const double right = trackLevel * (trackPan < 0 ? 1. + trackPan : 1.);
        meterPeak = 0;
        for (int n = 0; n < lab::Block; ++n) {
            gain += (edit.gain - gain) * .004;
            out[0][n] = (tail > 0 || sounded) ? float(out[0][n] * gain * velocityGain * left) : 0.f;
            out[1][n] = (tail > 0 || sounded) ? float(out[1][n] * gain * velocityGain * right) : 0.f;
            meterPeak = std::max(meterPeak, std::max(std::abs(out[0][n]), std::abs(out[1][n])));
        }
        for (int c = 0; c < 2; ++c) {
            std::copy(out[c], out[c] + lab::Block, capture[size_t(c)].begin());
            if (direct) std::fill(out[c], out[c] + lab::Block, 0.f);
        }
    }

private:
    enum class EnvelopeStage { Idle, Attack, Decay, Sustain, Release };
    void advanceEnvelope() {
        if (envelopeStage == EnvelopeStage::Attack) {
            envelope += 1. / (std::max(.0001, edit.attack * edit.attack * 2.) * lab::Rate);
            if (envelope >= 1.) {
                envelope = 1.;
                envelopeStage = edit.decay <= 0 ? EnvelopeStage::Sustain : EnvelopeStage::Decay;
            }
        } else if (envelopeStage == EnvelopeStage::Decay) {
            // With SUSTAIN at 100 %, DECAY is a one-shot fade to silence (Elektron AMP style); below, classic ADSR.
            const double target = sustainLevel();
            envelope -= (1. - target) / (std::max(.0001, edit.decay * edit.decay * 2.) * lab::Rate);
            if (envelope <= target) {
                envelope = target;
                envelopeStage = EnvelopeStage::Sustain;
            }
        } else if (envelopeStage == EnvelopeStage::Sustain)
            envelope = edit.decay > 0 ? sustainLevel() : std::clamp(edit.sustain, 0., 1.);
        else if (envelopeStage == EnvelopeStage::Release) {
            envelope -= releaseStep;
            if (envelope <= 0) {
                envelope = 0;
                envelopeStage = EnvelopeStage::Idle;
                AudIO::AudioPlayback::stop();
            }
        }
    }
    // Andrew Simper's SVF (trapezoidal integration): stable under fast modulation.
    void runFilter(float* out[2]) {
        const double k = 2. - 1.96 * std::clamp(filter.reso, 0., 1.);
        double a1 = 0, a2 = 0, a3 = 0;
        for (int n = 0; n < lab::Block; ++n) {
            if (filterStage == 0) {
                filterEnvelope += 1. / (std::max(.0001, filter.attack * filter.attack * 2.) * lab::Rate);
                if (filterEnvelope >= 1.) {
                    filterEnvelope = 1.;
                    filterStage = 1;
                }
            } else if (filterStage == 1) {
                const double target = std::clamp(filter.sustain, 0., 1.);
                filterEnvelope -= (1. - target) / (std::max(.0001, filter.decay * filter.decay * 2.) * lab::Rate);
                if (filterEnvelope <= target) {
                    filterEnvelope = target;
                    filterStage = 2;
                }
            } else if (filterStage == 2)
                filterEnvelope = std::clamp(filter.sustain, 0., 1.);
            else if (filterStage == 3) {
                filterEnvelope -= 1. / (std::max(.0001, filter.release * filter.release * 4.) * lab::Rate);
                if (filterEnvelope < 0) filterEnvelope = 0;
            }
            if ((n & 7) == 0) {
                const double position = std::clamp(filter.freq + (filter.depth * 2. - 1.) * filterEnvelope, 0., 1.);
                const double hz = std::min(20. * std::pow(1000., position), lab::Rate * .45);
                const double g = std::tan(3.141592653589793 * hz / lab::Rate);
                a1 = 1. / (1. + g * (g + k));
                a2 = g * a1;
                a3 = g * a2;
            }
            for (int c = 0; c < 2; ++c) {
                double input = out[c][n];
                for (int stage = 0; stage < (filter.type == 0 ? 2 : 1); ++stage) {
                    double& ic1 = state[size_t(stage)][size_t(c * 2)];
                    double& ic2 = state[size_t(stage)][size_t(c * 2 + 1)];
                    const double v3 = input - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
                    ic1 = 2. * v1 - ic1;
                    ic2 = 2. * v2 - ic2;
                    switch (filter.type) {
                    case 2: input = input - k * v1 - v2; break;
                    case 3: input = v1; break;
                    case 4: input = input - k * v1; break;
                    default: input = v2; break;
                    }
                }
                out[c][n] = float(input);
            }
        }
    }
    std::array<std::array<double, 4>, 2> state{};
    double filterEnvelope = 0;
    int filterStage = 2;
    double sustainLevel() const {
        const double s = std::clamp(edit.sustain, 0., 1.);
        return s >= .999 ? 0. : s;
    }
    double gain = 1;
    double trackLevel = 1, trackPan = 0, velocityGain = 1;
    double envelope = 0, releaseStep = 0;
    float meterPeak = 0;
    EnvelopeStage envelopeStage = EnvelopeStage::Idle;
    int tail = 0;
};
