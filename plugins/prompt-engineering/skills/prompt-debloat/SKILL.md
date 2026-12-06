---
name: prompt-debloat
description: Shrink prompts without behavior change — WHAT>TOOL>HOW order, cut standard knowledge, ablate with black-box exams. Use when trimming system prompts, tool docs, or agent instructions; cutting token bloat; or testing whether a prompt section carries meaning.
---

# Prompt Debloat

Goal: smallest prompt preserving behavior.

Order: WHAT > TOOL > HOW.

Assume smart model: NEVER teach standard knowledge, NEVER restate followed restrictions. Non-standard tools: one complex call-shape + 1-line comment.

CoT: 1-2 word hint (`tradeoffs:`, `asc: can, eval to decode` ); NEVER full chain.

Shape: mermaid (deps + inputs/outputs) > numbered prose.

Not history: NEVER why-written, NEVER Updated. Not tutorial: NEVER input provenance, NEVER downstream steps.

Rare paths: lazy artifact (`load X only if XYZ`), exam load behavior with canary task (not question)

Recode: re-encode, remove filler but never meaning-delete w/o exam. Gate: already dense or saving <10% => STOP. Inventory payload first (MUST/NEVER, numbers, defaults, units, bounds, exact strings, throw conditions, scar tissue); NEVER delete those — `default 30s` ≠ `30s`. Declare every loss; stop when next cut forces a guess. Tables: [recode.md](recode.md) — read only if a line resists one-pass rewrite.

Method: NEVER opinion probes (`which is better?`, `what would you cut?`, `are the same`) — they parrot context. Black-box exam with `eval` `completion` `smol` model (or target model if known): cut candidate, run canary action exam  WITHOUT deletion, compare reponses betweern 2 prompts,  observe. Clean success => knowledge covered it, keep cut. Wrong output, extra turn,  clarifying question, refusal, or focus drift => restore. MIstake -> keep or add battle proven (test) shape. Batch cuts/question; one completion call sorts many, ome eval batch -> all. Ship  exam-proven as needed.

No omp: exec [completion.py](completion.py) first — same `completion(...).wait()` over any OpenAI-compatible endpoint (env `EXAM_BASE_URL`, `EXAM_API_KEY`, `EXAM_MODEL`).
