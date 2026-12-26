export const meta = {
  name: 'vulkan-piece-2',
  description: 'One piece of the Vulkan port: built in its own worktree, reviewed by someone who did not write it, mended, landed on agent/vulkan after the pieces it stands on',
  phases: [{ title: 'Build' }, { title: 'Review' }, { title: 'Mend and land' }],
}
const { id, tree, notes, after } = args
if (!id || !tree) throw new Error('args: {id, tree, notes, after: [piece ids that must have landed before this one lands]}')
const first = after || []

const T = `C:/OHWorkspace/qvr-agents/${tree}`
const V = 'C:/OHWorkspace/qvr-agents/vulkan'
const COMMON = `
You work on moving Quake VR: UNLEASHED (a VR port of Quake on the Ironwail engine, C and C++) from OpenGL to Vulkan on Windows, Linux and the standalone Quest headsets, with the same picture and features and better speed. PC and Linux: Vulkan 1.3. Every Quest (3, 3S, Pro, 2) and "-vkmobile" on a PC: a device asked for as Vulkan 1.1 with extensions by name. OpenGL goes away completely at the end. The author has decided that; it isn't up for discussion.

THE PIECE: ${id}. Its row in section 11 of the design says what it owns, what it needs, how many lines and what its check is.
THE DESIGN: ${V}/docs/vr-port/vulkan/DESIGN.md (about 1000 lines, some very long: read it with the Read tool in parts of 100 lines; grep cuts long lines). Read whole: sections 1, 2, 11 (your row, "Side by side", "How a piece goes", "The reference") and every section that your row touches. It is the contract: names, types and rules in it are what forty other workers write against. Beside it: DECISIONS.md is the author's word; PROBES.md what the drivers do and what it costs, measured; CAPS.md what the devices can do; the MAP_*.md files say where OpenGL sits today, with file and line; PROGRESS.md what has landed; GL_NUMBERS.md and DUMP_NAMES.md once A2 has landed.
NOTES TO THE PIECE: ${V}/docs/vr-port/vulkan/mail/${id}.md, if it is there: what other pieces found out for you. Read it first. Before the landing each point has its answer below it (what was done, or why not) and the file's last line starts with DONE; vk_land.sh refuses the piece otherwise. New notes can come in with a merge of agent/vulkan. What a later piece must know goes to the end of mail/<its id>.md in your own branch (a new file is fine), short.
YOUR TREE: ${T}, branch agent/${tree}, made by: bash ${V}/Misc/quakevr/vulkan/vk_agent.sh ${tree}   (run it again if in doubt: it only finishes what is missing). Work there and nowhere else. ${V} is where pieces are put together: read it, never edit it.
${first.length ? `BEFORE THIS PIECE: ${first.join(', ')} must be in agent/vulkan before you land (a line each in ${V}/docs/vr-port/vulkan/PROGRESS.md, on the branch agent/vulkan). You may begin on their unfinished work, as the notes below say, but never land it for them.` : ''}

What differs from your standing rules, for this port:
- You branch from and merge agent/vulkan, never next. No round notes, no checklist lines, no questions to the author: what they must know goes into your answer.
- No limit of tool calls. The piece is done when its check has run and passed, not when it compiles. If the row's check can't be met because the row is wrong, do the nearest true check and say so. Never call something checked that you didn't run.
- Only the files the row names are yours. A needed change in another's file: the smallest line that works, and name it in your answer; a change to the headers of section 2 (qvk.h, vk_native.h, vk_local.h, r_passes.h): only if nothing else works, and name it as a contract change with its reason.
- Android and Linux builds are allowed when the check asks for them (C:/OHWorkspace/qvr-kit/README.md, C:/OHWorkspace/qvr-kit/linux/README.md, Android/README.md).
- Commit often on your branch, each commit a state that builds. Messages end with the Co-Authored-By line that your own rules give you, if they do. No name of a model anywhere in the tree.

The machine is shared with another session's workers and has crashed under load:
- Games: put SLOTS=6 before every run.sh, check.py and golden.py call (SLOTS=6 bash ...): six games at once on the whole PC. You yourself run at most two at a time (golden.py --jobs 2). Every game is silent and hidden.
- Speed figures taken while others work are worth nothing: write the script, try it once, say that the real run is for a quiet hour. Never claim the PC for yourself (run.sh --exclusive).
- A script that checks or measures ends within about a minute; longer ones are split into parts that run side by side, or go to the background.
- A new kind of GPU work runs under the validation layer first: a fault of ours can hang the driver, and this PC has had blue screens.
- The headset: only if the row or the notes below ask for it, always between "bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire ${tree} <minutes>" and "... release ${tree}", released by a trap in the script, minutes at a time: others wait for it. Only the Quest 3, its serial (the kit's QUEUE.md has it) named with -s in every adb call and in ANDROID_SERIAL; another headset that shows up isn't yours to touch. Leave on it what was on it.
- Drive C: is short of space: big outputs go to F:/QVR-Work/vktrees/${tree}_out/.

The shell: Git Bash. A hook refuses inline loops, heredocs, $(...) and backticks in a command, and every deletion: write a script file into ${T}/scratch/ and run that; leave leftovers there. Read files with Read, Grep and Glob, not with cat or grep in Bash: when a hook rewrites one call of a batch the permission check refuses the others. In Python on this PC "bash" is WSL's: name C:/Program Files/Git/bin/bash.exe. run.sh draws only with -Draw. A command that a permission check refuses: don't get it done another way, report it. Nothing is downloaded or installed.
Validation: the SDK at F:/QVR-Work/gpulight/VulkanSDK (1.4.370: headers, glslc, spirv-val, layer). On Windows by VK_ADD_LAYER_PATH=F:/QVR-Work/gpulight/VulkanSDK/Bin, VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation, VK_LOADER_LAYERS_DISABLE=~implicit~, VK_LAYER_VALIDATE_SYNC=1, VK_LAYER_SYNCVAL_SHADER_ACCESSES_HEURISTIC=1. WSL archlinux has lavapipe and the layer 1.4.363 (VK_INSTANCE_LAYERS). For the Quest the layer is at F:/QuakeVRDev/vulkan-validation-android/1.4.370.0; Misc/quakevr/vulkan/probe/ (run_probe.py --validate-all, HeadsetLayer in probe_base.cpp) shows how it is loaded without an app setting. The probes there are working Vulkan code for most of what the design asks for: look there before you write. RenderDoc: captures only, never a replay (the PC crashed).
Names, e-mail addresses and paths of the author never go into anything that leaves this PC, and this branch is on GitHub for all to read. You push nothing: the coordinator does.

Code: the project's docs/vr-port/CODE_STYLE.md. Comments are short and say why. C files of the core are C11. Format before each commit: python Misc/quakevr/clang_checks.py format --fix.

Notes for this piece from the coordinator:
${notes || '(none)'}
`

const CHECKS = { type: 'array', items: { type: 'object', properties: {
  what: { type: 'string' }, command: { type: 'string' }, result: { type: 'string', description: 'the lines that show it, verbatim, short' }, passed: { type: 'boolean' } },
  required: ['what', 'command', 'result', 'passed'] } }
const STRINGS = { type: 'array', items: { type: 'string' } }

const BUILD = { type: 'object', properties: {
  status: { type: 'string', enum: ['done', 'partly', 'blocked'] }, commit: { type: 'string' }, summary: { type: 'string', description: 'what stands now, plain words, at most 15 lines' },
  checks: CHECKS, left: { ...STRINGS, description: 'what the row asks for and is not there' }, contractChanges: STRINGS, othersFiles: { ...STRINGS, description: 'files of other pieces that were touched, and why' },
  forOthers: { ...STRINGS, description: 'what the workers of later pieces must know, not in the design' }, designErrors: { ...STRINGS, description: 'what the design says and is not so, with the evidence' }, blocked: { ...STRINGS, description: 'refused commands, missing things' } },
  required: ['status', 'commit', 'summary', 'checks', 'left', 'contractChanges', 'othersFiles', 'forOthers', 'designErrors', 'blocked'] }

const REVIEW = { type: 'object', properties: {
  verdict: { type: 'string', enum: ['land', 'mend', 'redo'] }, why: { type: 'string' }, checks: CHECKS,
  faults: { type: 'array', items: { type: 'object', properties: {
    severity: { type: 'string', enum: ['breaks', 'costly', 'minor'] }, where: { type: 'string' }, fault: { type: 'string' }, evidence: { type: 'string', description: 'run or read, and what was seen' }, fix: { type: 'string' } },
    required: ['severity', 'where', 'fault', 'evidence', 'fix'] } },
  notChecked: STRINGS },
  required: ['verdict', 'why', 'checks', 'faults', 'notChecked'] }

const LAND = { type: 'object', properties: {
  landed: { type: 'boolean' }, commit: { type: 'string', description: 'agent/vulkan after the landing, or the branch if not landed' }, summary: { type: 'string' },
  handled: { type: 'array', items: { type: 'object', properties: { fault: { type: 'string' }, outcome: { type: 'string', enum: ['fixed', 'not a fault', 'left'] }, why: { type: 'string' } }, required: ['fault', 'outcome', 'why'] } },
  checks: CHECKS, left: STRINGS, contractChanges: STRINGS, forOthers: STRINGS, designErrors: STRINGS, blocked: STRINGS },
  required: ['landed', 'commit', 'summary', 'handled', 'checks', 'left', 'contractChanges', 'forOthers', 'designErrors', 'blocked'] }

const worker = { agentType: 'qvr-agent' }

phase('Build')
const built = await agent(`${COMMON}
YOUR JOB: build piece ${id}, whole, and run its check. Someone who hasn't seen your work reviews it next and will run your check again, so what you report must be what happened.
Begin with the tree, the notes to the piece, the design, then the code that is there today; write when you know what the callers need. Commit everything (nothing uncommitted at the end), don't land it: the last worker does. Answer through the structured output.`,
  { ...worker, label: `${id} build`, phase: 'Build', schema: BUILD })
if (!built) return { id, error: 'the builder died', built }
if (built.status === 'blocked') return { id, built }

const reviewPrompt = (what) => `${COMMON}
YOUR JOB: review ${what} in ${T} (branch agent/${tree}; the change is "git -C ${T} diff agent/vulkan...agent/${tree}"${first.length ? `; what in it belongs to ${first.join(', ')} is not under review` : ''}). You didn't write it. Try to break it.
The builder's report, which is a claim and not a proof:
${JSON.stringify(built, null, 1)}

1. Read the whole change, file by file, against its row, the contract of section 2 and the rules of the design. A later worker must be able to build on it without reading its insides.
2. Run the row's check yourself. Then ask of each check whether it could fail at all: plant a fault (in the tree, uncommitted, taken out again with "git -C ${T} checkout -- <file>" of that one file) and see it noticed.
3. Look for what the check doesn't cover: lifetimes, sizes of 0, the second use, map changes, both eyes, the other two platforms, an error path, a thread, a stale handle, validation messages.
4. Edit nothing for good: leave the tree as you found it (git status clean). A fault needs evidence: a run, or the line that shows it. Say which of the two. No faults of taste; a fault is a wrong result, a broken contract, a missing part of the row, a check that proves nothing, a cost that somebody pays later.
Verdict "land" if only minor things are left, "mend" if something breaks or is costly, "redo" only if the approach itself is wrong. Answer through the structured output.`

const landPrompt = (review) => `${COMMON}
YOUR JOB: finish piece ${id} in ${T} and land it. The builder's report:
${JSON.stringify(built, null, 1)}
The review:
${JSON.stringify(review, null, 1)}

1. Take each fault: look at the evidence yourself; mend it if it is one, at its cause; if it is none, say why. Faults that break or are costly are not left, nor is anything of the row that is missing, unless it can't be done now: then say what stands in the way. Look for the same fault in the places beside it.
2. Commit.${first.length ? ` Then see that ${first.join(', ')} are in agent/vulkan (PROGRESS.md there). If one is missing: a script of yours in the background that looks once a minute and ends when it is there or after 60 minutes; as often as needed, up to four hours in all; then answer landed: false and say what is missing.` : ''} Merge agent/vulkan into your branch ("git -C ${T} merge agent/vulkan"), mend conflicts keeping both sides, run the row's whole check once more on the merged state.
3. Correct DESIGN.md where the piece showed it wrong (short, in place, no history), and answer the notes in mail/${id}.md, in your branch.
4. Land: SLOTS=6 bash ${V}/Misc/quakevr/vulkan/vk_land.sh ${tree} ${id} "<what stands now, one line of at most 25 words, no | in it>"   It merges, builds, plays a short game and takes the merge back if one of them fails; "REFUSED: agent/vulkan moved on" means: merge it, check what the merge touched, land again.
Answer through the structured output; landed is true only if the script said LANDED.`

let landed = null
for (let round = 1; round <= 2; round++) {
  phase('Review')
  const review = await agent(reviewPrompt(round === 1 ? `piece ${id}` : `piece ${id} after a first round of mending; the first round's result: ${JSON.stringify(landed)}. Look above all at what was mended or left, and at what stopped the landing,`),
    { ...worker, label: `${id} review${round > 1 ? ' 2' : ''}`, phase: 'Review', schema: REVIEW })
  if (!review) { log(`${id}: the reviewer died in round ${round}`); return { id, built, landed, error: 'no review: nothing landed unreviewed' } }
  log(`${id} review ${round}: ${review.verdict}, ${review.faults.length} faults (${review.faults.filter(f => f.severity === 'breaks').length} break something)`)
  phase('Mend and land')
  landed = await agent(landPrompt(review), { ...worker, label: `${id} mend and land${round > 1 ? ' 2' : ''}`, phase: 'Mend and land', schema: LAND })
  if (landed && landed.landed) return { id, built, review, landed, rounds: round }
  log(`${id}: not landed in round ${round}${landed ? ': ' + landed.summary.slice(0, 200) : ' (the worker died)'}`)
  if (!landed) landed = { summary: 'the mending worker died; look at the branch as it is' }
}
return { id, built, landed, rounds: 2 }

// piece_workflow.js -- how a piece of the Vulkan port was built, reviewed by a second worker, mended and landed: the three prompts and what each
// answers. A script for Claude Code's workflows (args: {id, tree, notes, after: [ids]}); for any other agent, take the texts COMMON, "build",
// reviewPrompt and landPrompt by hand. The author's PC and its folders are named in it. See docs/vr-port/vulkan/HANDOFF.md.
