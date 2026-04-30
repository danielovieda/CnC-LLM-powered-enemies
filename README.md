# Local-LLM Strategic AI for an RTS Engine

A local LLM (Ollama) drives the strategic AI for Command & Conquer: Red Alert,
replacing the engine's scripted strategic decision system with LLM-generated
strategy under hard real-time constraints.

> This repository is a fork of EA's open-source Red Alert release.
> All original EA source files are preserved under their original
> license; see `ORIGINAL_README.md` for the upstream README. This README
> describes the modifications layered on top.

## What this demonstrates

- **Non-blocking C++ ↔ local LLM IPC.** A WinHTTP worker thread posts
  battlefield snapshots to a local Ollama endpoint and parses the
  response off the game thread. The game thread never blocks on
  network. See `REDALERT/LLMADVISOR.CPP` (`LLMAdvisor_Init`,
  `LLMAdvisor_Tick`, `LLMAdvisor_Snapshot_Advice`).
- **Constrained strategy schemas.** The model picks from a small fixed
  menu (`GROW`, `ARMY_BUILD`, `SIEGE_PREP`, `PUSH_BUILDING`,
  `PUSH_UNIT`, `STAGE_ATTACK`, `BUILD_DEFENSES`, `DEFEND`,
  `SURRENDER`, `ABB`) plus optional target/unit fields. The system
  prompt is baked into a custom Ollama model defined in
  `Modelfile.ra-commander`; output is validated through enum tables in
  `LLMADVISOR.CPP` so any hallucinated value parses to the
  `*_NONE` sentinel and is silently dropped.
- **Engine-side override systems for real-time guarantees.** Several
  override layers fire regardless of (or in spite of) LLM output to
  prevent degenerate behavior — auto-aggression, sledgehammer (anti-
  hoarding), finish-him redirection, surrender cooldowns, recall
  bypass. Tunables and gating defaults live in `REDALERT/AIBOOST.CPP/.H`
  with optional runtime override via `AIBOOST.INI`.
- **Thread-safe shared state.** A per-house `LLMAdvice` array
  (`g_advice[HOUSE_COUNT]`) lives behind a Win32 `CRITICAL_SECTION`.
  Only validated enum ints / bools cross the worker→game-thread
  boundary — no pointers, no strings — so a malformed response cannot
  crash the engine. See the invariants block at the top of
  `LLMADVISOR.CPP`.
- **Python pipeline for fine-tuning data.** `score_training_data.py`
  converts per-game JSONL decision logs into reward-scored training
  pairs ready for QLoRA fine-tuning (Unsloth) of a smaller, real-time-
  capable model.

## Architecture

At engine startup, `LLMAdvisor_Init()` (called from
`REDALERT/INIT.CPP:3577`) spawns a single worker thread and opens a
reusable WinHTTP session against the local Ollama server at
`http://127.0.0.1:11434/api/generate`. The custom model
`ra-commander` (built from `Modelfile.ra-commander`, currently
`FROM qwen2.5:14b-instruct`) is the default endpoint target.

Per-frame, each AI house runs `HouseClass::AI()`
(`REDALERT/HOUSE.CPP:2873`). Inside that tick, `LLMAdvisor_Tick(this)`
(`HOUSE.CPP:2966`) is called: the game thread builds a JSON snapshot
of the supplied house (own + enemy buildings/units/credits/power,
deltas, derived signals) into a request buffer behind the critical
section, signals the worker, and returns immediately. The publish is
self-throttled to one snapshot per ~15s real time per house. If the
worker hasn't drained the previous request, the publish is skipped —
the game never blocks waiting on the model.

The worker drains the buffer, posts to Ollama, and parses the JSON
response into one `LLMAdvice` entry per active AI house. Every
unit/structure/strategy enum is looked up against the validation
tables in `LLMADVISOR.CPP`; anything off-menu collapses to a sentinel.
The validated advice is stored in `g_advice[house_id]` under the
critical section. Game-thread consumers — `Recall_Scarce_Units`,
`Apply_Stuck_Actions`, `Execute_Staging`, `Apply_Tactical_Orders`,
`Enforce_Pursuit_Leash`, `AI_Attack`, and others in `HOUSE.CPP` —
read a copy via `LLMAdvisor_Snapshot_Advice(this->ID)` on subsequent
frames and act on it.

Behavior tunables and override defaults live in `REDALERT/AIBOOST.CPP`
(struct `AIBoostSettings` declared in `AIBOOST.H`). These are knobs
the LLM does *not* control — game-speed multiplier, AI-only spectator
mode, harvester load balancing, super-weapon fire chance, dynamic IQ
clamps, forced strategy mode, etc. Several of these (e.g.
`AIHarvesterHuntMadness`) ship at `0` by default because raw model
output combined with an aggressive engine knob produced degenerate
play in practice. An optional `AIBOOST.INI` placed next to the binary
overrides any default at startup (`AIBoost_Init`).

Key files:

| File | Role |
|---|---|
| `REDALERT/LLMADVISOR.CPP/.H` | Worker thread, WinHTTP I/O, snapshot serializer, response parser, advice store, JSONL decision log |
| `REDALERT/AIBOOST.CPP/.H` | Tunable knobs, INI override, strategy enums |
| `REDALERT/HOUSE.CPP` | Per-house AI dispatch (`HouseClass::AI`); all consumer call sites for `LLMAdvisor_Snapshot_Advice` |
| `REDALERT/INIT.CPP` | `LLMAdvisor_Init()` startup hook |
| `Modelfile.ra-commander` | Ollama model definition (base model + system prompt + sampling parameters) |
| `score_training_data.py` | JSONL → scored training pairs |

## Why this approach

A local LLM was chosen over a hosted model for three reasons. Latency
under real-time constraints — every per-call hop matters when the
engine ticks at ~15 Hz, and a remote API adds variable network
latency on top of inference. No per-call cost — the model runs free
on the developer's box, which matters when you're collecting hundreds
of games of training data. Full control over the model and the
serving stack — the system prompt, sampling parameters, quantization,
and concurrency are all knobs in `Modelfile.ra-commander` and the
local Ollama config, not buried behind a vendor SDK.

The output schema is a small fixed menu rather than free-form. With a
stochastic model, free-form output cannot be made real-time-safe: the
engine cannot wait an unbounded amount of time to interpret novel
structured output, and there's no way to recover gracefully when the
model emits something the engine doesn't recognize. A constrained menu
collapses unrecognized output to a no-op sentinel and lets the engine
fall back to its existing scripted heuristics. The model can still be
"creative" in *which* strategy/target it picks; it cannot invent a new
strategy class at runtime.

The override systems exist because the unglamorous truth of shipping
LLM systems is that the model is roughly 10% of the code and the
guardrails are the rest. A 14b instruct model running unsupervised on
this snapshot will, in practice, hoard armor for 20+ minutes,
repeatedly attack turret rings head-on, and never use superweapons.
The override layers in `HOUSE.CPP` (auto-aggression, sledgehammer,
finish-him, surrender cooldown, etc.) are the result of empirical
observation, and several `AIBOOST` knobs ship disabled by default
because the same observation showed they only work when the model is
already making decent decisions. Documenting *which* knobs are off and
why is part of the work.

## Fine-tuning pipeline

Each game writes a per-session JSONL decision log
(`ra_decisions_YYYYMMDD_HHMMSS.jsonl`) containing one snapshot, one
raw model response, and one parsed-decision block per cycle.
`score_training_data.py` reads those logs, links each decision to the
state of the world ~30 cycles later, and computes a reward score from
delta-own-power, delta-enemy-power, eliminations, deaths, and a
handful of behavior penalties (e.g. continuing to hoard, premature
surrender). Output is `training_pairs.jsonl`, append-mode, ready for
fine-tuning.

The current target pipeline is to fine-tune a smaller `qwen2.5:3b`
(eventually `qwen2.5:1.5b`) via QLoRA with Unsloth, export to GGUF,
and serve through Ollama. The point isn't capability — it's latency
at decision time. Cold start incurs model-load latency; warm-state
calls return within the publish interval. A smaller fine-tune trained
on the 14b's good decisions plus engine outcomes is the path to
lower decision-time latency while preserving most of the strategic
quality.

`GAME_DIR` in `score_training_data.py` is configurable via the
environment variable of the same name; the default is the standard
Steam install location.

## Running it

### Requirements

- A legitimate copy of Command & Conquer Remastered Collection. This
  repository contains no game assets and cannot be run without the
  original game.
- [Ollama](https://ollama.com) running locally with `qwen2.5:14b-instruct`
  pulled (the `ra-commander` custom model is built on top of it).
- Visual Studio 2017 BuildTools, Windows 10 SDK 10.0.17763.0.
- Python 3.x (only required for the training-data pipeline).

### Build and deploy

```bash
# Build the RedAlert DLL (x86 Release)
MSBuild REDALERT/RedAlert.vcxproj /p:Configuration=Release /p:Platform=Win32 /p:WindowsTargetPlatformVersion=10.0.17763.0

# Deploy: overwrite the DLL inside your Steam install
copy bin\Win32\RedAlert.dll "C:\Program Files (x86)\Steam\steamapps\common\CnCRemastered\RedAlert.dll"
```

### Set up the Ollama model

```bash
ollama pull qwen2.5:14b-instruct
ollama create ra-commander -f Modelfile.ra-commander
```

Ollama runs as a background service on `localhost:11434`; the engine
detects it being down and falls back to scripted heuristics with no
regression.

### Run the training-data scorer (optional)

```bash
# Optional: override the default Steam path
set GAME_DIR=D:\Games\CnCRemastered

python score_training_data.py --all
```

---

For the full feature list, behavior tunables, and historical
changelog, see `MOD_CHANGES.md`. For the upstream EA README, see
`ORIGINAL_README.md`.

## Project status

Personal exploration project. Not actively maintained. Built to learn
how to integrate a local LLM into a constrained-latency C++
real-time system, and to generate training data for fine-tuning a
smaller model suitable for real-time inference.

Known limitations and TODOs are documented in `CLAUDE.md`.

## Stack

C++ (MFC, Win32) · WinHTTP · Ollama · Python · QLoRA · Unsloth

## License

Modifications by Daniel Ovieda: MIT (see `LICENSE-MOD`).

Original EA source: under EA's original license — see
`ORIGINAL_README.md` and `LICENSE.md` in the repo root.
