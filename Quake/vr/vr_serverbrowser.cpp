// vr_serverbrowser.cpp -- the server browser (MP_PLAN.md, B13): the LAN's servers with the favourites and the servers
// joined last, in one list (menu.c's server list: Multiplayer > Join a Game > Server Browser).
//
// NetQuake's search (net_main.c's slist) broadcasts a server-info request to the LAN; besides it each favourite and
// recent server is asked by its address (net_dgrm.c, VR_BrowserAddress), so a server on the internet answers too. A
// reply's ping is its round trip. The rows are built again from the replies and the two lists (vr_mp_favourites,
// vr_mp_recent: addresses separated by ';') whenever they are drawn: the favourites first, then the recent servers,
// then the LAN's others; a listed server that did not answer shows its address and "no reply". Joining a server (here,
// at the Join a Game page's address or with connect) puts it first in the recent list (VR_MpNoteConnect).
//
// Commands: vr_mp_browse (a search; its rows printed when it ends: "mp_browser:", then "mp_browser_done:"),
// vr_mp_browse join|favourite|forget <row> (what the menu's keys do), vr_mp_favourite [<address>] (one toggled by its
// address; none: the lists printed).

#include "vr_serverbrowser.hpp"
#include "cvar_type.h"

#include "vr_api_host.h"
#include "cvars/vr_cvars_mp.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"


namespace qvr::browser
{

namespace
{

constexpr int addressLength      = 64;
constexpr int maxFavourites      = 16;
constexpr int maxRecent          = 8;
constexpr int maxRows            = maxFavourites + maxRecent + 32; // (32: net_defs.h's HOSTCACHESIZE)
constexpr int rowTextLength      = 48;
constexpr int netProtocolVersion = 3; // (net_defs.h's NET_PROTOCOL_VERSION: a reply of another is not joinable)

struct AddressList
{
    char items[maxFavourites + maxRecent][addressLength]{};
    int  count{0};
};

struct Row
{
    char address[addressLength]{};
    int  reply{-1}; // NET_SlistEntry's (-1: none)
    bool favourite{false};
    bool recent{false};
};

struct ServerbrowserState
{
    Row         rows[maxRows];
    int         count{0};
    AddressList asked; // the favourites and recent servers (VR_BrowserAddress), as the last count took them
    bool        printPending{false};
    char        text[rowTextLength]{};
    char        note[200]{}; // VR_BrowserRowNote's
};
ServerbrowserState serverbrowserState;

// An address as kept: no spaces, quotes or ';' (the lists' separator), at most addressLength - 1 characters.
void clean(const char* in, char* out)
{
    int n = 0;
    for (; *in && n < addressLength - 1; in++)
    {
        if (*in != ' ' && *in != '\t' && *in != '"' && *in != ';' && *in != '\n' && *in != '\r')
        {
            out[n++] = *in;
        }
    }
    out[n] = 0;
}

[[nodiscard]] int find(const AddressList& l, const char* address)
{
    for (int i = 0; i < l.count; i++)
    {
        if (!q_strcasecmp(l.items[i], address))
        {
            return i;
        }
    }
    return -1;
}

void serverbrowserParse(const char* text, AddressList& out, int max)
{
    out.count = 0;
    char item[addressLength];
    while (*text && out.count < max)
    {
        const char* end = ZA_STRCHR(text, ';');
        const int   len = end ? static_cast<int>(end - text) : static_cast<int>(ZA_STRLEN(text));
        char        raw[addressLength];
        q_strlcpy(raw, text, static_cast<za::SizeT>(q_min(len + 1, addressLength)));
        clean(raw, item);
        if (item[0] && find(out, item) < 0)
        {
            q_strlcpy(out.items[out.count++], item, addressLength);
        }
        text += len + (end ? 1 : 0);
    }
}

void store(const AddressList& l, cvar_t& var)
{
    char text[(maxFavourites + maxRecent) * addressLength];
    text[0] = 0;
    for (int i = 0; i < l.count; i++)
    {
        if (i > 0)
        {
            q_strlcat(text, ";", sizeof(text));
        }
        q_strlcat(text, l.items[i], sizeof(text));
    }
    Cvar_Set(var.name, text);
}

void removeAt(AddressList& l, int i)
{
    for (; i + 1 < l.count; i++)
    {
        q_strlcpy(l.items[i], l.items[i + 1], addressLength);
    }
    l.count--;
}

void rebuild()
{
    AddressList favourites, recent;
    serverbrowserParse(vr_mp_favourites.string, favourites, maxFavourites);
    serverbrowserParse(vr_mp_recent.string, recent, maxRecent);
    serverbrowserState.count = 0;
    for (int i = 0; i < favourites.count; i++)
    {
        Row& r = serverbrowserState.rows[serverbrowserState.count++];
        r      = Row{};
        q_strlcpy(r.address, favourites.items[i], addressLength);
        r.favourite = true;
        r.recent    = find(recent, r.address) >= 0;
    }
    for (int i = 0; i < recent.count; i++)
    {
        if (find(favourites, recent.items[i]) >= 0)
        {
            continue;
        }
        Row& r = serverbrowserState.rows[serverbrowserState.count++];
        r      = Row{};
        q_strlcpy(r.address, recent.items[i], addressLength);
        r.recent = true;
    }
    const char *name, *map, *address;
    int         users, maxusers, ping, version;
    for (int n = 0; NET_SlistEntry(n, &name, &map, &address, &users, &maxusers, &ping, &version); n++)
    {
        int at = 0;
        while (at < serverbrowserState.count && q_strcasecmp(serverbrowserState.rows[at].address, address))
        {
            at++;
        }
        if (at == serverbrowserState.count)
        {
            if (serverbrowserState.count == maxRows)
            {
                continue;
            }
            Row& r = serverbrowserState.rows[serverbrowserState.count++];
            r      = Row{};
            q_strlcpy(r.address, address, addressLength);
        }
        serverbrowserState.rows[at].reply = n;
    }
}

[[nodiscard]] bool valid(int row)
{
    return row >= 0 && row < serverbrowserState.count;
}

// (netmismatch) A row's reply's Quake VR network version (0: not said) and release ("": not said); whether that
// version is another than this game's (not joinable).
[[nodiscard]] bool otherQvr(const Row& r, int& netVersion, const char*& release)
{
    netVersion = 0;
    release    = "";
    if (r.reply < 0 || !NET_SlistQvr(r.reply, &netVersion, &release))
    {
        return false;
    }
    return netVersion != 0 && netVersion != NET_QvrOwnVersion();
}

// (netmismatch) Why a row's server can't be joined, into state.note ("": it can, or no reply).
const char* rowNote(const Row& r)
{
    serverbrowserState.note[0] = 0;
    const char *name, *map, *address;
    int         users, maxusers, ping, version, netVersion;
    const char* release;
    if (r.reply < 0 || !NET_SlistEntry(r.reply, &name, &map, &address, &users, &maxusers, &ping, &version))
    {
        return serverbrowserState.note;
    }
    if (version != netProtocolVersion)
    {
        q_snprintf(serverbrowserState.note,
                   sizeof(serverbrowserState.note),
                   "Another Quake's server (NetQuake protocol %d): it can't be joined.",
                   version);
    }
    else if (otherQvr(r, netVersion, release))
    {
        q_snprintf(serverbrowserState.note,
                   sizeof(serverbrowserState.note),
                   "Needs Quake VR %s (network version %d); this game is %s (network "
                   "version %d).",
                   release[0] ? release : "of another version",
                   netVersion,
                   NET_QvrRelease(),
                   NET_QvrOwnVersion());
    }
    return serverbrowserState.note;
}

void printRows()
{
    rebuild();
    int answered = 0;
    for (int i = 0; i < serverbrowserState.count; i++)
    {
        const Row&  r    = serverbrowserState.rows[i];
        const char *name = "", *map = "", *address;
        int         users = 0, maxusers = 0, ping = -1, version = 0, netVersion = 0;
        const char* release = "";
        if (r.reply >= 0 && NET_SlistEntry(r.reply, &name, &map, &address, &users, &maxusers, &ping, &version))
        {
            answered++;
        }
        const bool  other = otherQvr(r, netVersion, release);
        const char* note  = rowNote(r);
        Con_Printf(
            "mp_browser: row=%d address=%s favourite=%d recent=%d answered=%d users=%d max=%d ping=%d version=%d "
            "qvr=%d release=%s joinable=%d map=%s name=%s\n",
            i,
            r.address,
            r.favourite ? 1 : 0,
            r.recent ? 1 : 0,
            r.reply >= 0 ? 1 : 0,
            users,
            maxusers,
            ping,
            version,
            netVersion,
            release[0] ? release : "-",
            r.reply >= 0 && !other && version == netProtocolVersion ? 1 : 0,
            map[0] ? map : "-",
            name);
        if (note[0])
        {
            Con_Printf("mp_browser_note: row=%d %s\n", i, note);
        }
    }
    Con_Printf("mp_browser_done: rows=%d answered=%d\n", serverbrowserState.count, answered);
}

void browse_f()
{
    if (Cmd_Argc() >= 3)
    {
        rebuild();
        const int row = Q_atoi(Cmd_Argv(2));
        if (!valid(row))
        {
            Con_Printf("vr_mp_browse: no row %d (%d rows)\n", row, serverbrowserState.count);
            return;
        }
        const char* what = Cmd_Argv(1);
        if (!q_strcasecmp(what, "join"))
        {
            VR_BrowserJoin(row);
        }
        else if (!q_strcasecmp(what, "favourite"))
        {
            VR_BrowserToggleFavourite(row);
        }
        else if (!q_strcasecmp(what, "forget"))
        {
            VR_BrowserForget(row);
        }
        else
        {
            Con_Printf("vr_mp_browse [join|favourite|forget <row>]\n");
        }
        return;
    }
    serverbrowserState.printPending = true;
    VR_BrowserRefresh();
}

void toggleFavourite(const char* typed)
{
    char address[addressLength];
    clean(typed, address);
    if (!address[0])
    {
        return;
    }
    AddressList favourites;
    serverbrowserParse(vr_mp_favourites.string, favourites, maxFavourites);
    const int at = find(favourites, address);
    if (at >= 0)
    {
        removeAt(favourites, at);
    }
    else if (favourites.count == maxFavourites)
    {
        Con_Printf("The favourite servers are full (%d): take one off first.\n", maxFavourites);
        return;
    }
    else
    {
        q_strlcpy(favourites.items[favourites.count++], address, addressLength);
    }
    store(favourites, vr_mp_favourites);
    Con_Printf("mp_browser: favourite %s %s\n", address, at >= 0 ? "off" : "on");
}

void favourite_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("mp_favourites: %s\nmp_recent: %s\n", vr_mp_favourites.string, vr_mp_recent.string);
        return;
    }
    toggleFavourite(Cmd_Argv(1));
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_mp_browse", browse_f);
    Cmd_AddCommand("vr_mp_favourite", favourite_f);
}

void noteConnected(const char* host)
{
    char address[addressLength];
    clean(host, address);
    if (!address[0] || !q_strcasecmp(address, "local"))
    {
        return;
    }
    AddressList recent;
    serverbrowserParse(vr_mp_recent.string, recent, maxRecent);
    const int at = find(recent, address);
    if (at >= 0)
    {
        removeAt(recent, at);
    }
    else if (recent.count == maxRecent)
    {
        recent.count--;
    }
    for (int i = recent.count; i > 0; i--)
    {
        q_strlcpy(recent.items[i], recent.items[i - 1], addressLength);
    }
    q_strlcpy(recent.items[0], address, addressLength);
    recent.count++;
    store(recent, vr_mp_recent);
}

} // namespace qvr::browser

using namespace qvr;
using namespace qvr::browser;

extern "C" int VR_BrowserAddressCount(void)
{
    // (the favourites, then the recent servers that are not: taken once a search's send, read by VR_BrowserAddress)
    AddressList recent;
    serverbrowserParse(vr_mp_favourites.string, serverbrowserState.asked, maxFavourites);
    serverbrowserParse(vr_mp_recent.string, recent, maxRecent);
    for (int i = 0; i < recent.count; i++)
    {
        if (find(serverbrowserState.asked, recent.items[i]) < 0)
        {
            q_strlcpy(serverbrowserState.asked.items[serverbrowserState.asked.count++], recent.items[i], addressLength);
        }
    }
    return serverbrowserState.asked.count;
}

extern "C" const char* VR_BrowserAddress(int i)
{
    return i >= 0 && i < serverbrowserState.asked.count ? serverbrowserState.asked.items[i] : "";
}

extern "C" void VR_BrowserSearchDone(void)
{
    if (serverbrowserState.printPending)
    {
        serverbrowserState.printPending = false;
        printRows();
    }
}

extern "C" void VR_BrowserRefresh(void)
{
    if (slistInProgress)
    {
        return;
    }
    slistSilent = true;
    slistLocal  = false;
    NET_Slist_f();
}

extern "C" int VR_BrowserSearching(void)
{
    return slistInProgress ? 1 : 0;
}

extern "C" int VR_BrowserCount(void)
{
    rebuild();
    return serverbrowserState.count;
}

extern "C" const char* VR_BrowserRowText(int row)
{
    if (!valid(row))
    {
        return "";
    }
    const Row&  r = serverbrowserState.rows[row];
    const char *name, *map, *address;
    int         users, maxusers, ping, version;
    if (r.reply >= 0 && NET_SlistEntry(r.reply, &name, &map, &address, &users, &maxusers, &ping, &version))
    {
        char        pingText[8];
        int         netVersion;
        const char* release;
        if (version != netProtocolVersion)
        {
            q_strlcpy(pingText, " old", sizeof(pingText)); // (another NetQuake protocol: not joinable)
        }
        else if (otherQvr(r, netVersion, release))
        {
            // (netmismatch) another Quake VR version: its network version instead of the ping (the note under the
            // list: the release it needs)
            q_snprintf(pingText, sizeof(pingText), "%4s", va("v%d", q_min(netVersion, 999)));
        }
        else
        {
            q_snprintf(pingText, sizeof(pingText), "%4d", q_min(ping, 9999));
        }
        q_snprintf(serverbrowserState.text,
                   sizeof(serverbrowserState.text),
                   "%-14.14s %-8.8s %2d/%-2d %s",
                   name,
                   map,
                   users,
                   maxusers,
                   pingText);
    }
    else
    {
        q_snprintf(serverbrowserState.text,
                   sizeof(serverbrowserState.text),
                   "%-24.24s %9s",
                   r.address,
                   slistInProgress ? "..." : "no reply");
    }
    return serverbrowserState.text;
}

extern "C" const char* VR_BrowserRowNote(int row)
{
    return valid(row) ? rowNote(serverbrowserState.rows[row]) : "";
}

extern "C" int VR_BrowserRowFavourite(int row)
{
    return valid(row) && serverbrowserState.rows[row].favourite ? 1 : 0;
}

extern "C" int VR_BrowserRowRecent(int row)
{
    return valid(row) && serverbrowserState.rows[row].recent ? 1 : 0;
}

extern "C" void VR_BrowserToggleFavourite(int row)
{
    if (!valid(row))
    {
        return;
    }
    toggleFavourite(serverbrowserState.rows[row].address);
    rebuild();
}

extern "C" void VR_BrowserForget(int row)
{
    if (!valid(row) || !serverbrowserState.rows[row].recent)
    {
        return;
    }
    AddressList recent;
    serverbrowserParse(vr_mp_recent.string, recent, maxRecent);
    const int at = find(recent, serverbrowserState.rows[row].address);
    if (at >= 0)
    {
        removeAt(recent, at);
        store(recent, vr_mp_recent);
        Con_Printf("mp_browser: forgot %s\n", serverbrowserState.rows[row].address);
    }
    rebuild();
}

extern "C" void VR_BrowserJoin(int row)
{
    if (!valid(row))
    {
        return;
    }
    Cbuf_AddText(va("connect %s\n", Cmd_Quote(serverbrowserState.rows[row].address)));
}
