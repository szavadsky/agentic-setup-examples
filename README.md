# Agentic Setup Examples

A collection of agent plugins and setup examples: prompts, agents, and skills for multi-agent collaboration and automated workflows.

## Plugins

| Plugin | Format | Description |
|---|---|---|
| [`plugins/github-copilot-research`](plugins/github-copilot-research) | GitHub Copilot (`.github/`) | Multi-agent research orchestration: orchestrator prompts plus employee/reviewer agents |
| [`plugins/orchestration`](plugins/orchestration) | Claude plugin | Orchestration skills (`economy-reasoner`: expensive reasoner on top, delegate slices to subagents) |
| [`plugins/prompt-engineering`](plugins/prompt-engineering) | Claude plugin | Prompt authoring skills (`prompt-debloat`: shrink prompts without behavior change) |

## Examples

- [`examples/graphproblem`](examples/graphproblem) — sample research output: Horn SAT graph solver report plus C++ implementation.
