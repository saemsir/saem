# Saem Physics

Saem is a physics-learning website and an independently developed exact-computation
kernel. The project keeps the public learning experience, local prototypes,
exam-content pipeline, and QCOS kernel as separate layers so that a demo is not
mistaken for a finished student service.

## What works today

### Public static website

The root site is a static HTML/CSS/JavaScript website, deployable to GitHub
Pages. It currently provides:

- A searchable, filterable physics lesson library and programming examples.
- A YouTube channel upload feed refreshed during Pages builds, plus a live
  player that loads only after the visitor chooses to play.
- An interactive motion lab for exploring constant-acceleration motion.
- Guided practice with progress saved in that browser, and an eight-question,
  twelve-minute sample test with scoring and worked review. These are learning
  examples, not official NEET/JEE mocks.
- A paper-history outlook explorer and a separate corpus coverage explorer.
  The static corpus is a text-free index of source metadata and candidate
  keyword tags; those unreviewed tags are not presented as calibrated
  predictions. Calibrated outlooks require eligible reviewed history and
  past-only validation.
- Private PDF practice in the browser, with an optional local answer-key file
  matched to the selected PDF's SHA-256. It supports only the implemented
  single-choice and numeric response formats; it is not a full exam importer.

Student practice state and selected PDFs/answer keys remain in the browser.
There is no student account or answer-upload service in this site.

### Local dynamic prototype

`dynamic-site/` is a development prototype, not the public Pages backend. Its
versioned API binds to loopback by default and exposes bounded demonstrations:

| Route | Capability |
|---|---|
| `GET /api/v1/health` | Report the API and linked kernel status. |
| `GET /api/v1/papers` | Return the local paper-file inventory; not paper contents. |
| `POST /api/v1/kernel/rational` | Exact rational add, subtract, multiply, and divide. |
| `POST /api/v1/atsw/action` | Compute an exact finite discrete action-cost sum from 1-32 supplied points. |
| `POST /api/v1/algebra/norm` | Compute an exact squared norm in Q, Q(i), H, or O, with up to 8 components. |

The API validates JSON shape, input sizes, types, and operation bounds before
calling the C17 bridge. Rational inputs and outputs are decimal strings, so
these demonstrations do not silently pass through floating-point arithmetic.
The algebra levels are Q, complex numbers, quaternions, and octonions; level 4
and higher are unsupported and refused.

**ATSW status:** the action route is only a finite discrete sum of `m * v * ds`.
It does not implement stationary-path search, null-vector superposition,
observer transforms, WTM/RTM/STM/LTM/TLM synchronization, or the full ATSW
engine. Those remain design and implementation work.

### QCOS and computational core

The active restored source tree is [`saem-unified/`](saem-unified/), separate
from the root website. Its C17 kernel includes exact rational and algebra
operations, bounded rational-matrix operations, and related state, gate,
journal, seal, governance, and real-time modules. C++17 domain and reference
engines are also maintained separately. Each subsystem's implementation and
verification status is recorded in its own status documents; the presence of
source code does not mean every engine is integrated into the website.

The API currently bridges only the rational, algebra-norm, and discrete ATSW
demonstrations listed above. Exam scoring, question generation, paper
interpretation, and prediction are not kernel capabilities. No public student
API currently calls this C17 service.

## Architecture and data boundaries

```text
GitHub Pages
  static HTML/CSS/JavaScript
  ├─ public lesson and channel-feed data
  ├─ text-free exam-corpus index
  └─ student attempts and selected PDF practice kept in the browser

Local dynamic prototype (loopback)
  browser demo -> versioned Python API adapter -> narrow C bridge -> C17 kernel
                    └-> paper inventory metadata (never PDF contents)

Future student service (not deployed)
  approved frontend -> authenticated, bounded backend
                         ├─ reviewed exam-content/domain service
                         └─ explicitly supported C17 kernel operations
```

Keep the layers distinct:

- PDFs and extracted question text are not included in the public Pages
  artifact or dynamic Docker image. Check source and redistribution rights
  before publishing question content.
- Filename hints and extracted topic candidates are not owner-confirmed
  metadata. Preserve provenance and review status for every source and
  question.
- Forecasts must use papers earlier than their target year and must pass
  past-only evaluation against a declared baseline before probabilities are
  shown. A topic frequency is not a prediction of a particular question.
- Keep student identity and attempts private by default. Accounts, sharing,
  retention, and any server-side student data require explicit product and
  privacy decisions.
- The Docker/Cloud Run configuration is preview scaffolding, not a public
  deployment. Do not remove its IAM-only access boundary to make a demo public.

## Run locally

Serve the static site from the repository root:

```sh
python3 -m http.server 8000
```

Then open `http://localhost:8000`.

Run the local dynamic prototype:

```sh
python3 -m pip install -r dynamic-site/requirements.txt
python3 dynamic-site/server.py
```

Open the address printed by the server. Keep it on loopback for local
development; it is not configured as a production service.

## Validate

From the repository root:

```sh
python3 -m pip install -r dynamic-site/requirements.txt -r tools/requirements-exam-corpus.txt
python3 dynamic-site/test_server.py
python3 dynamic-site/test_exam_content.py
node tools/test_student_studio.js
python3 tools/test_build_exam_corpus.py
python3 tools/test_exam_corpus_data.py
```

To rebuild the static exam-corpus index, run:

```sh
python3 tools/build_exam_corpus.py
```

The source-tree checks are independent. From `saem-unified/`:

```sh
make test
make c17
```

These targets cover the JavaScript reference and C++ differential tests, and
the C17 build/oracle/sanitizer checks respectively. Tool availability and
results are local; consult `saem-unified/docs/STATUS.md` and
`docs/SAEM_EDTECH_ARCHITECTURE.md` for current evidence.

## Repository map

| Path | Purpose |
|---|---|
| `index.html`, `style.css`, `script.js` | Public static site. |
| `student-studio.js` | Browser-side practice, paper workflow, and forecast logic. |
| `data/exam-corpus.json` | Generated text-free exam-source index. |
| `tools/` | Corpus build/validation and channel-feed preparation. |
| `dynamic-site/` | Loopback API prototype, C bridge, browser demo, and tests. |
| `saem-unified/` | Restored C++17 and C17 implementation, build tools, and tests. |
| `QCOS/` | QCOS specifications and work/read matrices, including ATSW design. |
| `docs/SAEM_EDTECH_ARCHITECTURE.md` | Product boundaries, evidence gates, and implementation plan. |
| `docs/EXAM_TIME_MATRIX.md` | Exam-content workflow, status, and staged deliverables. |

Use the buildable source tree in `saem-unified/` for kernel work. Archived
bundle snapshots under `references/` are reference material, not the active
build input.

## How to move the project forward

Follow the specification and status in `QCOS/INSTRUCTIONS_2026-11-29.md`,
`QCOS/CONSTITUTION.md`, `QCOS/WORKMATRIX.md`, and
`QCOS/READMATRIX.md`. In particular, keep the kernel's work-time gates in
their documented order; do not describe an architectural plan as an
implemented capability.

1. **Finish ATSW as a tested kernel slice.** Translate the QCOS definition into
   explicit types, invariants, bounded inputs, and refusal behavior. Implement
   the required path/observer/synchronization stages in their specified order;
   verify them against an independent oracle and adversarial boundary cases.
   Keep the existing API sum labelled as a demonstration until this work is
   complete.
2. **Expose only verified operations.** Extend the versioned adapter after the
   corresponding core behavior has tests. Define request and response schemas,
   limits, errors, and compatibility tests; never return a success-shaped
   fallback for unsupported inputs.
3. **Map and review exam content.** Resolve source metadata and rights,
   preserve hashes/provenance, and review extracted questions, assets, answer
   keys, solutions, topics, language, and exam rules. Do not put unreviewed
   content into student mocks or forecasts.
4. **Build one exact exam workflow at a time.** Implement a selected
   exam/rule-profile mock with supported question types, timing, navigation,
   scoring, and worked review. Test against reviewed fixtures before expanding
   to other exams or formats.
5. **Validate the learning outlook.** Keep target-year data out of training,
   report coverage and uncertainty, compare against a historical baseline,
   and suppress probabilities unless held-out evidence meets documented
   thresholds. Do not claim question-level prediction without separate
   evidence.
6. **Choose production hosting deliberately.** Before deploying a student
   service, settle authentication, privacy/retention, content permissions,
   rate and resource limits, observability, recovery, accessibility, and
   operational ownership. Keep GitHub Pages as the static site until a
   separately reviewed backend is ready.

The project is ready to progress through small, independently testable
deliverables: reviewed source mapping, a single ATSW slice, one reviewed exam
profile, and only then a production service.
