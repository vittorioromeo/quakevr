#pragma once
// vr_clientstamp.hpp -- a moment of the client's clock (cl.time) that is kept: a button's last press, a buzz's last one.
//
// cl.time starts again with every map, load and demo, and a number kept over that lies in the new map's future: "at least
// a quarter of a second since the last press" then stays untrue until the new map is as old as the last one was (the
// grapple's front button was dead for ten minutes). A stamp remembers which run of the clock it is from, and one from
// another run is simply long ago, so there is no reset to forget. Each seat's client has runs of its own.
//
//     ClientStamp lastPress;                       // never
//     if (!lastPress.within (0.4)) { lastPress.mark (); press (); }
//
// The source check client-time-kept (qvr_checks canonical) counts the bare numbers that are left.

extern "C" void   CL_ClockMark(double* at, int* run); // vr_seat.cpp
extern "C" double CL_ClockAge(double at, int run);

namespace qvr
{
class ClientStamp
{
    double at_{0.0};
    int    run_{0}; // the clock's run (clientseat_t::clockrun); 0: never marked

public:
    static constexpr double longAgo = 1e9;

    // The current seat's client's time, now.
    void mark()
    {
        CL_ClockMark(&at_, &run_);
    }
    [[nodiscard]] static ClientStamp now()
    {
        ClientStamp s;
        s.mark();
        return s;
    }
    void forget()
    {
        run_ = 0;
    }

    // The seconds since; longAgo if never marked, or in another run of the clock.
    [[nodiscard]] double age() const
    {
        const double since = CL_ClockAge(at_, run_);
        return since >= 0.0 ? since : longAgo; // (below 0 in the same run too: a demo wound back)
    }
    // Marked less than `seconds` ago.
    [[nodiscard]] bool within(double seconds) const
    {
        return age() < seconds;
    }
    // Marked in this run of the clock.
    [[nodiscard]] bool set() const
    {
        return age() < longAgo;
    }
};
} // namespace qvr
