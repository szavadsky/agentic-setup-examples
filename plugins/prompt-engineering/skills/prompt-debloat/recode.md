# Recode Tables

Read only when a line resists one-pass rewrite. Mechanism ported from `semantic-compression`: re-encode claims into punctuation grammar; function words drop out on their own.

## Frames

| frame | English | compressed |
|---|---|---|
| definition | "`name` is the stable launch identifier." | `name: stable launch id.` |
| obligation | "You must open before running code." | `MUST open before run.` |
| default | "Timeout defaults to 30 seconds." | `Default 30s.` |
| condition→consequence | "Navigation re-renders, so refs go stale: snapshot again." | `Navigation invalidates refs → re-snapshot.` |
| property chain | "z' is an integer since z divides x²+y²; positive since x²+y²>0." | `z' integer since z divides x²+y²; positive since x²+y²>0.` |
| enumeration | "Action may be open, close, or run." | `action: open, close, run.` |
| exclusion | "any triple neither (1,1,1) nor (1,1,2)" | `triple ≠ (1,1,1),(1,1,2)` |
| verdict | "A true; B false as stated." | `A true; B false as stated.` |
| precondition | "Requires the branch checked out." | `Requires prior checkout.` |

Constructions: verbless assertion (`X required`); label frame (`X: value`, one colon/line, never nested); subject elision (`Integer since …; positive since …; unique.`); asyndeton (`articles, copulas, expletives`); scope line (`All paths repo-relative.`); lazy spec (enough to decide: `3·13·34-1 big` — name the bound); metonymy (only with exactly one reading).

## Operators

`:` is/means · `→` yields · `⇒` therefore · `—` gloss · `/` i.e. · `;` next step · `,` inference · `≠` neither/nor · `✓` verified · `>` precedence · `|` enum alternatives. Second reading in its slot (`/` as path, `,` as list comma) => write the word. Glyphs save nothing one-for-one (`->` = 2 tok, `gives` = 1); substitute only where a glyph eats a multi-word phrase. Never invent glyphs.

## Deletion

Always: articles, copulas, expletive there/it, `that`, relative pronouns, intensifiers, filler (`in order to`→to, `it is important to note that`→∅), politeness, hedged framing (`you may want to consider`).

Unless load-bearing: auxiliaries, obvious-referent pronouns, prepositions, conjunctions, implied adverbs.

NEVER: MUST/NEVER/SHOULD/MAY; negation/exception; numbers, defaults, units, bounds; if/unless/because/since; true hedges (`usually`, `appears`); exact strings (identifiers, flags, paths, error text); shape-demonstrating examples; relation-flipping prepositions (`read from X` ≠ `read to X`); throw/failure conditions; scar tissue (`git blame` before cutting anything obvious-looking).

## Strip

External deixis (`A`, `the claim above`) => name the thing. Scratchpad residue (`Hmm`, `just`, abandoned clauses). Layered corrections / dead branches => one canonical statement. Ambiguous `...` `?`. Unmarked instruction-vs-data => heading, tag, or MUST line.

## Triggers

Tool/skill `description` is retrieval surface, matched against user phrasing: keep keyword-redundant natural alternatives; NEVER compress. Body compresses; trigger does not.

## Example

55 words / 63 tok → 14 words / 20 tok: `Readiness timeout: default 30s. Log pattern + port both supplied ⇒ BOTH must pass.` Rejected over-cut: `timeout 30 log+port both` — loses unit, default-ness, obligation.

Ambiguity scan: dropped receiver? silently pluralized? Measure with target tokenizer, not word counts.
