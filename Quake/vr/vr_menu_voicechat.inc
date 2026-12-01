// vr_menu_voicechat.inc -- the Voice Chat page (Options > Voice Chat; MP_PLAN.md, B10v
// part 2): your voice, the voices you hear, and a row for each other player (mute, his volume, who talks).
// Included in vr_menu.cpp, so it shares that file's (anonymous-namespace) state.

unsigned long long voicePlayersBuilt = ~0ull; // the players the page was built for (voicechat::players())
// seat-shared: the PC's capture devices (the menus: phase 9)
unsigned voiceDevicesBuilt = ~0u; // the capture devices the page was built for (voicechat::deviceGeneration())

void showVoiceDevice(); // (vr_menu.cpp, with the other wrappers: Microphone shown as vr_note_device is now)

constexpr float voiceVolumeStep = 0.25f;

[[nodiscard]] const char* voicePlayerRow(int slot)
{
    return voicechat::playerLine(slot);
}

[[nodiscard]] const char* voicePlayerHelp(int)
{
    return "Mute: his voice not played (he is still sent to the others). Quieter and Louder: his voice alone, 0 to 400% "
           "(on top of Voices' Volume). Talking: ((o)) over him in the game too (Talking Indicator). Kept for this "
           "game by his name: a new player in his place starts heard at 100%.";
}

[[nodiscard]] const char* voicePlayerButtonsText(int)
{
    return "";
}

[[nodiscard]] const char* voicePlayerButtonLabel(int slot, int b)
{
    return b == 0 ? (voicechat::muted(slot) ? "Unmute" : "Mute") : b == 1 ? "Quieter" : "Louder";
}

[[nodiscard]] bool voicePlayerButtonDim(int slot, int b)
{
    const float v = voicechat::playerVolume(slot);
    return !voicechat::listed(slot) || (b == 1 && v <= 0.f) || (b == 2 && v >= 4.f);
}

[[nodiscard]] int voicePlayerButtonTint(int slot, int b)
{
    return b == 0 && voicechat::muted(slot) ? 2 : 0;
}

void voicePlayerButtonPress(int slot, int b)
{
    if (!voicechat::listed(slot))
    {
        return;
    }
    if (b == 0)
    {
        voicechat::setMuted(slot, !voicechat::muted(slot));
        return;
    }
    const float v = voicechat::playerVolume(slot) + (b == 1 ? -voiceVolumeStep : voiceVolumeStep);
    voicechat::setPlayerVolume(slot, ZA_MATH_FLOORF(v / voiceVolumeStep + 0.5f) * voiceVolumeStep);
}

// The row's own text tinted: green while he talks, red muted. (review C8: his talking itself, not "talking" searched
// for in the row's text: a player named so was lit all the time)
[[nodiscard]] int voicePlayerMark(int slot)
{
    return voicechat::muted(slot) ? 2 : voicechat::listed(slot) && voicechat::talkingNow(slot) ? 1 : 0;
}

// Microphone's choices: Default (system), then each capture device (voicechat's list, read again at most once a second
// while the page is shown; the page is built again when it changes: voiceDevicesBuilt).
[[nodiscard]] za::Vector<Choice> voiceDeviceChoices()
{
    za::Vector<Choice> out;
    for (int i = 0; i < voicechat::deviceCount(); i++)
    {
        out.pushBack({static_cast<float>(i), voicechat::deviceLabel(i)});
    }
    return out;
}

[[nodiscard]] za::Vector<Item> pageVoiceChat()
{
    voicePlayersBuilt = voicechat::players();
    voicechat::refreshDevices(true);
    voiceDevicesBuilt = voicechat::deviceGeneration();
    showVoiceDevice();
    za::Vector<Item> items{
        info(voicechat::ownLine),
        header("Your Voice"),
        toggle("Voice Chat", vr_voicechat)
            .help("vr_voicechat: in a multiplayer game, your microphone sent while you talk and the others heard at their "
                  "heads. Push-to-talk: the off hand's upper button at the mouth (Voice Notes off), or the Push-to-Talk key "
                  "below. Single player: nothing."),
        cycle("Talk With", vr_voicechat_mode, {{0.f, "Push-to-Talk"}, {1.f, "Voice Activation"}})
            .help("vr_voicechat_mode: Push-to-Talk, you are sent while you hold the button or the key; Voice Activation, "
                  "while a voice is heard (no button)."),
        slider("Activation Threshold", vr_voicechat_vad, 0.1f, 0.95f, 0.05f, "%.2f")
            .help("vr_voicechat_vad: how sure the noise suppressor must be it hears a voice before voice activation sends."),
        row(opt::vr_flat_key_voicechat),
        toggle("Noise Suppression", vr_voicechat_denoise)
            .help("vr_voicechat_denoise: your microphone's noise (fans, keys, breath) taken out by RNNoise before it is sent."),
        slider("Microphone Gain", vr_voicechat_mic_gain, 0.f, 4.f, 0.25f, "%.2f")
            .help("vr_voicechat_mic_gain: your microphone's level before it is sent (the level on the line above, while you talk)."),
        toggle("Automatic Gain", vr_voicechat_agc)
            .help("vr_voicechat_agc: your voice kept at a steady level as it is sent: a quiet microphone made louder (up to 24 dB), "
                  "a loud one quieter; held while you are silent, so a room's noise is not pumped up."),
        cycle("Microphone", vr_menu_mic_device, voiceDeviceChoices())
            .help("vr_note_device: the microphone voice chat, Voice Notes and blowing on smoke record from. Default "
                  "(system): the one your system picks. A microphone not plugged in is left for Default until it is."),
        toggle("Test Microphone", vr_voicechat_mic_test)
            .help("vr_voicechat_mic_test: your microphone's level on the line below, and played back to you as the others "
                  "would hear it (Noise Suppression, Microphone Gain). Use headphones. Off again when you leave this page."),
        progressBar(voicechat::micTestLevel, voicechat::micTestText),
        header("Voices You Hear"),
        slider("Volume", vr_voicechat_volume, 0.f, 2.f, 0.1f, "%.1f")
            .help("vr_voicechat_volume: the other players' voices (each one's own: his row below)."),
        slider("Fade With Distance", vr_voicechat_attenuation, 0.f, 2.f, 0.1f, "%.1f")
            .help("vr_voicechat_attenuation: how fast a voice fades with distance (1 as a gunshot, silent at 1000 units; 0.5 at 2000)."),
        toggle("Radio", vr_voicechat_radio)
            .help("vr_voicechat_radio: every voice at full volume wherever its player is; off, at his head, fading with distance."),
        toggle("Talking Indicator", vr_voicechat_indicator)
            .help("vr_voicechat_indicator: ((o)) over a talking player's head, TALKING low in your view while you send."),
        header("Players"),
    };
    int shown = 0;
    for (int slot = 0; slot < MAX_SCOREBOARD; slot++)
    {
        if (!voicechat::listed(slot))
        {
            continue;
        }
        Item r        = row(voicePlayerRow, voicePlayerHelp, nullptr, slot, -1);
        r.markArg     = voicePlayerMark;
        r.buttons     = 3;
        r.buttonPress = voicePlayerButtonPress;
        r.buttonDim   = voicePlayerButtonDim;
        items.pushBack(r);
        Item b        = row(voicePlayerButtonsText, voicePlayerHelp, nullptr, slot, -1);
        b.partOf      = 1;
        b.buttons     = 3;
        b.buttonLabel = voicePlayerButtonLabel;
        b.buttonDim   = voicePlayerButtonDim;
        b.buttonTint  = voicePlayerButtonTint;
        items.pushBack(b);
        shown++;
    }
    if (shown == 0)
    {
        items.pushBack(
            info([]() -> const char* { return "No other players (in a multiplayer game, each one is listed here)"; }));
    }
    // (menurows, his words 2026-11-30 item 15: the Testing section is Advanced Settings > Sound's, "Voice Chat Testing")
    return items;
}
