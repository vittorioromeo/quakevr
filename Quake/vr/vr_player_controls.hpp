// Durable player choices owned by the local client. Each owner supplies
// a pair of codecs. Input edges and held keys always come from live input.
#pragma once

#include "vr_savefx.hpp"

namespace qvr
{
namespace chainsaw
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace chainsaw
namespace flatplay
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace flatplay
namespace flatmove
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace flatmove
namespace flatsight
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace flatsight
namespace seated
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace seated
namespace bullettime
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace bullettime
namespace gearlights
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace gearlights
namespace input
{
void saveControls(savefx::Writer&);
void restoreControls(savefx::Reader&);
} // namespace input

namespace savefx
{
struct Control
{
    enum Mode
    {
        Flat,
        Headset,
        Both
    };
    Section tag;
    Mode    mode;
    void (&save)(Writer&);
    void (&restore)(Reader&);

    bool applies(bool flat) const
    {
        return mode == Both || mode == (flat ? Flat : Headset);
    }
};

inline constexpr Control controls[]{
    {Section::Prone, Control::Flat, flatplay::saveControls, flatplay::restoreControls},
    {Section::Lean, Control::Flat, flatmove::saveControls, flatmove::restoreControls},
    {Section::Aim, Control::Flat, flatsight::saveControls, flatsight::restoreControls},
    {Section::Crouch, Control::Headset, seated::saveControls, seated::restoreControls},
    {Section::BulletTime, Control::Both, bullettime::saveControls, bullettime::restoreControls},
    {Section::GearLights, Control::Both, gearlights::saveControls, gearlights::restoreControls},
    {Section::Sprint, Control::Both, input::saveControls, input::restoreControls},
    {Section::SawCord, Control::Both, chainsaw::saveControls, chainsaw::restoreControls},
};
} // namespace savefx
} // namespace qvr
