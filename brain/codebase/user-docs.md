# Writing documents for c6502's users

- Say what a C programmer needs to know, in C's own terms. Robert rejected "so that every read and write in the source happens in the program" and asked for what a person would want to know: "A read of a soft switch like SPKR generally interacts with hardware, and usually its value doesn't matter and can be thrown away." Where the standard has a term, such as "undefined behavior", use it.
- Give the reason behind a rule. A rule stated with an unrelated sentence after it read as a non sequitur ("explain why a pointer can't be one").
- Pick example names that don't suggest a rule that isn't there. A `[[c6502::keep]]` example with a variable named after a register made the name look significant, so it became `i`.
- Keep a document brief and structured. Robert called a README with too much low-level detail "a wall of words".
- After inserting a section, reread the sections around it. A new section once landed in the middle of the zp_abi section.
- docs/attributes.md and docs/calling_conventions.md cover the same conventions from two sides, so a section of one links to the related section of the other.

- Each directory's description is in its README.md, and its CLAUDE.md keeps only the rules the code doesn't show (split on 29 Nov 2026). Five agents moved about 6,000 lines and checked each fact against the code. They found dozens of stale ones, such as the unroller placed after type checking, `UChar` promoting to `UInt`, wrong pass orders, and links to headings that no longer existed. Check a description against the code whenever you move or rewrite it.
- After moving documents, run a script over every Markdown file's relative links and `#anchor`s. The 29 Nov check found one false hit, `t[i](x)` in prose, and no broken links.

Related: [[principles/experience-first]], [[principles/prove-it-works]]
