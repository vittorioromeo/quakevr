// canonical: no NEW copies of the helper families the refactor made canonical.
//
// docs/vr-port/CODE_STYLE.md ("Canonical helpers") and docs/vr-port/ARCHITECTURE.md ("Where to put new code") name one
// implementation per helper. This check counts, per file, the code that copies or bypasses one (a local `vec(const
// float*)` or `wrap180`, a new `rnd` wrapper, a direct `->haptic(` call, `PR_PushQCVM` outside `progs::ServerVm`, the
// first player taken outside a loop in game code, ...) and fails when a file has more than
// Misc/quakevr/canonical_allowlist.txt allows. The allowlist holds today's sites: the canonical implementations
// themselves and the ones the refactor left on purpose (ROUND23, "left" lines). Comments are ignored; string literals
// are kept.
//
// A rule can't go dead without a word: one whose files are gone is an error, and so is one that doesn't find its own
// example (docs/vr-port/ARCHITECTURE_GUARDS.md, step 1: ten rules read QC/*.qc for weeks after the QuakeC had gone).
//
//   qvr_checks canonical              check (the kit's build.sh runs it; exit 1 on a new copy)
//   qvr_checks canonical --list FAM   every current site of one family (file:line: text)
//   qvr_checks canonical --tighten    lower the allowlist to today's counts (after migrating sites)
//
// A new site that really is meant (a different rule, a test of the engine itself): add or raise its allowlist line by
// hand, with the reason after `#`. Never raise a count just to pass the build.
#include "common.hpp"
#include "maps.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/Pair.hpp"

#include <regex>

namespace qvrc
{
namespace
{

constexpr const char* allowlistPath = "Misc/quakevr/canonical_allowlist.txt";

// One pattern of a family. ECMAScript; `lineStart`: Python's `(?m)^` before it (tried at each line's start only);
// `first`: the characters a match can start with (the others are skipped; empty: any).
struct Pattern
{
    za::String re;
    bool       lineStart = false;
    za::String first;
};

// A cheap test before the family's patterns: a file without any of these has no site. A literal, optionally a whole
// word at its start, and optionally followed by spaces and `then`.
struct Needle
{
    za::Vector<za::String> lits;
    bool                   wordStartOnly = false;
    bool                   wordEndOnly   = false;
    char                   then          = 0;
};

using Regexes = za::Vector<std::regex>; // a family's patterns, compiled

struct Family
{
    za::String          id;
    za::String          lang;
    za::Vector<Pattern> patterns;
    Needle              needle;
    za::String          use;
    za::String          example; // a copy as somebody would write it: the rule must find one site in it
    za::String          fine                  = {};      // and code it must leave alone
    bool (*counts)(za::StringView, za::SizeT) = nullptr; // a match that is a site (text, its place); all by default
    bool notInTests                           = false;   // the *_test*.cpp files are not read
    bool (*reads)(za::StringView path)        = nullptr; // only these of its language's files; all by default
};

za::String alt(const za::Vector<za::String>& names)
{
    za::String s;
    for (const auto& n : names)
    {
        if (!s.empty())
        {
            s += '|';
        }
        s += n;
    }
    return s;
}

// A C++ definition (or declaration) of NAME: a return type then the name and `(`, not a call after return/else/...;
// and the same as a lambda: `auto NAME = [...](`.
za::Vector<Pattern> cppDef(const za::Vector<za::String>& names, const za::String& params = "")
{
    const za::String a = "(?:" + alt(names) + ")";
    return {
        {R"([ \t]*(?:\[\[\w+\]\][ \t]*)*(?:(?:static|inline|constexpr|const|extern|friend)\s+)*)"
         R"((?!return\b|else\b|case\b|new\b|delete\b|throw\b|co_return\b|goto\b)\w[\w:<>]*[ \t*&]+(?:)" +
             a + R"()\s*\()" + params,
         true,
         ""},
        {R"(\bauto\s+(?:)" + a + R"()\s*=\s*\[[^\]\n]*\]\s*\()" + params, false, "a"},
    };
}

// The files that pose a body, yours or another player's by the same code (vr_avatar_internal.hpp, "Whose body is posed").
bool posesBodies(za::StringView path)
{
    return path.find("Quake/vr/vr_avatar") != npos && path.find("test") == npos && path.find("_situp") == npos &&
           path.find("_lie") == npos && path.find("_roll") == npos; // (those three are checks of the pose)
}

// The first player at `pos`: false when the same function goes on to the next one from it (a walk over all of them:
// VR_NextPlayer (p), find (p, classname, "player"), nextent (p), with the p this one was put into).
bool firstOutsideLoop(za::StringView text, za::SizeT pos)
{
    za::SizeT end  = text.find("\n}", pos);
    end            = end == npos ? text.size() : end;
    za::SizeT from = pos;
    while (from > 0 && text[from - 1] != ';' && text[from - 1] != '{' && text[from - 1] != '}')
    {
        --from;
    }
    const za::StringView taken = text.substrByPosLen(from, pos - from);
    for (const za::StringView walk : {"VR_NextPlayer", "find", "nextent"})
    {
        for (za::SizeT i = pos; (i = text.find(walk, i)) != npos && i < end; i += walk.size())
        {
            const za::SizeT open = skipSpace(text, i + walk.size());
            if (!wordStart(text, i) || open >= end || text[open] != '(')
            {
                continue;
            }
            // The last name of the first argument: `p` in Ent (p), `enemy` in self->enemy.
            za::SizeT last = open;
            while (last < end && text[last] != ',' && text[last] != ';' && text[last] != ')')
            {
                ++last;
            }
            while (last > open && !isWord(text[last - 1]))
            {
                --last;
            }
            za::SizeT first = last;
            while (first > open && isWord(text[first - 1]))
            {
                --first;
            }
            const za::StringView name = text.substrByPosLen(first, last - first);
            if (name.empty() || name == "world")
            {
                continue;
            }
            for (za::SizeT k = 0; (k = taken.find(name, k)) != npos; ++k)
            {
                if (wordStart(taken, k) && wordEnd(taken, k + name.size()))
                {
                    return false;
                }
            }
        }
    }
    return true;
}

// The bracket's end, from its `(` (the text's end where it has none); string literals are passed over.
za::SizeT closing(za::StringView text, za::SizeT open)
{
    int depth = 0;
    for (za::SizeT i = open; i < text.size(); ++i)
    {
        const char c = text[i];
        if (c == '"')
        {
            for (++i; i < text.size() && text[i] != '"' && text[i] != '\n'; ++i)
            {
                i += text[i] == '\\' ? 1 : 0;
            }
        }
        else if (c == '(')
        {
            ++depth;
        }
        else if (c == ')' && --depth == 0)
        {
            return i;
        }
    }
    return text.size();
}

// A command's text put together at `pos` (the call's name) with a name in it that Cmd_Quote did not put in quotes:
// `%s`, or a `+`, right after a command that takes a map's, a save's, a player's, a demo's or a server's name.
bool rawCommandName(za::StringView text, za::SizeT pos)
{
    const za::SizeT open = text.find('(', pos);
    const za::SizeT end  = open == npos ? npos : closing(text, open);
    if (end == npos)
    {
        return false;
    }
    int raw = 0;
    for (za::SizeT i = open; i < end; ++i)
    {
        if (text.substrByPosLen(i).startsWith("Cmd_Quote"))
        {
            --raw;
        }
        if (text[i] != '"')
        {
            continue;
        }
        const za::SizeT from = ++i;
        while (i < end && text[i] != '"')
        {
            i += text[i] == '\\' ? 2 : 1;
        }
        const za::StringView lit = text.substrByPosLen(from, i - from);
        for (const za::StringView verb :
             {"map",
              "changelevel",
              "connect",
              "load",
              "save",
              "playdemo",
              "timedemo",
              "record",
              "exec",
              "game",
              "menu_maps",
              "name",
              "vr_campaign_hub",
              "vr_campaign_native",
              "vr_campaign_select",
              "vr_motion_play",
              "vr_mock_play",
              "vr_prepare_models"})
        {
            for (za::SizeT v = 0; (v = lit.find(verb, v)) != npos; v += verb.size())
            {
                // Where a command starts: the text's start, or past a `;`, a line break, a `seat N`.
                za::SizeT b = v;
                while (b > 0 && lit[b - 1] == ' ')
                {
                    --b;
                }
                const bool starts = b == 0 || lit[b - 1] == ';' ||
                                    (b == v && b > 1 && lit[b - 1] == 'n' && lit[b - 2] == '\\') ||
                                    (b < v && b > 5 && lit[b - 1] >= '0' && lit[b - 1] <= '9' &&
                                     lit.substrByPosLen(b - 6, 5) == "seat ");
                za::SizeT  a      = v + verb.size();
                if (!starts || a >= lit.size() || lit[a] != ' ')
                {
                    continue;
                }
                ++a;
                a += lit.substrByPosLen(a).startsWith("\\\"") ? 2 : 0;
                if (a < lit.size())
                {
                    raw += lit.substrByPosLen(a).startsWith("%s") ? 1 : 0;
                    continue;
                }
                za::SizeT next = skipSpace(text, i + 1);
                next = next < end && (text[next] == '}' || text[next] == ')') ? skipSpace(text, next + 1) : next;
                raw += next < end && text[next] == '+' ? 1 : 0;
            }
        }
    }
    return raw > 0;
}

// A number read raw from a message at `pos` that the same function then uses as an index, itself and in brackets,
// before it is given another value.
bool rawIndex(za::StringView text, za::SizeT pos)
{
    za::SizeT from = pos;
    while (from > 0 && text[from - 1] != ';' && text[from - 1] != '{' && text[from - 1] != '}')
    {
        --from;
    }
    const za::StringView taken = text.substrByPosLen(from, pos - from);
    const za::SizeT      equal = taken.find('=');
    if (equal == npos)
    {
        return taken.find('[') != npos && taken.find(']') == npos; // things[MSG_ReadByte ()]
    }
    za::SizeT last = equal;
    while (last > 0 && (taken[last - 1] == ' ' || taken[last - 1] == '\t'))
    {
        --last;
    }
    za::SizeT first = last;
    while (first > 0 && isWord(taken[first - 1]))
    {
        --first;
    }
    const za::StringView name = taken.substrByPosLen(first, last - first);
    if (name.empty() || (first > 0 && (taken[first - 1] == '.' || taken[first - 1] == '>')))
    {
        return false;
    }
    za::SizeT end = text.find("\n}", pos);
    end           = end == npos ? text.size() : end;
    for (za::SizeT i = pos; (i = text.find(name, i)) != npos && i < end; i += name.size())
    {
        if (!wordStart(text, i) || !wordEnd(text, i + name.size()) || text[i - 1] == '.' || text[i - 1] == '>')
        {
            continue;
        }
        const za::SizeT after = skipSpace(text, i + name.size());
        if (after + 1 < end && text[after] == '=' && text[after + 1] != '=')
        {
            return false;
        }
        za::SizeT before = i;
        if (text[before - 1] == '(') // (a cast's: [static_cast<za::SizeT>(slot)])
        {
            while (before > 0 && text[before - 1] != '[' && text[before - 1] != ']' && text[before - 1] != '\n' &&
                   text[before - 1] != ';')
            {
                --before;
            }
        }
        if (before > 1 && text[before - 1] == '[' &&
            (isWord(text[before - 2]) || text[before - 2] == ']' || text[before - 2] == ')'))
        {
            return true;
        }
    }
    return false;
}

za::Vector<Family> families()
{
    const za::Vector<za::String> geomMath =
        {"safeNormalize",
         "wrap180",
         "wrapYaw",
         "wrapDegrees",
         "wrapAngle",
         "smooth01",
         "smoothstep",
         "smoothStep",
         "approachExp",
         "yawDelta",
         "yawOf",
         "closestOnSegment",
         "segmentDistance",
         "closestOnTriangle",
         "nearestOnTri",
         "quakeFromTracking",
         "angleBetween"};
    const za::Vector<za::String> rnd = {"rnd", "rnd01", "random01", "randomFloat", "frand", "randf", "rand01"};
    const za::Vector<za::String> strs =
        {"startsWith", "endsWith", "lower", "toLower", "trim", "appendf", "nearestNormal", "quantile", "percentile", "quantileSorted"};
    const za::Vector<za::String> mathCopy =
        {"Cross", "Wrap180", "Wrap", "AngleNorm", "SegDist", "SegmentDist", "Lerp", "Nlerp", "Clamp", "Smooth", "Ease",
         "cross", "wrap180", "wrap", "angleNorm", "segDist", "segmentDist", "lerp", "nlerp", "clamp", "smooth", "ease"};
    return {
        // clang-format off
        {"geom-vec", "cpp", cppDef({"vec", "toGlm", "toVec"}, R"(\s*const\s+(?:float\s*\*|vec3_t))"),
         {{"vec", "toGlm", "toVec"}, true, true}, "geom::vec / geom::store (vr_geom.hpp)",
         "glm::vec3 vec(const float* v)\n"},
        {"geom-math", "cpp", cppDef(geomMath), {geomMath, true, true}, "geom:: (vr_geom.hpp)",
         "static float wrap180(float a)\n"},
        {"rnd-wrapper", "cpp", cppDef(rnd), {rnd, true, true},
         // clang-format on
         "vrand::range / vrand::xorshift* / vrand::lcg* (vr_random.hpp)",
         "float rnd(float lo, float hi)\n"},
        {"strings-copy",
         "cpp",
         cppDef(strs),
         {strs, true, true},
         "strings:: (vr_strings.hpp), mdlbuild::nearestNormal, vrstats::quantileSorted",
         "bool startsWith(za::StringView s, za::StringView p)\n"},
        {"haptic-direct",
         "cpp",
         {{R"((?:->|\.)\s*haptic\s*\()", false, "-."}},
         {{"haptic"}},
         "haptics::pulse(hand, seconds, amplitude, hz) (vr_backend.hpp)",
         "be->haptic(0, 0.1f, 1.f, 100.f);\n"},
        {"qcvm-push",
         "cpp",
         {{R"(\bPR_PushQCVM\s*\()", false, "P"}},
         {{"PR_PushQCVM"}},
         "progs::ServerVm vm; (vr_progs.hpp)",
         "PR_PushQCVM(&sv.qcvm, &old);\n"},
        {"fixed-player",
         "cpp",
         {{R"(\bplayerBySlot\s*\(\s*\d+\s*\))", false, "p"}, {R"(\bloopbackPlayer\s*\(\s*\d+\s*\))", false, "l"}},
         {{"playerBySlot", "loopbackPlayer"}},
         "the action's actor or an explicit caller seat (vr_progs.hpp)",
         "edict_t* p = progs::loopbackPlayer(0);\n",
         "edict_t* p = progs::loopbackPlayer(seat);\n"},
        {"player-edict",
         "cpp",
         // clang-format off
         {{R"(\bEDICT_NUM\s*\(\s*1\s*\))", false, "E"}, {R"(\bsvs\.clients\s*\[\s*0\s*\]\s*\.edict\b)", false, "s"}},
         {{"EDICT_NUM", "svs.clients"}}, "progs::loopbackPlayer(seat) / progs::placementPlayer(Cmd_LocalSeat()) (vr_progs.hpp)",
         "edict_t* p = EDICT_NUM(1);\n"},
        {"cvar-by-name", "cpp", {{R"(\bCvar_VariableValue\s*\(\s*"vr_)", false, "C"}}, {{"Cvar_VariableValue"}},
         // clang-format on
         "the cvar_t directly: vr_x.value",
         "Cvar_VariableValue(\"vr_scale\");\n"},
        // Whose: the current seat, read deep down, is whichever seat happens to run (the sound mix took a desk player's
        // place for the headset player's; another player's lying body was rolled by your lean). The engine's own entry
        // points, commands and menus may ask; code about a body or a player is handed the seat. The counts only fall.
        // (seat::current () and seat::currentCtx () have their ceilings in the seat_state check: this is C's way.)
        {"seat-index",
         "engine",
         {{R"(\bCL_SeatIndex\s*\()", false, "C"}},
         {{"CL_SeatIndex"}},
         "the seat as a parameter (const SeatCtx&, seat::Seat&, a seat's number) from the entry point that knows it",
         "const Hull h = hull(CL_SeatIndex());\n",
         "const Hull h = hull(ctx.index());\n"},
        // The server's client whose input was read last, not the player the code is about (SV_WalkMove stopped one
        // player's step by another's water jump).
        {"sv-player",
         "engine",
         {{R"(\bsv_player\b)", false, "s"}},
         {{"sv_player"}},
         "the edict it is about, as a parameter",
         "if ((int)sv_player->v.flags & FL_WATERJUMP)\n",
         "if ((int)ent->v.flags & FL_WATERJUMP)\n"},
        // The client's time put away as a bare number: cl.time starts again with each map, and "a moment since the
        // last press" stays untrue until the new map is as old as the last (the grapple's front button, the grip's
        // click). (Not `die`: what the engine's own lists end by, emptied with the map.)
        {"client-time-kept",
         "cpp",
         {{R"([ \t]*(?!return\b)(?![^=\n]*\bdie\b)[A-Za-z_][\w.\[\]()>:-]*[ \t]*=[ \t]*(?:static_cast<float>\()?cl\.time\b)",
           true,
           ""}},
         {{"cl.time"}},
         "ClientStamp (vr_clientstamp.hpp): last.mark (), last.within (seconds), last.age ()",
         "    st.lastPress = cl.time;\n",
         "    const double now = cl.time;\n    st.lastPress.mark();\n"},
        // What a seat alone knows of its own player, read where any player's body is posed: right only behind
        // "nobody else's is posed now". ownSeat() gives the seat then and nothing otherwise, for a function that takes it.
        {"own-body-input",
         "cpp",
         {{R"(\b(?:flatplay|flatmove|flatsight|slide|climb|proneroll|walljump|bodytrack|axestick)::\w+\s*\(\s*(?!\s|\*own\b))",
           false,
           ""},
          {R"(\bcl\.(?:velocity|onground|viewangles|cmd|stats)\b)", false, "c"}},
         {{"flatplay::", "flatmove::", "flatsight::", "slide::", "climb::", "proneroll::", "walljump::", "bodytrack::", "axestick::", "cl."}},
         "a function that takes the seat, given *ownSeat() (null while another's body is posed: vr_avatar_internal.hpp)",
         "const float roll = flatmove::proneLeanRoll();\n",
         "const float roll = own ? flatmove::proneLeanRoll(*own) : 0.f;\n",
         nullptr,
         false,
         posesBodies},
        // The game code (Quake/game; it was QuakeC until 29 November 2026, and these rules read QC/*.qc). Most of
        // it is a translation: a QuakeC `inline` was written out where it was called and a #define is a global
        // named after the first constant of its value (G->AID_LAVA_NAILS_ is 5, the particle preset SPARKS too), so
        // the patterns look for what those became beside what a person writes today.
        //
        // It reads a cvar or tunable by handle or directly, not by its name: a lookup each call, and a misspelt or
        // retired name nothing checks.
        {"game-cvar-by-name",
         "game",
         {{R"(\bbi::cvar\s*\()", false, "b"}},
         {{"bi::cvar"}},
         "qbi::cvar_hget (G->cvarh_<name>), or the cvar_t itself (vr_x.value)",
         "t0 = bi::cvar (qstr::vr_x) != 0.0f;\n",
         "t0 = qbi::cvar_hget (G->cvarh_vr_x);\n"},
        {"field-by-name",
         "cpp",
         {{R"(\bED_FindFieldOffset\s*\(\s*")", false, "E"}},
         {{"ED_FindFieldOffset"}},
         "progs::fields().x (add the field to vr_fields.inc)",
         "ED_FindFieldOffset(\"vr_x\");\n"},
        {"game-find-player",
         "game",
         {{R"(\bfind\s*\([^;]*,\s*(?:fld::)?(?:classname|targetname)\s*,[^,;]*\bplayer\b)", false, "f"}},
         {{"player"}},
         "for (Ent p = VR_Player (); p; p = VR_NextPlayer (p)) (vr_util.cpp)",
         "p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();\n",
         "",
         nullptr,
         true},
        // One player taken for all of them: right alone, wrong in coop and split screen (a crate's ammo looked at the
        // first player's weapons only). A walk over all the players starts the same way: firstOutsideLoop tells them apart.
        {"game-first-player",
         "game",
         {{R"(\bfind\s*\(\s*[\w.>:-]*\bworld(?:\s*\(\s*\))?\s*,\s*(?:fld::)?(?:classname|targetname)\s*,[^,;]*\bplayer\b)",
           false,
           "f"},
          {R"(\bVR_Player(?:Alive)?\s*\(\s*\))", false, "V"},
          {R"(\bnextent\s*\(\s*[\w.>:-]*\bworld(?:\s*\(\s*\))?\s*\))", false, "n"},
          {R"(\bEDICT_NUM\s*\(\s*1\s*\))", false, "E"},
          {R"(\bplayerBySlot\s*\(\s*\d+\s*\))", false, "p"},
          {R"(\bsvs\.clients\s*(?:\[\s*0\s*\]|->))", false, "s"}},
         {{"player", "VR_Player", "nextent", "EDICT_NUM", "playerBySlot", "svs.clients"}},
         "the player it is about (activator, owner, enemy, the nearest), or a loop over all (VR_Player, VR_NextPlayer)",
         "p = qc::VR_Player ();\nif (E (p)->health > 0.0f)\n{\n}\n",
         "for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))\n{\n}\n",
         firstOutsideLoop,
         true},
        {"game-math-copy",
         "game",
         {{R"([ \t]*(?:(?:static|inline|constexpr)\s+)*(?:float|double|int|glm::\w+)\s+(?:\w*(?:_|[a-z]))"
           R"((?:Cross|Wrap180|Wrap|AngleNorm|SegDist|SegmentDist|Lerp|Nlerp|Clamp|Smooth|Ease)|)"
           R"((?:cross|wrap180|wrap|angleNorm|segDist|segmentDist|lerp|nlerp|clamp|smooth|ease))\s*\((?!\s*\)))",
           true,
           ""}},
         {mathCopy},
         "geom:: (vr_geom.hpp), or VR_Cross, VR_Wrap180, clamp, VR_Lerp, VR_Smooth, VR_SegmentDistance(Eps) (vr_util.cpp)",
         "float VR_X_Wrap180 (float a)\n",
         "float d = qc::VR_Wrap180 (a);\n"},
        {"game-test-check",
         "game",
         {{R"([ \t]*(?:static\s+)?void\s+\w*[cC]heck\s*\(\s*)"
           R"((?:(?:float|bool)\s+\w+\s*,\s*(?:(?:game::)?Str|const\s+char\s*\*)|)"
           R"((?:(?:game::)?Str|const\s+char\s*\*)\s*\w+\s*,\s*(?:float|bool)\b))",
           true,
           ""}},
         {{"Check", "check"}},
         "VR_Test_Begin/Check/Verdict (vr_testutil.cpp), testkit::Tally (vr_testkit.hpp) or the VR_AGT_* harness",
         "void check (bool ok, const char* what)\n"},
        // The tests' one harness (docs/vr-port/TESTING.md, "Writing a test"; design review 7): no new hand-made
        // tallies, verdict lines or library copies.
        // clang-format off
        {"game-test-tally", "game", {{R"(\b(?:int|float)\s+(?:\w+_)?pass(?:ed)?\b[^;]*[;,]\s*(?:(?:int|float)\s+)?(?:\w+_)?fail(?:ed|s)?\b)", false, "if"}},
         {{"pass", "fail"}}, "VR_Test_Begin(Flags)/Check/Verdict's tally (vr_testutil.cpp) or testkit::Tally (vr_testkit.hpp)",
         "int pass = 0, fail = 0;\n"},
        {"game-test-verdict", "game", {{R"("[^"\n]*(?:%[gdiu]|\d) passed,? (?:%[gdiu]|\d) failed)", false, "\""}}, {{" passed"}},
         // clang-format on
         "VR_Test_Verdict (vr_testutil.cpp) or testkit::verdict (vr_testkit.hpp)",
         "Con_Printf (\"x: %d passed, %d failed\\n\", pass, fail);\n"},
        {"cpp-test-verdict",
         "cpp",
         {{R"("[^"\n]*passed,? %(?:d|i|u|zu) failed)", false, "\""}},
         {{"passed"}},
         "testkit::Tally / testkit::verdict (vr_testkit.hpp)",
         "Con_Printf(\"x: %d passed, %d failed\\n\", pass, fail);\n"},
        // clang-format off
        {"py-test-copy", "py", {{R"(def verdict\()", true, ""}, {R"("C:/OHWorkspace/qvr-kit")", false, "\""}},
         {{"def verdict(", "qvr-kit"}}, "qvrtest.Tally / qvrtest.KIT (Misc/quakevr/qvrtest.py)",
         "def verdict(name):\n"},
        {"sh-test-copy", "sh", {{R"([ \t]*check\s*\(\s*\)\s*\{)", true, ""}}, {{"check"}},
         // clang-format on
         "source qvrtest.sh: check / verdict (Misc/quakevr/qvrtest.sh)",
         "check() {\n"},
        // The impact table (design review 4; ROUND23, "One impact-effect table"): a hit's blood, sparks or
        // splinters and what the thing is made of come from one row, not a new hand-built ladder.
        // clang-format off
        {"game-hit-fx", "game", {{R"(\bparticle2\s*\([^;]*,\s*(?:(?:\w+(?:->|::|\.))?QVR_PARTICLE_PRESET_(?:BLOOD|SPARKS|WOODDUST)_?|)"
           R"(G->(?:TRUE_|AID_LAVA_NAILS_|VR_GRAB_AMMO_POUCH_)|1\.0?f?|5\.0?f?|15\.0?f?)\s*,[^,;]*\)\s*;)", false, "p"}},
         {{"particle2"}}, "VR_ImpactFx / SpawnBlood / VR_HitBlood (vr_crates.cpp; the rows: Quake/vr/vr_impacts.cpp)",
         "bi::particle2 (at, dir * 80.0f, G->AID_LAVA_NAILS_, 24.0f);\n",
         "bi::particle2 (at, glm::vec3 (0.0f, 1.0f, 0.0f), G->MGP_POISE_, 1.0f);\n"},
        {"game-material-ladder", "game", {{R"((?:\bqc::|[(!=&|,?]\s*|\breturn\s+)(?:VR_Hit_Metal|VR_Crate_Wooden|VR_Hit_Armoured)\s*\()", false, "q(!=&|,?r"}},
         {{"VR_Hit_Metal", "VR_Crate_Wooden", "VR_Hit_Armoured"}},
         // clang-format on
         "VR_MaterialOf (vr_crates.cpp) and the impact table's row",
         "if (qc::VR_Hit_Metal (e))\n",
         "float VR_Hit_Metal (Ent e)\n"},
        {"game-test-spawn",
         "game",
         {{R"((?:\bqc::|[;{}]\s*)func_enemy_dispenser_use\s*\(\s*\)\s*;)", false, "q;{}"}},
         {{"func_enemy_dispenser_use"}},
         "VR_Test_Spawn (vr_testutil.cpp): the tests' one spawner, impulse 241's",
         "\tqc::func_enemy_dispenser_use ();\n"},
        // One "is this hand free to grab?" (ROUND23, "One busy-hand check"): a grab's start asks VR_Hand_Free with
        // its exceptions (VR_HANDFREE_*), not its own mix of the force grab's lock and the hand slot's kind.
        {"game-busy-hand",
         "game",
         {{R"((?:\bqc::|[(!=&|,?]\s*|\breturn\s+)VR_Forcegrab_IsHandBusy\s*\()", false, "q(!=&|,?r"},
          {R"((?:->|\.)\s*vr_hold_kind_(?:main|off)\b)", false, "-."}},
         {{"VR_Forcegrab_IsHandBusy", "vr_hold_kind_"}},
         "VR_Hand_Free (player, hand, VR_HANDFREE_* exceptions) (vr_wpnforcegrab.cpp)",
         "if (E (p)->vr_hold_kind_main == 0.0f)\n",
         "if (qc::VR_Hand_Free (p, hand, 0.0f))\n"},
        // Mirrors from one source (design review 10): a game constant's value is not copied into the engine as a
        // literal next to its name (a table row "VR_X", {1.f, 2.f, 3.f} or "VR_X", 0.5f), it is a #define both
        // include.
        {"cpp-qc-constant",
         "cpp",
         {{R"re("(?:VR|QVR)_[A-Z][A-Z0-9_]*"\s*,\s*(?:glm::vec3\s*)?[{(]?\s*-?\.?[0-9])re", false, "\""}},
         {{"\"VR_", "\"QVR_"}},
         "a #define in a Quake/vr/*_shared.h that the game code includes too (vr_agpose_shared.h VR_AGPS_*)",
         "{\"VR_REACH\", 32.f},\n"},
        // A search round a point leaves a list of its own (vr_radiuslist.h), never links through .chain: one link
        // an entity for the whole game, which a nested search (a blast's victim that blows up) links anew. Allowed:
        // a mod's links of its own, and SharedChain.
        {"game-chain",
         "game",
         {{R"((?:->|\.|qfields::|fld::)chain\b)", false, "-.qf"}},
         {{"chain"}},
         "RadiusList (Quake/game/vr_radiuslist.h): the search's own list",
         "e = E (e)->chain.ofs ();\n"},
        // Rendering stays multiview-ready (CODE_STYLE.md, "Rendering stays multiview-ready"; STEREO.md): a GL program
        // made outside gl_shaders.c's GL_CreateProgram has no multiview twin, and vr_multiview_check cannot see it.
        {"gl-program-no-twin",
         "cpp",
         {{R"(\b(?:glProgram|linkProgram|buildProgram|fsrProgram)\s*\()", false, "glbf"}},
         {{"Program"}, false, false, '('},
         "a program in gl_shaders.c (GL_CreateProgram: its twin is made and checked by vr_multiview_check); a compute "
         "or per-eye-for-good program: its allowlist line, with why",
         "glProgram(vertex, fragment);\n"},
        // Whose turn it is in a drawn frame (ARCHITECTURE_GUARDS.md 3.2): a frame number kept and compared decides it by
        // who comes first, so in splitscreen player 1 has the effect and the others go without, or it moves on once a
        // player. What moves on takes the step the view's set-up gives. Left: "drawn in this frame", what is worked out
        // when first asked for, tests. The counts only fall.
        {"frame-test",
         "cpp",
         {{R"([=!]=\s*host_framecount\b(?!\s*[-+]))", false, "=!"}, {R"(\bhost_framecount\s*[=!]=)", false, "h"}},
         {{"host_framecount"}},
         "a step of seat::FramePass (vr_framestep.hpp): WorldStep for what the players share, SeatStep for each one's own",
         "if (st.frame == host_framecount)\n",
         "if (st.frame == host_framecount - 1)\n"},
        // Outside data and text (ARCHITECTURE_GUARDS.md 3.9). A server's number used as an index: past the list's end, or
        // -1 where the message ended there. Allowed: readers that look at it and drop that one thing.
        {"msg-index",
         "engine",
         {{R"(\bMSG_Read(?:Byte|Short|Long|Char)\s*\(\s*\))", false, "M"}},
         {{"MSG_Read"}},
         "MSG_ReadIndex (bytes, limit, what), or MSG_TryIndex where the reader refuses in its own way (common.h)",
         "\tslot = MSG_ReadByte ();\n\tif (slot >= cl.maxclients)\n\t\treturn;\n\tcl.scores[slot].frags = 0;\n",
         "\tslot = MSG_ReadIndex (1, cl.maxclients, \"frags\");\n\tcount = MSG_ReadByte ();\n\tcl.scores[slot].frags = count;\n",
         rawIndex},
        // A map's file name "a;quit" ran quit: a name in a command's text goes through one function.
        {"command-name",
         "engine",
         {{R"(\b(?:Cbuf_AddText|Cbuf_InsertText|Cmd_ExecuteString|runCommand)\s*\()", false, "Cr"},
          {R"(\bva\s*\(\s*"[^\n]*\\n")", false, "v"}},
         {{"Cbuf_", "Cmd_Exec", "runCommand", "va(", "va ("}},
         "Cmd_Quote (name) for the %s (cmd.h)",
         "Cbuf_AddText(\"disconnect; map \" + name);\n",
         "Cbuf_AddText(va(\"map %s\\n\", Cmd_Quote(name)));\n",
         rawCommandName},
    };
}

bool needleHit(const Needle& nd, za::StringView text)
{
    for (const auto& lit : nd.lits)
    {
        for (za::SizeT i = 0; (i = text.find(lit, i)) != npos; ++i)
        {
            if (nd.wordStartOnly && !wordStart(text, i))
            {
                continue;
            }
            if (nd.wordEndOnly && !wordEnd(text, i + lit.size()))
            {
                continue;
            }
            if (nd.then)
            {
                const za::SizeT p = skipSpace(text, i + lit.size());
                if (p >= text.size() || text[p] != nd.then)
                {
                    continue;
                }
            }
            return true;
        }
    }
    return false;
}

// Comments become spaces (newlines kept, so line numbers hold); string and char literals stay.
za::String stripComments(za::StringView t)
{
    za::String      o{t};
    za::SizeT       i = 0;
    const za::SizeT n = t.size();
    while (i < n)
    {
        const char c = t[i];
        if (c == '"' || c == '\'')
        {
            za::SizeT j      = i + 1;
            bool      closed = false;
            while (j < n && t[j] != '\n')
            {
                if (t[j] == '\\')
                {
                    if (j + 1 >= n)
                    {
                        break;
                    }
                    j += 2;
                    continue;
                }
                if (t[j] == c)
                {
                    closed = true;
                    break;
                }
                ++j;
            }
            i = closed ? j + 1 : i + 1;
        }
        else if (c == '/' && i + 1 < n && t[i + 1] == '/')
        {
            while (i < n && t[i] != '\n')
            {
                o[i++] = ' ';
            }
        }
        else if (c == '/' && i + 1 < n && t[i + 1] == '*')
        {
            const za::SizeT e = t.find("*/", i + 2);
            if (e == npos)
            {
                ++i;
                continue;
            }
            for (za::SizeT k = i; k < e + 2; ++k)
            {
                if (o[k] != '\n')
                {
                    o[k] = ' ';
                }
            }
            i = e + 2;
        }
        else
        {
            ++i;
        }
    }
    return o;
}

// The start of every match of a family's patterns, in order and once each (Python's finditer per pattern, the starts
// merged).
za::Vector<za::SizeT> matches(const Regexes& res, const za::Vector<Pattern>& pats, za::StringView text)
{
    za::Vector<za::SizeT> hits;
    for (za::SizeT p = 0; p < pats.size(); ++p)
    {
        const auto& pat   = pats[p];
        za::SizeT   next  = 0; // finditer: the next match starts at or after the last one's end
        auto        tryAt = [&](za::SizeT i)
        {
            std::cmatch m;
            auto        flags = std::regex_constants::match_continuous;
            if (i > 0)
            {
                flags |= std::regex_constants::match_prev_avail;
            }
            if (std::regex_search(text.data() + i, text.data() + text.size(), m, res[p], flags))
            {
                hits.pushBack(i);
                next = i + za::max<za::SizeT>(1, static_cast<za::SizeT>(m.length(0)));
                return true;
            }
            return false;
        };
        if (pat.lineStart)
        {
            for (za::SizeT i = 0; i < text.size();)
            {
                if (i >= next)
                {
                    tryAt(i);
                }
                const za::SizeT nl = text.find('\n', i);
                if (nl == npos)
                {
                    break;
                }
                i = nl + 1;
            }
        }
        else
        {
            for (za::SizeT i = 0; i < text.size();)
            {
                if (!pat.first.empty())
                {
                    i = text.findFirstOf(pat.first, i);
                    if (i == npos)
                    {
                        break;
                    }
                }
                if (i >= next)
                {
                    tryAt(i);
                }
                ++i;
            }
        }
    }
    za::quickSort(hits.begin(), hits.end(), [](za::SizeT a, za::SizeT b) { return a < b; });
    za::Vector<za::SizeT> unique;
    for (const za::SizeT h : hits)
    {
        if (unique.empty() || unique.back() != h)
        {
            unique.pushBack(h);
        }
    }
    return unique;
}

Regexes compiled(const Family& fam)
{
    Regexes res;
    for (const auto& p : fam.patterns)
    {
        res.emplaceBack(p.re.data(), p.re.size(), std::regex::ECMAScript | std::regex::optimize);
    }
    return res;
}

// The family's sites in a text without comments.
za::Vector<za::SizeT> sites(const Family& fam, const Regexes& res, za::StringView text)
{
    za::Vector<za::SizeT> hits = matches(res, fam.patterns, text);
    if (!fam.counts)
    {
        return hits;
    }
    za::Vector<za::SizeT> kept;
    for (const za::SizeT h : hits)
    {
        if (fam.counts(text, h))
        {
            kept.pushBack(h);
        }
    }
    return kept;
}

// The families that don't find their own example (or find `fine`): a rule that sees nothing passes on everything.
za::Vector<za::String> deadRules(const za::Vector<Family>& fams)
{
    za::Vector<za::String> dead;
    for (const auto& fam : fams)
    {
        const auto      res = compiled(fam);
        const za::SizeT n   = needleHit(fam.needle, fam.example) ? sites(fam, res, fam.example).size() : 0;
        if (n != 1)
        {
            dead.pushBack(fmt("the rule {} finds {} sites in its own example, not 1 (families())", fam.id, n));
        }
        if (!fam.fine.empty() && !sites(fam, res, fam.fine).empty())
        {
            dead.pushBack(fmt("the rule {} counts code it calls fine (families())", fam.id));
        }
    }
    return dead;
}

struct Site
{
    int        line;
    za::String text;
};

using Sites = Map<za::String, za::Vector<Site>>; // path -> sites
using Found = Map<za::String, Sites>;            // family -> its sites

za::Vector<za::String> globPosix(const Ctx& ctx, const char* dir, const za::Vector<za::StringView>& exts, bool recursive)
{
    za::Vector<za::String> out;
    for (const auto& p : listFiles(ctx.tree / dir, exts, recursive))
    {
        out.pushBack(relPosix(p, ctx.tree));
    }
    return out;
}

Found scan(const Ctx& ctx, const za::Vector<Family>& fams)
{
    Map<za::String, za::Vector<za::String>> files;
    {
        za::Vector<za::String> cpp;
        for (auto& p : globPosix(ctx, "Quake/vr", {".cpp", ".hpp", ".h", ".inc", ".c"}, true))
        {
            // Quake/vr/iw: blocks of Ironwail's C files, compiled inside them (its README.md): C, without the module's
            // C++ helpers, so checked as Ironwail's files are (not at all).
            if (p.find("/external/") == npos && p.find("Quake/vr/iw/") == npos)
            {
                cpp.pushBack(ZA_MOVE(p));
            }
        }
        sortStrings(cpp);
        // (without what is generated: the declarations and the tables name everything once)
        za::Vector<za::String> game;
        for (auto& p : globPosix(ctx, "Quake/game", {".cpp", ".h"}, true))
        {
            if (p.find("/decls/") == npos && p.find("/gview/") == npos && !endsWith(p, "/game_defs.cpp") &&
                !endsWith(p, "/game_table.cpp") && !endsWith(p, "/game_globals.h") && !endsWith(p, "/game_fields.h") &&
                !endsWith(p, "/game_bi.h"))
            {
                game.pushBack(ZA_MOVE(p));
            }
        }
        sortStrings(game);
        auto misc = [&](const char* ext)
        {
            za::Vector<za::String> v;
            for (auto& p : globPosix(ctx, "Misc/quakevr", {ext}, true))
            {
                if (!endsWith(p, "/qvrtest.py") && !endsWith(p, "/qvrtest.sh"))
                {
                    v.pushBack(ZA_MOVE(p));
                }
            }
            sortStrings(v);
            return v;
        };
        // Ironwail's own C beside the module: only for what the two share (the seats, the players).
        za::Vector<za::String> engine = globPosix(ctx, "Quake", {".c", ".h"}, false);
        for (auto& p : globPosix(ctx, "Quake/vr/iw", {".c", ".h"}, true))
        {
            engine.pushBack(ZA_MOVE(p));
        }
        for (const auto& p : cpp)
        {
            engine.pushBack(p);
        }
        sortStrings(engine);
        files["engine"] = ZA_MOVE(engine);
        files["cpp"]    = ZA_MOVE(cpp);
        files["game"]   = ZA_MOVE(game);
        files["py"]     = misc(".py");
        files["sh"]     = misc(".sh");
    }
    // Every file's text and comment-stripped text, once (read in parallel by the families).
    Map<za::String, za::Pair<za::String, za::String>> texts;
    for (const auto& [lang, list] : files)
    {
        for (const auto& p : list)
        {
            (void)texts[p];
        }
    }
    {
        // (the map is complete: its values stay where they are while the threads fill them)
        za::Vector<za::Pair<const za::String*, za::Pair<za::String, za::String>*>> jobs;
        for (auto& [p, t] : texts)
        {
            jobs.pushBack({&p, &t});
        }
        const unsigned         nThreads = za::max(1u, za::min(16u, za::Thread::hardwareConcurrency()));
        za::Vector<za::Thread> pool;
        for (unsigned w = 0; w < nThreads; ++w)
        {
            pool.emplaceBack([&, w]
            {
                for (za::SizeT k = w; k < jobs.size(); k += nThreads)
                {
                    jobs[k].second->first  = readText(ctx.tree / toPath(*jobs[k].first));
                    jobs[k].second->second = stripComments(jobs[k].second->first);
                }
            });
        }
        for (auto& t : pool)
        {
            t.join();
        }
    }
    Found             found;
    za::Vector<Sites> perFamily;
    perFamily.resize(fams.size());
    za::Vector<za::Thread> pool;
    for (za::SizeT f = 0; f < fams.size(); ++f)
    {
        pool.emplaceBack([&, f]
        {
            const auto& fam = fams[f];
            const auto  res = compiled(fam);
            for (const auto& path : files.at(fam.lang))
            {
                if ((fam.notInTests && path.find("_test") != npos) || (fam.reads && !fam.reads(path)))
                {
                    continue;
                }
                const auto& [raw, text] = texts.at(path);
                if (!needleHit(fam.needle, raw))
                {
                    continue;
                }
                for (const za::SizeT pos : sites(fam, res, text))
                {
                    const za::SizeT before   = pos == 0 ? npos : text.rfind('\n', pos - 1);
                    const za::SizeT ls       = before == npos ? 0 : before + 1;
                    const za::SizeT le       = text.find('\n', pos);
                    const auto      lineText = text.substrByPosLen(ls, le == npos ? npos : le - ls);
                    perFamily[f][path].pushBack({lineAt(text, pos), za::String{trim(lineText)}});
                }
            }
        });
    }
    for (auto& t : pool)
    {
        t.join();
    }
    for (za::SizeT f = 0; f < fams.size(); ++f)
    {
        found[fams[f].id] = ZA_MOVE(perFamily[f]);
    }
    return found;
}

// An allowlist line's key: the family and the path (neither has a space).
za::String allowKey(za::StringView fam, za::StringView path)
{
    za::String k{fam};
    k += ' ';
    k += path;
    return k;
}

} // namespace

int checkCanonical(const Ctx& ctx, const Args& args, Out& out)
{
    const auto             fams  = families();
    const Found            found = scan(ctx, fams);
    Map<za::String, int>   allowed; // allowKey -> count
    za::Vector<za::String> lines;
    bool                   have  = false;
    const za::String       allow = readText(ctx.tree / allowlistPath, &have);
    if (have)
    {
        for (auto raw : splitLines(allow))
        {
            lines.emplaceBack(raw);
            const auto cut  = raw.find('#');
            const auto body = splitWords(cut == npos ? raw : raw.substrByPosLen(0, cut));
            if (body.size() == 3 && allDigits(body[2]))
            {
                allowed[allowKey(body[0], body[1])] = static_cast<int>(toInt(body[2]));
            }
        }
    }
    const auto count = [&](const za::String& fam, const za::String& path) -> za::SizeT
    {
        const auto f = found.find(fam);
        if (f == found.end())
        {
            return 0;
        }
        const auto p = f->second.find(path);
        return p == f->second.end() ? 0 : p->second.size();
    };
    if (args.size() >= 2 && args[0] == "--list")
    {
        const auto f = found.find(args[1]);
        if (f == found.end())
        {
            za::String names;
            for (const auto& fam : fams)
            {
                if (!names.empty())
                {
                    names += ", ";
                }
                names += fam.id;
            }
            out.line("check_canonical: no family {} ({})", args[1], names);
            return 1;
        }
        for (const auto* e : qza::sortedByKey(f->second))
        {
            for (const auto& h : e->second)
            {
                out.line("{}:{}: {}", e->first, h.line, h.text.substrByPosLen(0, 140));
            }
        }
        return 0;
    }
    if (!args.empty() && args[0] == "--tighten")
    {
        za::String o;
        int        changed = 0;
        for (auto raw : lines)
        {
            const auto cut  = raw.find('#');
            const auto body = splitWords(cut == npos ? za::StringView(raw) : raw.substrByPosLen(0, cut));
            if (body.size() == 3 && allDigits(body[2]))
            {
                const za::String fam{body[0]};
                const za::String path{body[1]};
                const int        n   = static_cast<int>(toInt(body[2]));
                const int        now = static_cast<int>(count(fam, path));
                if (now < n)
                {
                    ++changed;
                    if (now == 0)
                    {
                        continue;
                    }
                    const za::String from = fmt("{} {} {}", fam, path, n);
                    const auto       at   = raw.find(from);
                    if (at != npos)
                    {
                        raw.replace(at, from.size(), fmt("{} {} {}", fam, path, now));
                    }
                }
            }
            o += raw;
            o += '\n';
        }
        writeRaw(ctx.tree / allowlistPath, o);
        out.line("check_canonical: {} allowlist line(s) lowered or dropped", changed);
        return 0;
    }
    za::Vector<za::String> problems = deadRules(fams);
    if (!problems.empty())
    {
        for (const auto& p : problems)
        {
            out.line("check_canonical: {}", p);
        }
        return 1;
    }
    za::SizeT total = 0;
    for (const auto& fam : fams)
    {
        for (const auto* e : qza::sortedByKey(found.at(fam.id)))
        {
            const auto& [path, hits] = *e;
            total += hits.size();
            const auto a = allowed.find(allowKey(fam.id, path));
            const int  n = a == allowed.end() ? 0 : a->second;
            if (static_cast<int>(hits.size()) > n)
            {
                za::String where;
                for (const auto& h : hits)
                {
                    if (!where.empty())
                    {
                        where += ", ";
                    }
                    where += za::toString(h.line);
                }
                problems.pushBack(
                    fmt("{}: {} {} site(s), {} allowed (lines {}): use {}", path, hits.size(), fam.id, n, where, fam.use));
            }
        }
    }
    int stale = 0;
    for (const auto& [key, n] : allowed)
    {
        const za::SizeT space = key.find(' ');
        if (static_cast<int>(count(za::String{key.substrByPosLen(0, space)}, za::String{key.substrByPosLen(space + 1)})) < n)
        {
            ++stale;
        }
    }
    if (!problems.empty())
    {
        for (const auto& p : problems)
        {
            out.line("check_canonical: {}", p);
        }
        out.line(
            "check_canonical: {} new copy/copies of a canonical helper (docs/vr-port/CODE_STYLE.md, "
            "'Canonical helpers'; a meant one: a line in {} with its reason)",
            problems.size(),
            allowlistPath);
        return 1;
    }
    const za::String note = stale ? fmt("; {} allowlist line(s) above today's count: run --tighten", stale) : za::String();
    out.line("check_canonical: {} families, {} allowed sites, no new copies{}", fams.size(), total, note);
    return 0;
}

} // namespace qvrc
