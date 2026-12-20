// vr_menu_soundmix.inc -- Debug > Sound Mixer (a development build): each sound category's loudness (its tunable,
// vr_soundmix_<id>, kept in tunables.cfg), Mute, Solo, Play an example, and its meter: the loudest of its sounds at
// your ear in the last second. Flat and in VR (the menu's own rows). vr_soundmix.hpp; docs/vr-port/SOUND_MIX.md.
// Included by vr_menu_pages_debug.cpp, after vr_menu_tunables.inc (tunableItem).

#ifndef QVR_RELEASE

// One row a category, all 15 on one screen: M (Mute, red while on), S (Solo, green), P (Play an example), the meter
// (the category's own loudest sound at your ear over the last second, -48..0 dB; red near full scale), its short name
// and its dB slider (the tunable's stand-in). Enter / A on a row plays its example.
constexpr const char* soundMixShort[soundmix::CategoryCount] = {
    "Guns",
    "Enemy Fire",
    "Explosions",
    "Impacts",
    "Monsters",
    "Body",
    "Handling",
    "Items",
    "World",
    "Ambient",
    "Weather",
    "Physics",
    "Interface",
    "Voice Chat",
    "Doom",
};

[[nodiscard]] const char* soundMixHelp(int c)
{
    const float m = soundmix::meterDb(c);
    return va(
        "%s: %s. M: mute; S: solo (only the soloed heard; neither kept); P or Enter / A: play one of its sounds. "
        "Its meter: %s (its own loudest sound at your ear in the last second). Console: vr_soundmix_set %s <dB>.",
        soundmix::label(c),
        soundmix::help(c),
        m <= -100.f ? "silent" : va("%.0f dB", m),
        soundmix::id(c));
}

[[nodiscard]] const char* soundMixToggleLabel(int, int b)
{
    return b == 0 ? "M" : b == 1 ? "S" : "P";
}

[[nodiscard]] int soundMixToggleTint(int c, int b)
{
    return b == 0 && soundmix::muted(c) ? 3 : b == 1 && soundmix::soloed(c) ? 1 : 0;
}

void soundMixTogglePress(int c, int b)
{
    if (b == 0)
    {
        soundmix::setMuted(c, !soundmix::muted(c));
    }
    else if (b == 1)
    {
        soundmix::setSoloed(c, !soundmix::soloed(c));
    }
    else if (!soundmix::play(c))
    {
        Con_Printf("Sound Mixer: no %s sound loaded to play\n", soundmix::id(c));
    }
}

[[nodiscard]] float soundMixMeter(int c)
{
    return (soundmix::meterDb(c) + 48.f) / 48.f; // (-48 dB empty, 0 dB full)
}

void soundMixResetAll()
{
    for (int c = 0; c < soundmix::CategoryCount; c++)
    {
        soundmix::setDb(c, 0.f);
        soundmix::setMuted(c, false);
        soundmix::setSoloed(c, false);
    }
}

[[nodiscard]] za::Vector<Item> pageSoundMixer()
{
    tunablesMakeHelp(); // (tunableItem's help: made once, as the Tunables page makes it)
    za::Vector<Item> items{
        action("Reset All", soundMixResetAll).help("Every category back to 0 dB, Mute and Solo off."),
        info([]() -> const char* { return "M mute S solo P play, the meter, dB"; }),
    };
    for (int c = 0; c < soundmix::CategoryCount; c++)
    {
        Item r        = tunableItem(soundmix::tunable(c));
        r.label       = soundMixShort[c];
        r.arg         = c;
        r.helpArg     = soundMixHelp;
        r.toggles     = 3;
        r.toggleLabel = soundMixToggleLabel;
        r.toggleTint  = soundMixToggleTint;
        r.togglePress = soundMixTogglePress;
        r.meter       = soundMixMeter;
        items.pushBack(r);
    }
    return items;
}

#endif
