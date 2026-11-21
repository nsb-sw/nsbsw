# nsbsw

Reusable C++ / ROOT pieces for HIN analyses: one repo, decoupled packages,
all header-only. Used as a git submodule at `external/nsbsw` in repos made from
[root-analysis](https://github.com/nsb-sw/root-analysis).

| Package | What | Depends on |
|---|---|---|
| [`histograms/`](histograms/README.md) | THnSparse booking / projection / eta folding, safe get / require, ratios, axis structs, name keys | ROOT |
| [`fitting/`](fitting/README.md) | response fits (Gaussian core, trunc95, double Gaussian), truncated mean, Crystal Ball, fit guards | ROOT, `histograms/` |
| [`plotting/`](plotting/README.md) | two-pad / grid canvases, CMS header, axis tuning, data-driven ranges, saving, colors | ROOT |
| [`io/`](io/README.md) | file / list -> TChain, branch checks, progress bar | ROOT |
| [`hin/`](hin/README.md) | HiForest tree paths, filters, forest-version quirks, JEC eta and centrality edges | ROOT |

## Using it

```sh
git submodule add git@github.com:nsb-sw/nsbsw.git external/nsbsw
```

root-analysis already puts `external/` on the include path (CMake, SCRAM, and
`R__ADD_INCLUDE_PATH(external)` in macros), so:

```cpp
#include "nsbsw/plotting/PlotStyle.h"
#include "nsbsw/fitting/ResponseFits.h"

auto cv = nsbsw::plotting::MakeSquareTwoPad("cv");
auto fit = nsbsw::fitting::FitResponseCore(h);
```

Using a package = including it; nothing to enable. Each package is
`namespace nsbsw::<package>`, matching its directory. Header-only means it
also works straight from `root -l -b -q`, no build.

Update to a newer nsbsw, then commit the bump:

```sh
git submodule update --remote external/nsbsw
```

## Tests

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build
```

`tests/*.cxx` are compiled, `tests/*.C` run through `root -l -b -q`. The
checkout folder has to be named `nsbsw` (tests include `nsbsw/<pkg>/...` from
the parent directory, the same way analyses do from `external/`).
