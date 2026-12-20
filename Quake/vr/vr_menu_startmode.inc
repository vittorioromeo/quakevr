// vr_menu_startmode.inc -- the start's own pages (vr_startmode.cpp): VR or Flat Screen?, VR Didn't Start, and their
// rows on Options. Included by vr_menu_pages_vrsettings.cpp.

za::Vector<Item> pageStartQuestion()
{
    return {
        action("Play in VR", qvr::startmode::playVr)
            .bothModes()
            .help("In your headset. If it can't be found, the game goes on on the flat screen and says why.")
            .button(),
        action("Play on Flat Screen", qvr::startmode::playFlat)
            .bothModes()
            .help("On this monitor, with a mouse and keyboard or a gamepad. No headset is needed and no VR app is started.")
            .button(),
        row(opt::vr_start_remember).bothModes(),
        info(qvr::startmode::countdownLine),
    };
}

static const char* startFailureWhat()
{
    return qvr::startmode::failureLine(0);
}

static const char* startFailureDo()
{
    return qvr::startmode::failureLine(1);
}

za::Vector<Item> pageStartFailure()
{
    return {
        info(startFailureWhat),
        info(startFailureDo),
        action("Try VR Again", qvr::startmode::tryAgain).bothModes().help("Looks for your headset again.").button(),
        action("Play on Flat Screen", qvr::startmode::playFlat)
            .bothModes()
            .help("On this monitor, with a mouse and keyboard or a gamepad. Options > Try VR Again goes back to VR.")
            .button(),
        command("Create Bug Report", "bugreport")
            .bothModes()
            .help("Packs this run's logs into one zip in quakevr\\bugreports, to send with a report."),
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
