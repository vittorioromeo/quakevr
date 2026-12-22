"""Exercise the actual build gate on an isolated source tree. Pass the built qvr_checks executable."""
from pathlib import Path
import subprocess
import sys
import tempfile


def main(checker):
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        rules = root / "Misc/quakevr"
        rules.mkdir(parents=True)
        for name in ("seat_local_reviewed", "seat_state_legacy", "seat_state_allowlist", "native_state"):
            (rules / (name + ".txt")).touch()
        src = root / "Quake/vr/test.cpp"
        src.parent.mkdir(parents=True)
        # (The check refuses a folder with no source in it.)
        game = root / "Quake/game"
        game.mkdir()
        (game / "empty.cpp").touch()
        (root / "Quake/empty.c").touch()
        engine = src.parent / "engine_modules.txt"
        engine.touch()
        registry = src.parent / "modules.txt"
        registry.write_text("shared stateless vr/test\n", encoding="utf-8")

        def probe(code, error=None, *options, absent=None):
            src.write_text(code, encoding="utf-8")
            run = subprocess.run([checker, "--tree", tmp, "seat_state", *options],
                                 capture_output=True, text=True)
            log = run.stdout + run.stderr
            if (run.returncode == 0) != (error is None) or (error and error not in log) or (absent and absent in log):
                raise RuntimeError(f"{code}: {run.returncode} {log}")

        probe("seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local> pose; // cl.maxclients")
        probe("void f() { seat::at(0); }", "@seat::at")
        probe("void f() { poses.forEachStored(visit); }", "@forEachStored")
        # One player's reset (ClientState): never every seat, in the function it names or in its own braces.
        reset = 'mem::Reset r{"x", mem::ResetEvent::%s, mem::ResetPhase::State, %s};'
        wipe = "void wipe(const SeatCtx& ctx) { poses.forEachStored(visit); }\n"
        never = "forEachStored in a ClientState reset"
        probe(wipe + reset % ("ClientState", "&wipe"), never)
        probe(wipe + reset % ("ClientState", "&poses::wipe"), never)
        probe(reset % ("ClientState", "[](const SeatCtx&) { poses.forEachStored(visit); }"), never)
        probe("void own(const SeatCtx& ctx) { poses.get(ctx) = {}; }\n" + wipe + reset % ("ClientState", "&own"),
              "@forEachStored: 1", absent=never)
        probe("int pose; // seat-shared: trust me", "|pose")
        probe("int pose(3);", "|pose")
        probe("#define HIDDEN int x;\nHIDDEN", "|x")
        probe("#define DEF(n) int n = 0;\nDEF(x)", "|n")
        probe("#define HIDDEN \\\n int multi;\nHIDDEN", "|multi")
        probe("State s(DEFAULT_X);", "|s")
        probe("State s(make());", "|s")
        probe("#define HIDDEN int macroState = 0;\nHIDDEN;", "|macroState")
        probe("int pose(value);", "|pose")
        probe("enum class Mode; enum struct Axis; enum class State : int;")
        probe("enum Mode mode;", "|mode")
        probe("struct S state = cond ? one : two;", "|state")
        probe("struct S { static inline int hp = 100; };", "|hp")
        probe("void f() { static int x; }", "local static storage")
        probe("extern int initialized = 42;", "|initialized")
        probe("extern int initialized{42};", "|initialized")
        probe("extern int onlyDeclared;")
        probe("struct Holder { int* p; }; const Holder h{nullptr};", "|h")
        probe("struct Inner { mutable int x; }; struct Outer { Inner in; }; const Outer o{};", "|o")
        probe("using IntPtr = int*; const IntPtr p = nullptr;", "|p")
        probe("namespace s = qvr::seat; void f(){s::at(0);}", "@seat::at")
        probe("void f(){int n=p->maxclients-1;while(i<=n){}}", "@loop:")
        probe("void f(){int n=p->maxclients+0;for(int i=0;i<n;++i){}}", "@loop:")
        probe("void f(){int n=int(p->maxclients);while(i<n){}}", "@loop:")
        probe("struct B { mutable int hp; }; const B box{};", "|box")
        probe("int* const ptr = new int(0);", "|ptr")
        probe("const za::UniquePtr<State> state{};", "|state")
        probe("template <int = 0> int hidden = 0;", "|hidden")
        probe("[[maybe_unused]] int attr = 0;", "|attr")
        probe("alignas(16) int aligned = 0;", "|aligned")
        probe("using namespace qvr::seat; void f(){ at(0); }", "@seat::at")
        probe("using D = qvr::seat::Dispatch; void f(){ D::view({}); }", "@Dispatch::view")
        probe("void f(){ qcvm->time = 3; }", "@qcvm")
        probe("int x(-1), y(+2), z;", "|z")
        probe("int x(-1);", "|x")
        probe("float x(.5f);", "|x")
        probe("float x(-.5f);", "|x")
        probe("seat::PerSeat<Pair<int, int>>* p;", "|p")
        probe("seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local>& ref = other;", "|ref")
        probe("seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local> x, *p;", "|p")
        probe("void f(){ obj.cl = other->sv; }")
        probe("void f(){ for(int i=1;i<=p->maxclients;++i) {} }", "@loop:")
        probe("void f(){ int n=svs.maxclients; for(int i=0;i<n;++i) {} }", "@loop:")
        probe("void f(){ const auto n=p->maxclients; while(i<n) {} }", "@loop:")
        probe("void f(){ const int n=ctx.client().maxclients; while(i<n) {} }", "@loop:")
        probe("void f(){ auto n=za::min(cl.maxclients, 4); while(i<n) {} }", "@loop:")
        probe("void f(){ int n{p->maxclients}; while(i<n) {} }", "@loop:")
        probe("void f(){ int n=p->maxclients; { int n=3; while(i<n) {} } }")
        probe("void f(){ int n=p->maxclients; { int n=3; } while(i<n) {} }", "@loop:")
        probe("void f(){ for(int i=svs.maxclients+1;i<100;++i) {} for(int i=0;i<5;++i) {} }")
        probe("void f(){ int n=print(x, svs.maxclients); while(i<n) {} }")
        probe("void f(){ int n=svs.maxclients; n=10; while(i<n) {} }")
        probe("void f(){ int n=svs.maxclients; } void g(int n){ while(i<n) {} }")
        probe("Outer<seat::PerSeat<int, seat::Lifetime::Managed, seat::Replication::Local>> pose;", "|pose")
        probe("void f(){ for(int i=1;i<=cl.maxclients;++i) {} }", "@loop:")
        probe("void f(){ for(int i=1;i<=ctx.client().maxclients;++i) {} }", "@loop:")
        probe("void f(){ for(int i=0;i<cl_numvisedicts;++i) {} }", "@loop:")
        probe("void f(){ auto view = seat::currentCtx(); }", "@currentCtx")
        probe("int raw;", "--accept", "--accept")
        probe("int raw;", "|raw", "--tighten")
        world = 'qvr::seat::SharedWorld<int, seat::Replication::Authoritative> state{"map"};'
        connection = 'qvr::seat::PerConnection<int, seat::Replication::Authoritative> state{"preferences"};'
        probe(connection, "review PerConnection")
        mapped = connection.replace("PerConnection", "PerMapConnection")
        probe(mapped, "review PerMapConnection")
        probe("seat::PerMapConnection<int, Policy>* state;", "|state")
        probe(world, "review SharedWorld")
        probe('seat::SharedWorld<int, seat::Replication::Authoritative> state("map");', "review SharedWorld")
        asset = 'mem::AssetCache<Models> state{"model files"};'
        site = 'static qvr::jobs::Site state{"rig fit"};'
        probe(asset, "review AssetCache")
        probe(site, "review jobs::Site")
        scratch = 'mem::Scratch<Work> state{"blend"};'
        cache = 'mem::Cache<Work> state{"blend", mem::MapChange};'
        probe(scratch, "review Scratch")
        probe(cache, "review Cache")
        probe("mem::Cache<Work>::Entry state;", "|state")
        probe("seat::Cache<Work> state;", "|state")
        probe("mem::PerSeat<Work> state;", "|state")
        probe("mem::Scratch<Work>& state = other;", "|state")
        counter = "qvr::mem::ServerCounter state{};"
        probe(counter, "review ServerCounter")
        reset = 'qvr::mem::Reset state{"scene", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &clear};'
        probe(reset, "review mem::Reset")
        tls = "thread_local int state;"
        probe(tls, "review thread_local")
        probe("thread_local int state, other;", "test.cpp|other")
        replica = 'mem::ReplicatedMap<Map, reset> state{"host", "replica"};'
        probe(replica, "requires a shared replicated module")
        registry.write_text("shared replicated vr/test\n", encoding="utf-8")
        probe(replica, "review ReplicatedMap")
        inventory = rules / "seat_state_allowlist.txt"
        inventory.write_text("Quake/vr/test.cpp|state ReplicatedMap Shared lifetime\n", encoding="utf-8")
        probe(replica)
        probe("mem::ReplicatedMap<Map, reset>* state;", "|state")
        inventory.write_text("", encoding="utf-8")
        registry.write_text("shared stateless vr/test\n", encoding="utf-8")
        sink = "seat::LocalSink<Hooks> state;"
        probe(sink, "review LocalSink")
        process = "qvr::mem::Process<Clock> state;"
        probe(process, "requires a shared process module")
        registry.write_text("shared process vr/test\n", encoding="utf-8")
        probe(process, "review Process")
        probe("mem::Process<Clock>* state;", "|state")
        inventory = rules / "seat_state_allowlist.txt"
        for kind, code in (("SharedWorld", world), ("PerConnection", connection), ("PerMapConnection", mapped), ("thread_local", tls),
                           ("AssetCache", asset), ("jobs::Site", site), ("mem::Reset", reset), ("ServerCounter", counter), ("Scratch", scratch), ("Cache", cache), ("LocalSink", sink), ("Process", process)):
            row = f"Quake/vr/test.cpp|state {kind} One reason\n"
            inventory.write_text(row, encoding="utf-8")
            probe(code)
            probe("", "unused")
            probe("int state;", "|state")
            probe('jobs::Site* state;', "|state")
            probe('mem::Reset* state{};', "|state")
            probe('mem::Reset& state = other;', "|state")
            probe('mem::Reset::ClearValue state{};', "|state")
            probe('mem::Reset state{}, *other;', "|other")
            probe('mem::AssetCache<Models>* state;', "|state")
            if kind != "SharedWorld":
                probe(world, "review SharedWorld")
            inventory.write_text(row * 2, encoding="utf-8")
            probe(code, "expected one storage type")
        inventory.write_text("", encoding="utf-8")
        probe("seat::PerConnection<int, Policy>* state;", "|state")
        probe("int state;", "|state")
        device = "qvr::mem::Device<GPU> state;"
        probe(device, "requires a client module")
        registry.write_text("client local vr/test\n", encoding="utf-8")
        probe(device, "review Device")
        inventory.write_text("Quake/vr/test.cpp|state Device GPU cache\n", encoding="utf-8")
        probe(device)
        probe("mem::Device<GPU>* state;", "|state")
        src.write_text("", encoding="utf-8")
        inventory.write_text("", encoding="utf-8")
        src = root / "Quake/fixture.c"
        inventory.write_text("Quake/fixture.c|clock NativeProcess Process clock\n", encoding="utf-8")
        engine.write_text("server fixture\n", encoding="utf-8")
        probe("double clock;", "|clock")
        engine.write_text("shared fixture\n", encoding="utf-8")
        probe("double clock;")
        probe("double clock;\nint unreviewed;", "|unreviewed")
        probe("", "unused NativeProcess")
        inventory.write_text("", encoding="utf-8")
        probe("void f(void){static int calls;}", "@localStatic")
        probe("void f(void){cl.time = 0;}", "@cl")
        src.unlink()
        src = game / "fixture.cpp"
        probe("void f(){ thread_local int counter; }", "local static storage")
        probe("int state;", "Quake/game/fixture.cpp|state")
        probe("void f(){ cl.time = 0; }", "@cl")
        probe("const int rows[][2]={{1,2},{3,4},{5,6}}; int state;", "|state")
        probe("void f(){ cls.state = 0; }", "@cls")
        src.unlink()
        src = game / "ad/fixture_test.cpp"
        src.parent.mkdir()
        state = "#ifdef QVR_TESTS\nint sample;\n#endif\n"
        probe(state, "review TestFixture")
        inventory.write_text("Quake/game/ad/fixture_test.cpp|sample TestFixture Server case\n", encoding="utf-8")
        probe(state)
        probe(state + "int other;", "|other")
        probe("#ifdef QVR_TESTS\n#else\nint sample;\n#endif", "|sample")
        probe("int sample;", "|sample")
        print("seat_state regression checks passed")


if __name__ == "__main__":
    main(sys.argv[1])
