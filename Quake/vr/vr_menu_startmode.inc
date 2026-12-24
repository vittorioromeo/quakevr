// vr_menu_startmode.inc -- the start's own pages (vr_startmode.cpp): VR or Flat Screen?, VR Didn't Start, and their
// rows on Options. Included by vr_menu_pages_vrsettings.cpp. Both are drawn alone and centred (menu::barePage): their
// title, bright lines, the two buttons, and under them two lines about the one selected (no help box).

namespace
{

// A line of the page (Item::Info): the title (Lead: big), or a bright line (Sub); `height` its row's.
[[nodiscard]] Item startLine(const char* (*text)(), Item::Look look, int height)
{
    Item i      = info(text).looking(look);
    i.minHeight = height;
    return i;
}

// The two lines under the buttons: about the row selected (each 40 letters at most).
struct StartWords
{
    const char* label;
    const char* line[2];
};
constexpr StartWords startWords[] = {
    {"Play in VR", {"In your headset. If it isn't found, you", "play on the flat screen and see why."}},
    {"Play on Flat Screen", {"On this monitor: mouse and keyboard, or", "a gamepad. No headset is needed."}},
    {"Try VR Again", {"Looks for your headset again.", ""}},
    {"Remember My Choice", {"Asked no more. To change it later:", "Options > Start Game In."}},
};

[[nodiscard]] const char* startExplained(int line)
{
    const char* label = qvr::menu::startPageRowLabel();
    for (const StartWords& w : startWords)
    {
        if (!q_strcasecmp(label, w.label))
        {
            return w.line[line];
        }
    }
    return "";
}

const char* startExplained0()
{
    return startExplained(0);
}

const char* startExplained1()
{
    return startExplained(1);
}

const char* startQuestionTitle()
{
    return "Where do you want to play?";
}

const char* startFailureTitle()
{
    return "VR didn't start";
}

const char* startFailureWhat()
{
    return qvr::startmode::failureLine(0);
}

const char* startFailureDetail()
{
    return qvr::startmode::failureLine(2);
}

const char* startFailureDo()
{
    return qvr::startmode::failureLine(1);
}

[[nodiscard]] Item startButton(const char* label, void (*act)(), unsigned char mark)
{
    Item i = action(label, act).bothModes().button();
    i.mark = mark;
    return i;
}

} // namespace

za::Vector<Item> pageStartQuestion()
{
    Item remember     = row(opt::vr_start_remember).bothModes();
    remember.helpText = nullptr; // (its lines under the buttons say it)
    return {
        startLine(startQuestionTitle, Item::Lead, 24),
        startLine(qvr::startmode::countdownLine, Item::Sub, 16),
        startButton("Play in VR", qvr::startmode::playVr, 1),
        startButton("Play on Flat Screen", qvr::startmode::playFlat, 2),
        startLine(startExplained0, Item::Sub, 12),
        startLine(startExplained1, Item::Sub, 12),
        remember,
    };
}

za::Vector<Item> pageStartFailure()
{
    return {
        startLine(startFailureTitle, Item::Lead, 24),
        startLine(startFailureWhat, Item::Sub, 12),
        startLine(startFailureDetail, Item::Sub, 12),
        startLine(startFailureDo, Item::Sub, 16),
        startButton("Try VR Again", qvr::startmode::tryAgain, 1),
        startButton("Play on Flat Screen", qvr::startmode::playFlat, 2),
        startLine(startExplained0, Item::Sub, 12),
        startLine(startExplained1, Item::Sub, 12),
    };
}

// Options: what the next start does, and (VR couldn't start) the way back to VR, first on the page.
void startModeRows(za::Vector<Item>& list)
{
    if (qvr::startmode::vrIsOff())
    {
        list.insert(list.begin(),
                    action("Try VR Again", qvr::startmode::tryAgain)
                        .bothModes()
                        .help("VR didn't start, so you play on the flat screen. Connect your headset, then choose this."));
        list.insert(list.begin(), header("VR Didn't Start"));
    }
    list.pushBack(header("Starting the Game"));
    list.pushBack(row(opt::vr_start_in).bothModes());
}
