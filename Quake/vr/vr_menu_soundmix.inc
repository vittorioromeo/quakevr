// vr_menu_soundmix.inc -- Debug > Sound Mixer (a development build): each sound category's loudness (its tunable,
// vr_soundmix_<id>, kept in tunables.cfg), Mute, Solo, Play an example, and its meter: the loudest of its sounds at
// your ear in the last second. Flat and in VR (the menu's own rows). vr_soundmix.hpp; docs/vr-port/SOUND_MIX.md.
// Included by vr_menu_pages_debug.cpp, after vr_menu_tunables.inc (tunableItem).

#ifndef QVR_RELEASE

[[nodiscard]] const char* soundMixMeterText(int c)
{
    const float m = soundmix::meterDb(c);
    if (m <= -100.f)
    {
        return va("   meter: -");
    }
    const int bars = za::clamp(static_cast<int>((m + 48.f) / 3.f), 0, 16); // (a bar each 3 dB from -48)
    char      bar[17];
    for (int i = 0; i < 16; i++)
    {
        bar[i] = i < bars ? '|' : '.';
    }
    bar[16] = 0;
    return va("   meter: %s %.0f dB", bar, m);
}

[[nodiscard]] const char* soundMixHelp(int c)
{
    return va(
        "%s: %s. Mute: not heard; Solo: only the soloed categories heard (neither kept); Play: one of its sounds. "
        "The meter: the loudest of its sounds at your ear in the last second (0 dB: a full-scale sound at full "
        "volume). Console: vr_soundmix_set %s <dB>, vr_soundmix_list.",
        soundmix::label(c),
        soundmix::help(c),
        soundmix::id(c));
}

[[nodiscard]] const char* soundMixButtonsText(int)
{
    return "";
}

[[nodiscard]] const char* soundMixButtonLabel(int c, int b)
{
    return b == 0   ? (soundmix::muted(c) ? "Unmute" : "Mute")
           : b == 1 ? (soundmix::soloed(c) ? "Unsolo" : "Solo")
                    : "Play";
}

[[nodiscard]] bool soundMixButtonDim(int, int)
{
    return false;
}

[[nodiscard]] int soundMixButtonTint(int c, int b)
{
    return b == 0 && soundmix::muted(c) ? 2 : b == 1 && soundmix::soloed(c) ? 1 : 0;
}

void soundMixButtonPress(int c, int b)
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

[[nodiscard]] int soundMixMark(int c)
{
    return soundmix::muted(c) ? 2 : soundmix::soloed(c) ? 1 : 0;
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
    za::Vector<Item> items{
        info([]() -> const char* { return "Each kind of sound's loudness, in dB (0: as made). Kept in tunables.cfg."; }),
        action("Reset All (0 dB, None Muted or Soloed)", soundMixResetAll).help("Every category back to 0 dB, Mute and Solo off."),
    };
    for (int c = 0; c < soundmix::CategoryCount; c++)
    {
        items.pushBack(header(soundmix::label(c)));
        items.pushBack(tunableItem(soundmix::tunable(c))); // (its help: its row's, vr_tunables_rows.inc)
        Item r        = row(soundMixMeterText, soundMixHelp, nullptr, c, -1);
        r.markArg     = soundMixMark;
        r.buttons     = 3;
        r.buttonPress = soundMixButtonPress;
        r.buttonDim   = soundMixButtonDim;
        items.pushBack(r);
        Item b        = row(soundMixButtonsText, soundMixHelp, nullptr, c, -1);
        b.partOf      = 1;
        b.buttons     = 3;
        b.buttonLabel = soundMixButtonLabel;
        b.buttonDim   = soundMixButtonDim;
        b.buttonTint  = soundMixButtonTint;
        items.pushBack(b);
    }
    return items;
}

#endif
