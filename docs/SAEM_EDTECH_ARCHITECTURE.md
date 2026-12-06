# Saem Global EdTech: staged product and systems architecture

Status: architecture proposal for this workspace, updated 2026-12-06. It separates
verified material from planned work; it does not claim that a production
backend or RISC-V deployment already exists.

The exam product's staged scope, corpus gates, data axes, prediction
validation, and kernel boundary are tracked in the
[Exam Time Matrix](EXAM_TIME_MATRIX.md).
The long-range product stages and the migration of reusable QCOS engineering
ideas into Saem are recorded in the
[Saem long-term roadmap](SAEM_LONG_TERM_ROADMAP.md).

## Product direction

Start with the Saem Physics YouTube channel as the public front door. Grow it
into an offline-first learning product for teachers and students: lessons and
notes, exam-paper practice, transparent topic forecasts, timed mock tests,
worked solutions, and a study plan based on results. India exam boards and
JEE/NEET are the first content context; add other regions only with their own
reviewed curricula and paper data.

The forecast must say **chances, never promises**. Store the source and language
of each question and solution. Keep student work private by default, allow
teacher/classroom workflows only with explicit sharing, and do not make a
forecast or an automated model a substitute for a teacher.

## System boundaries and intended dynamic website

```text
Student website (HTML/CSS/JavaScript; future dynamic-capable hosting)
                  |
                  v
Versioned API / application adapter
                  |
          +-------+--------+
          |                |
          v                v
EdTech domain engine   C17 kernel service
(C++17)                (exact bounded operations)
                           |
                           v
                 later: constrained RISC-V
```

The dynamic student website backed by a C17 service is the intended product
direction. The current root website is still static and GitHub Pages does not
execute C17; it must not claim to call a production exam service that has not
been built. A loopback-only dynamic-site/kernel vertical slice is implemented
in [`dynamic-site/`](../dynamic-site/): a Python development adapter builds
the existing C17 `cos_rat` code as a shared library and exposes a narrow v1
HTTP API to its own student-facing page. This is verified local integration,
not a deployed or production-ready service. The existing browser topic
experiment remains separate and is not a validated forecast service.

Keep the frontend, API/application adapter, EdTech domain engine, kernel, and
content store as separate trust and deployment boundaries. The API adapter
owns request validation and web concerns; the C17 kernel remains a bounded
core, not an HTTP server, authentication system, or question database. Deploy
the future service only on infrastructure that can build/run the selected C17
adapter and supports its operational, privacy, and recovery requirements.
The root Dockerfile now prepares a minimal, non-root Cloud Run preview image
that excludes paper PDFs and requires IAM-authenticated invocation. This is
deployment scaffolding only; the service is not deployed, and its IAM preview
is not a student sign-in or public-service design.
The RISC-V kernel is not a web server. Open Math Harness is not a drop-in
arithmetic library or a dependency that may silently decide student results.
An offline/local mode may complement the website, but does not replace the
user's stated dynamic-website direction.

### Programming-language roles

Languages meet at documented data formats and tested interfaces; they are not
all compiled into the browser or placed in one runtime.

| Language | Bounded role |
|---|---|
| HTML, CSS, JavaScript | Student website and browser presentation. The existing channel page stays static during development; the intended exam product is a dynamic frontend calling versioned APIs. |
| Python | Local/offline application shell, import/export, UI orchestration, and test automation. It must not be trusted to change QCOS-protected state. |
| C++17 | Existing EdTech domain/solver and forecast modules in the archived Saem source bundle; isolate behind the JSON-lines/API boundary and preserve differential tests. |
| C17 | Saem exact-computation core, gates, bounded state, and exact rational/algebra primitives. A separately built server adapter may expose selected operations; the kernel is not the whole customer-facing app or a web server. |
| C | The website's cross-language section includes a small integer-arithmetic example for comparison; production backend code remains C17. |
| Rust | Open Math Harness itself and, if useful, standalone local developer/administration tools. Use a process/JSON boundary first; do not add unverified FFI ownership or runtime coupling. |
| R | Offline statistics exploration, visualizations, and forecast analysis. Promote a result only after reproducible tests and porting it to a supported runtime. |
| Fortran | Offline numerical prototypes and bounded numerical routines; specify integer/rational semantics before any routine becomes part of exam scoring. |
| Julia | Offline mathematical experimentation and benchmarks only. No Julia runtime or garbage collector in the production deterministic backend. |
| Lisp | Optional symbolic-language learning and expression experiments; no Lisp runtime is currently integrated into the product. |

This uses the requested languages where their strengths fit, while keeping the
actual browser interface coherent. It avoids making students download multiple
language runtimes to view a lesson.

### Public website status

The root website is an HTML/CSS/JavaScript static site. It presents curated
YouTube lessons and an hourly snapshot of recent public channel uploads, with
click-to-play privacy-enhanced embeds and in-page refresh checks. A separate
user-activated channel live-stream embed can play a public broadcast when one
is available; the page does not determine live status. The public Atom feed
contains recent uploads, not Community posts or live-broadcast status. The
site filters the lesson list in the browser, offers an interactive motion
model and guided kinematics practice, and provides an eight-question timed
sample test with worked review and topic-level results. The sample test is
original starter content, not an official or board-reviewed exam paper.

An experimental topic-frequency explorer accepts a user-selected JSON file
locally. It requires citations, a teacher-review flag, at least five papers,
and at least three eligible past years; it excludes papers at or after the
requested target year. Its smoothed occurrence rate is
`p = (k + 1) / (n + 2)`, the equal-weight special case of the proposed
Beta-smoothed baseline. The separate outlook engine performs forward-year
out-of-fold topic forecasts and logistic calibration using only earlier
out-of-fold years; it displays probabilities only after at least 30 later
held-out samples across three years, better Brier score than the historical
baseline, and expected calibration error at or below 0.10. Failed gates
withhold percentages. This is topic-presence evidence, not a prediction that a
specific question will appear. User-provided provenance and review labels are
not independently verified; imported histories stay in the browser. The
bundled corpus is not reviewed topic history and supplies no calibrated
forecast by default.

The site also shows small equation examples for C17, C, C++17, Python, Rust,
R, Julia, Fortran, and Lisp. Those examples are educational sketches, not a
polyglot runtime or calls into the EdTech engine. Its C17 example uses the
existing `CosRat` arithmetic API, while the other snippets use small integer
inputs to illustrate the same equation. A capability map links students to
tested repository code and distinguishes it from features not yet deployed.

GitHub Pages can serve the current static frontend, but cannot execute a C17
service. The QCOS C17 source and C++ EdTech engine remain in the separate
[`saem-unified/`](../saem-unified/) tree. The local C17 rational API prototype
is not the future exam domain service. The intended dynamic student website
will connect to selected C17 capabilities through a versioned, tested API
adapter hosted on backend-capable infrastructure. Hosting, service
operations, and any complementary offline mode are later stages; none are
currently deployed.

The static homepage now receives a generated, text-free index covering all
202 supplied paper PDFs. A local pypdf build step records hashes, extraction
coverage, year candidates, and deterministic keyword-topic candidates; it
does not publish the source PDFs or extracted question text. The browser
shows past-only historical detection rates with explicit review and
calibration caveats. Its local paper timer previews a PDF selected by the
learner and keeps responses in memory. An optional local answer key scores
choice/numeric responses and reveals supplied worked solutions only when its
SHA-256 matches the selected PDF. Review flags and supplied solutions are not
independently verified. Question extraction, source mapping, item review,
and solutions remain a separate import/review pipeline.

## Learning and computation flow

1. Import a paper and preserve its original file, board, year, language/script,
   and provenance. Extraction is a proposal until a teacher confirms question
   boundaries, marks, and topic labels.
2. Maintain a versioned question/topic taxonomy and a review trail. Keep source
   text distinct from normalized search text so Devanagari and other scripts
   are not lost or silently rewritten.
3. Generate a production forecast from eligible prior papers. A simple,
   auditable topic baseline to compare against is a smoothed weighted
   occurrence rate:

   `p(topic) = (sum_i w_i * y_i + alpha) / (sum_i w_i + 2 * alpha)`

   Here `y_i` is whether the topic appeared in paper `i`, `w_i` is a declared
   recency/eligibility weight, and `alpha > 0` is a declared smoothing value.
   This formula is a proposed baseline; the website's smaller experimental
   equal-weight explorer is not this validated model. Choose weights and
   smoothing using past-only validation; never train on the paper being
   evaluated.
4. Back-test by holding out one year at a time and fitting only on earlier
   papers. Report coverage, calibration, and a proper score such as the Brier
   score `mean((p_i - y_i)^2)` alongside a historical-frequency baseline.
   Display data coverage and uncertainty; suppress forecasts when the evidence
   is insufficient. A ranked topic is not a guarantee that a question will
   appear.
5. Assemble a production mock test only from reviewed questions. Score
   deterministically under the selected exam's marking rules; attach solution
   steps, source provenance, and a version to every answer key. The current
   website's eight-question sample demonstrates local timer/scoring/review
   behavior only; it is not a board-specific mock test.
6. Summarize weak topics and suggest a study plan. Keep the student in control
   and make the teacher's review and correction path explicit.

The exam rule set, marks, negative marking, timers, and output language must be
data/configuration with tests, not hidden assumptions in UI code.

## What the supplied materials support

### Present in this repository

- [The separate Saem Unified source tree](../saem-unified/README.md) contains
  a tested JavaScript reference forecaster/mock engine, a C++ Math Brain port,
  and the bounded C17 computation core. The reference engine is not wired into
  the public site or dynamic API; its tests do not establish production
  forecast accuracy or content rights.
- [index.html](../index.html), [style.css](../style.css), and
  [script.js](../script.js): an existing one-page Saem Physics channel site
  with video, playlist, topic, admission, Telegram, and live-class links.
- [The organized book library](../books/README.md) includes the
  [Saem Global EdTech book](../books/edtech/Saem%20Global%20EdTech.pdf). Its
  686-page text layer has been reviewed across the full document; see the
  [EdTech reading notes](../books/edtech/README.md) for useful product
  principles, proposal conflicts, and implementation limits. The companion
  [Research and Codespaces Build Book](../books/edtech/Saem_EdTech_Research_and_Codespaces_Build_Book.docx.PDF)
  remains unread; no detailed claims are attributed to it.
- [INSTRUCTIONS_2026-11-06.md](../INSTRUCTIONS_2026-11-06.md),
  [STANDING_ORDERS.md](../STANDING_ORDERS.md), and
  [saem-unified-status.md](../saem-unified-status.md): persistent product,
  technology, and continuity notes. Older statements in them mention different
  prototype constraints; resolve conflicts against the latest user direction
  and this staged architecture rather than treating every historical note as
  current code.
- [saem-unified-bundle.py.txt](../references/source-snapshots/saem-unified-bundle.py.txt): a
  SHA-256-checked snapshot containing 216 files, including `core/c17`,
  `core/src`, tests, and `docs`. It has been restored to the separate
  [saem-unified/](../saem-unified/) directory; all 216 extracted files match
  their embedded SHA-256 digests. Keep its build outputs separate from the
  root channel site.
- [open-math-harness-main.zip](../references/archives/open-math-harness-main.zip): Rust source for
  Open Math Harness. Its README says the full runtime depends on the Open Math
  OS deployment environment; only a small example is self-contained locally.
  It uses Lean to check candidate proofs, not as a general physics solver.
  Evaluate its license, dependencies, security boundary, and offline behavior
  before adopting code or running student workloads.
- [xv6-riscv-fall19-xv6-riscv-fall19.zip](../references/archives/xv6-riscv-fall19-xv6-riscv-fall19.zip):
  the 2019 MIT teaching xv6/RISC-V source archive. It is a study reference, not
  Saem's production kernel or a ready-to-deploy application backend.
- [README.md](../README.md): corrected instructions for the current root-level
  static website.

The supplied books and archives are kept unmodified under `references/`;
add reviewed notes and licensed integrations beside them, not into their
contents.

## QCOS capabilities carried into the EdTech vision

The former QCOS design folder mixed tested kernel work, historical status
notes, research proposals, and personal/source-reading material. The useful
engineering patterns carried forward are exact-or-refuse arithmetic,
statically bounded core operations, independent test oracles, explicit
provenance, auditable changes, and separation between student-facing policy
and low-level computation.

The active source tree currently contains the rational, algebra, rational
matrix, core gate/seal/journal, pool/register, and RISC-V instruction modules.
The local adapter currently exposes rational arithmetic, algebra norm, and
the finite discrete ATSW action sum. It does not expose exam scoring, paper
interpretation, forecasts, or a full ATSW engine.

QCOS notes describe additional work-time/read-time planners, stability
governors, error-correcting channels, DNA tables, self-repair, SIR, a Linux
sandbox, and a RISC-V 4+1 monitor as built or planned in various historical
states. The corresponding WTM/RTM/gov/channel/DNA source modules are not
present in the active checkout, so those claims are archival leads, not
available product features. Treat them as future research until their
implementation, tests, and independent verification are restored and run.

The EdTech product adopts only the relevant principles: provenance and review
for content, fair and documented scoring rules, learner privacy, explicit
failure behavior, and evidence-gated forecasts. It does not turn religious
texts or personal governance proposals into machine-enforced student policy,
and does not adopt speculative quantum, biological, or operating-system
claims as product capabilities.

See the [long-term roadmap](SAEM_LONG_TERM_ROADMAP.md) for the full capability
map, migration boundaries, and staged exit gates.

## Delivery stages

| Stage | Deliverable | Exit condition |
|---|---|---|
| 0 — Channel front door | Publish the current static channel page and verify its links, metadata, mobile layout, and keyboard navigation. | A student can reach lessons and the existing learning/contact resources; no backend claims are made. |
| 1 — Recover the EdTech baseline | Restore the checked Saem source bundle into a clearly named subdirectory, inspect its exact build/test commands, and reconcile its recorded status with current source/tests. | Clean, repeatable build and tests; no overwriting the channel site. |
| 2 — Local learning shell | Connect a minimal Python UI to the existing C++ engine through a documented, bounded JSON interface; keep local content and progress on device. | Import, reviewed question display, and one mock-test flow work offline with integration tests. |
| 3 — Auditable forecasting | Add paper normalization, reviewed labels, past-only back-tests, calibration reporting, and explicit low-evidence behavior. | Reproducible evaluation beats or explains its baseline; every output has provenance and uncertainty. |
| 4 — Exact mathematics and verification | Use the active bounded C17 exact-math/core interfaces only for calculations whose contracts and tests are clear. Evaluate Open Math Harness separately for proof-verification work; keep it outside the scoring authority until independently validated. | Cross-language contract tests, exact-answer or explicit-refusal behavior, and no unsupported proof/forecast claims. |
| 5 — RISC-V and scale | Port or deploy bounded components to a specified RISC-V board/simulator only after the software contract is stable. | Target-specific builds, simulator or hardware tests, measured resource limits, and a recovery path. |

### Stage 1 verification in this workspace

- **Passed:** restored snapshot contains 216/216 files with matching hashes;
  JavaScript reference tests pass 35/35; C++ build and differential suite pass
  325/325 cases.
- **Passed:** `make test` now completes the JavaScript and C++ suites and
  explicitly reports that Python unittest discovery is skipped because the
  snapshot has no `test_*.py` files. No Python tests are claimed.
- **Partially blocked:** the QCOS check passes its strict C builds, header
  checks, zero-heap/global-state audits, RV32/RV64 encoding and decode
  comparisons, exact-rational oracle (192,805 commands), and algebra checks.
  Full completion is blocked by unavailable `ld.lld` for the RISC-V linked
  image audit and ThreadSanitizer's `unexpected memory mapping` in the
  container. Record these as environment limitations, not as passing checks
  or proven source defects.

## Immediate continuation

The smallest requested product step is the channel landing page, not a
simulated learning backend. The page already exists; the current change makes
it shareable and fixes its publishing instructions. The 216-file snapshot is
now separately restored and its C++/JavaScript baseline has been checked.
Resolve the test-environment blockers and missing Python tests before calling
the recovered baseline fully green. The next core-engine change in the saved
priority order is rational slice 1.5; read and log its matching math and C
sources before editing. Review and index the two EdTech PDFs with an available
extractor before claiming their detailed ideas have been incorporated.
