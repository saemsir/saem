# Saem Global EdTech: long-term vision and roadmap

Status: staged vision, 2026-12-06. This document consolidates the useful
product and engineering direction from the archived QCOS design materials
without treating proposals as deployed capabilities. The current
[EdTech architecture](SAEM_EDTECH_ARCHITECTURE.md) and
[Exam Time Matrix](EXAM_TIME_MATRIX.md) remain the implementation references
for their respective areas.

## Vision

Build Saem into a trusted, accessible physics-learning service that helps
students understand concepts, practise with reviewed exam material, learn
from mistakes, and plan what to study next. Begin with the existing Saem
Physics channel and the India-focused NEET/JEE context; expand only when new
curricula, content rights, review capacity, and local needs are understood.

The product should be useful on ordinary phones and unreliable connections,
keep learner data private by default, show where questions and solutions came
from, and make uncertainty visible. Forecasts are evidence-based estimates,
not promises. A teacher or other qualified reviewer remains responsible for
approving educational content; automated systems assist rather than replace
that judgment.

The long-term product is an EdTech service, not an operating system. The
deterministic Saem computation core is a small, optional service boundary for
exact supported operations. It does not own lesson content, decide exam
policy, produce unreviewed answer keys, or determine a learner's worth.

## Product and data capabilities to carry forward

| Capability | Saem EdTech role | Evidence and boundary |
|---|---|---|
| Learning front door | Lessons, channel resources, interactive physics, guided practice, and sample tests. | The static site already provides these starter experiences. Current samples are not official board mocks. |
| Exam-content provenance | Track source file, exam, year/session, subject, language, rights, hashes, extraction status, and item-level review. | The text-free corpus index and local inventory are scaffolding; filename hints and unreviewed topic candidates are not confirmed facts. The reference engine parses text/CSV but does not provide complete source rights, OCR, or human approval workflow. |
| Reviewed question workflow | Extract candidate question data, preserve source locations/assets, and allow a reviewer to correct prompts, choices, marks, topic labels, answer keys, and worked solutions. | The standalone reference engine parses plain-text and CSV MCQs and reports malformed/missing answers; image/PDF extraction review and publication approval remain incomplete. Only explicitly reviewed, rights-cleared content may enter student mocks. |
| Rule-accurate practice | A timed, navigable mock with configurable exam rules, supported question types, deterministic scoring, and worked review. | The separate JavaScript reference has MCQ parsing/scoring, attempt summaries, and paper assembly; the root browser sample has timer/scoring/review. Neither is a complete, verified NEET/JEE rule-profile mock. |
| Learning feedback | Explain missed concepts and offer a learner-controlled practice/revision path from reviewed topic mappings. | The reference model has topic mastery updates, topic drills, and a marks-weighted study-plan ranking. These are prototype algorithms, not validated learning outcomes; recommendations need transparent inputs, correction paths, and tests. |
| Historical topic outlook | Estimate topic coverage from eligible prior papers and report coverage, uncertainty, calibration, and a baseline. | The separate JS reference runs chronological past-only folds, compares blend/learned methods with frequency, recency, and random baselines, and reports calibration/coverage/precision. It is a tested prototype, not evidence that predictions are accurate on a reviewed target corpus. No validated question-level prediction is claimed. |
| Deterministic question generation | Create repeatable physics practice questions from templates and verify solvers against hand-worked vectors. | The reference Math Brain includes 36 templates across 12 topics; the C++ port exposes generation/solver methods through a JSON/C ABI. It is not a general physics solver, and numerical answers still require domain-specific review. |
| EdTech rule checks and fingerprints | Show forecast limits, back-test state, answer provenance, bounded faculty influence, data location, and attempt retention; generate a deterministic fingerprint/receipt for a forecast input set. | Six rules, `audit()`, self-tests, source fingerprint, and forecast receipt exist in `saem-unified/reference/src/cos.js`. The privacy status is a declared browser-local design rule, not runtime network proof. The receipt is not a journaled action log or access-control proof; SHA-256 depends on WebCrypto, with a weak deterministic fallback otherwise. |
| Private/local-first use | Keep attempts and selected PDFs/keys on the learner's device by default; make any account, sync, classroom sharing, or retention policy explicit. | Browser state is currently local. Server-side learner data and accounts are not deployed. |
| Exact computation | Provide bounded exact arithmetic where it is genuinely needed for a supported physics calculation or verification. | C17 arithmetic and algebra are available in the source tree; only rational arithmetic, algebra norm, and finite ATSW action are bridged in the local API. |

These are capabilities and boundaries, not promises that every workflow is
already implemented. Product claims must remain tied to current tests and
reviewed data. A passing code test verifies the code contract, not the
educational accuracy of the corpus or learning benefit of a recommendation.

## QCOS engineering capabilities: migration map

QCOS's useful contribution to Saem is a set of engineering patterns: bounded
state, explicit contracts, exact-or-refuse arithmetic, independent checking,
provenance, and careful separation of policy from mechanism. Apply those
patterns where they improve learning reliability; do not make students depend
on the full QCOS operating-system vision.

| QCOS material | What it contributes | Current status in this checkout | EdTech disposition |
|---|---|---|---|
| Saem JavaScript reference product (`reference/src/{ef,cbt,gen,cos}.js`) | Paper text/CSV parsing, answer/key parsing, syllabus tagging, script detection, a topic/concept forecaster with past-only folds and baseline comparisons, template-based question generation, paper/drill assembly, MCQ scoring, mastery updates, study-plan ranking, attempt retention, six rule checks, and forecast fingerprints. | Present in the separate source tree with Node tests. It is not wired into the root public website or current dynamic API, and has not been validated against a fully reviewed, rights-cleared production corpus. | Treat as the strongest existing EdTech prototype. Reconcile contracts and data assumptions, connect one reviewed workflow at a time, and do not infer production accuracy or privacy from test success alone. |
| C++ domain/Math Brain port | Named JSON-in/JSON-out methods for generated questions, solver calls, synthetic demo banks, topic/template lists, formatting, and hand-worked vectors; C ABI for integration. | Present and tested as a separate domain engine. Current registered methods cover the Math Brain; the full JS forecast/practice engine is not exposed as C++ methods. The C ABI allocates response strings, so it is distinct from the zero-heap C17 kernel contract. | Reuse for supported generation and solver operations behind the existing interface. Keep it separate from C17, and do not claim the entire reference workflow has been ported. |
| Exact rational arithmetic (`cos_rat`) | Canonical rational parsing/formatting and exact add/subtract/multiply/divide, with overflow refusal. | Present in the active C17 source and tested against Python `Fraction`; wide add/sub intermediates are bounded and exact. | Reuse for supported calculations whose exact semantics are specified. Keep content/scoring policy outside the math kernel. |
| Cayley-Dickson algebra (`cos_alg`) | Exact Q, Q(i), quaternion, and octonion operations with a tested cutoff before sedenions. | Present and tested. | Research/visualization or selected physics math only after the actual learning task requires it. Do not market the algebra tower as a student-facing feature by itself. |
| Rational matrices (`cos_mat`) | Bounded exact RREF, rank, bases for the four fundamental subspaces, solve, inverse, and projection. | Present in the active C17 source and test suite. | Potential foundation for future exact models; no exam feature should depend on unvalidated algebra-valued extensions. |
| Core trust primitives | Fixed-size pool/register structures, gate, seal, hash/HMAC, journal/WAL, atomic profiles, and caller-provided core memory. | Present in the active C17 source and tested under the repository's kernel checks. | Keep behind narrow interfaces. The web adapter must own HTTP, authentication, rate limits, privacy, and content storage. |
| RISC-V instruction work | RV32/RV64 instruction encoding/decoding, a multi-hart and single-hart atomic profile, and object-level instruction/ABI checks. | Present in the source tree with tests and comparison tools; the single-hart profile was checked to avoid unsupported atomic instructions. This checkout has not executed the kernel on target hardware or a simulator. | Developer/research capability, not a prerequisite for the current browser product or a claim of hardware deployment. |
| ATSW discrete action | Exact finite sum `Σ mass * velocity * ds`. | First C17 slice implemented and tested for 1-32 points; local API bridge exists. | A bounded math demonstration only. It is not path optimization, observer physics, or exam functionality. |
| WTM/RTM planners and calculus | Proposed work/read matrices, budgeted knowledge selection, value/price certificates, graph flow, and reading/learning prioritization. | The QCOS notes describe some slices as verified, but the corresponding RTM/gov/channel source modules and tests are absent from the active checkout. | Preserve as future study-planning research. Re-derive requirements and restore/test source before calling it implemented or using it for student recommendations. |
| Governance, receipts, and self-repair | Proposals for provenance, bounded authority, audit trails, fail-closed behavior, and gated changes. | Six EdTech rule checks and a hash-based forecast receipt exist in the JS reference; the C17 gate/seal/journal exist separately. The forecast receipt is not a journal record or authorization. The old C17 RTM/governor/channel/DNA modules and tests, fuller action-receipt workflow, self-repair loop, and reviewed-content approval workflow are absent from this active checkout. | Translate relevant ideas into product safeguards: traceable content edits, review history, tested releases, and explicit human approval. Do not encode religious or personal governance rules as automated educational decisions. |
| Biology lens | Twenty analogies including bounded compartments, independent proofreading, checkpoints, flow control, integrity lineage, anomaly diagnosis, quorum-style checks, and gated capabilities. | The notes explicitly label most as ideas; existing rings, hashes, checks, and quarantine are separate implementations, not biological systems. DNA tables, replication/mitosis, homeostasis, and corresponding `cos_dna` modules are absent. | Keep useful abstractions such as independent validation, recovery, bounded state, and integrity checks. Do not present biological analogies as literal guarantees or build genomic mechanisms into the student product without a need and proof. |
| 4+1 monitor, Linux sandbox, IPC door, error-correcting channel, and hypercube | A proposed hardware isolation model, bounded message formats, process sandboxing, redundant message checks, and parallel routing. | Architecture proposals only; no deployed 4+1 board, hypercube network, daemon boundary, error-correcting channel, or student service. | Defer unless measurable scale or assurance needs justify it. The browser/API boundary is the relevant near-term trust boundary. |
| SIR and polyglot frontends | A proposed C17 intermediate representation/compiler, plus Rust, R, Julia, Fortran, Lisp, and other research frontends. | The described full SIR pipeline and most frontends are not present as a production EdTech stack. | Keep the supported web experience coherent. Use Python for build/oracle tooling and existing C++ only where tested; evaluate another language per concrete need. |
| Advanced physics/OS proposals | Quantum, relativistic, biological, cryptographic, self-modifying, and fault-tolerance concepts from the instruction archive. | Research prompts and analogies, not verified Saem capabilities. | Do not put speculative physics, custom cryptography, neural/quantum claims, or biological analogies into exam scoring or learner-facing claims. Require a precise theorem/model, independent oracle, benchmark, and review before any adoption. |

### Archival status and bundle handling

The historical `saem-unified-bundle.py` was a self-extracting archive
containing 297 files as compressed, base64-encoded entries. It listed files,
decompressed each entry, checked its SHA-256, checked the resolved output path
was inside the destination, and restored the source tree offline. It was a
source recovery tool—not an EdTech runtime or a capability in the product.
The copy formerly under `QCOS/` was a two-byte CRLF placeholder in the
pre-migration checkout and has been deleted. A separate 216-file snapshot remains under
[`references/source-snapshots/`](../references/source-snapshots/); it is not
the removed QCOS directory or the historical 297-file script. Keep recovery
artifacts separate from runtime dependencies and verify hashes before use.

The QCOS notes also contain personal instruction snapshots, a dated external
Drive catalog, book-reading records, religious-source summaries, and an
evolving proposal history. These are not student product data or executable
features. The migration keeps only the generalized engineering/product
lessons needed here; it does not copy the catalog, personal account metadata,
or source-book text into the EdTech product.

## System boundaries

```text
Student browser
  lessons / practice / reviewed mock / local progress
       |
       | versioned, bounded API when a backend is selected
       v
EdTech application services
  content review / exam rule profiles / scoring / feedback / evaluation
       |
       +---- reviewed, rights-cleared content store
       |
       +---- optional narrow C17 exact-computation interface
```

The static website stays available while a dynamic service is developed. The
C17 core is not an HTTP server, account system, question importer, forecast
engine, or deployment. Never send a student answer to the core unless a
specific supported operation requires it. Do not include PDFs or extracted
question text in public static builds or service images unless rights and
product requirements explicitly permit it.

## Long-term roadmap

The stages are ordered by learning value and evidence. Later stages are
conditional; completion of an earlier stage does not imply a launch date or
automatic approval to proceed.

| Stage | Objective and deliverable | Exit gate |
|---|---|---|
| 0. Preserve the verified baseline | Keep the static Saem site, dynamic loopback prototype, source tree, and focused tests understandable after the QCOS archive removal. Maintain accurate source/status links and reproducible local checks. | Clean build/test instructions; no active documentation points to removed source; feature claims match current behavior. |
| 1. Complete source mapping | Resolve every target paper's exam, year/session, subject, language, provenance, SHA-256, and rights status. Keep owner attestation, machine observations, and reviewer decisions as separate fields. | Inventory accounts for all files, duplicates/anomalies are resolved or excluded, and no inferred filename field is treated as verified. |
| 2. Establish one reviewed content set | Build a local review workflow for one selected exam/subject. Verify extracted question boundaries, diagrams, options, response type, marks, topic labels, key, solution, language, source location, rights, and version. | Reviewer can approve/correct/reject each item; fixtures prove that incomplete or unreviewed items cannot enter a mock. |
| 3. Deliver one rule-accurate mock | Implement one NEET/JEE profile from reviewed items: timing, navigation, supported answer types, positive/negative marking, submission, and worked review. | Exact golden fixtures and end-to-end tests cover scoring, unanswered items, timing, navigation, and unsupported-format refusal. |
| 4. Close the learning loop | Use completed attempts to show topic-level explanations and offer a learner-controlled study/revision plan from reviewed mappings. | Recommendation inputs are visible, reproducible, editable, and tested for missing/ambiguous mappings; no high-stakes automated judgment. |
| 5. Validate topic outlooks | Add a transparent historical topic baseline and forward-year holdouts, measuring coverage, uncertainty, calibration, and proper scores. | Every evaluated target uses only earlier papers; performance is compared with a declared baseline; weak evidence suppresses probabilities. |
| 6. Build a private dynamic service | Select hosting, authentication, retention, authorization, rate/resource limits, observability, recovery, accessibility, and an API schema. Connect only reviewed EdTech services and explicitly supported C17 calls. | Threat/privacy review, operational owner, integration and failure tests, recovery exercise, and target-device checks pass before production. |
| 7. Improve offline and accessibility | Make downloads, local progress, low-bandwidth use, language/script support, keyboard/screen-reader behavior, and cross-device behavior deliberate. Add accounts/sync only as an opt-in product decision. | Usability and accessibility testing with representative devices/languages; documented data lifecycle and deletion/export behavior. |
| 8. Scale and research selectively | Consider teacher/classroom tools, additional subjects/regions, multi-node processing, or a hardware port only when learner demand and measured workload justify them. Re-evaluate WTM/RTM planning as a study recommender research project. | Each expansion has its own rights review, reviewed corpus, privacy design, benchmarks, independent tests, and rollback plan. Hardware/OS ideas require real simulator or board evidence. |

## Release and evidence rules

- Mark every feature `implemented`, `partial`, `planned`, or `deferred`; link
  implementation claims to the current source and the narrowest relevant test.
- Treat source rights, question extraction quality, answer correctness,
  solution quality, and topic review as separate review gates.
- Use deterministic exact arithmetic only where the domain contract actually
  requires it. Exact computation does not make an incorrect model or answer
  correct.
- Keep forecasts in a separate evidence pipeline from scoring. A forecast may
  not change a learner's score, exam rules, or access to instruction.
- Fail explicitly on unsupported inputs. No approximate fallback may be
  returned with a success status.
- Preserve learner control, privacy, fair treatment, and a human correction
  path. Do not infer identity or sensitive traits from attempts.
- Do not claim production hosting, hardware execution, full ATSW, full exam
  importing, question-level prediction, or full QCOS until the matching
  system and tests exist.
