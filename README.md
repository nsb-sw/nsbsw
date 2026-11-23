# nsbsw

Reusable C++ / ROOT pieces for HIN analyses: one repo, decoupled packages,
all header-only. Used as a git submodule at `external/nsbsw` in repos made from
the [root-analysis](https://github.com/nsb-sw/root-analysis) template.
Private for now, so cloning it needs access to the `nsb-sw` org. MIT-0
licensed.

| Package | What | Depends on |
|---|---|---|
| [`histograms/`](histograms/README.md) | THnSparse booking / projection / eta folding, safe get / require, ratios, axis structs, name keys | ROOT |
| [`fitting/`](fitting/README.md) | Gaussian fits (iterated, single / double over a bin range or truncation window), truncated mean, Crystal Ball, fit guards | ROOT, `histograms/` |
| [`plotting/`](plotting/README.md) | two-pad / grid canvases, CMS header, axis tuning, data-driven ranges, saving, colors | ROOT |
| [`io/`](io/README.md) | `.root` or `.txt` list -> TChain, branch existence + type checks, progress bar | ROOT |
| [`hin/`](hin/README.md) | HiForest tree paths, filters, forest-version quirks, JEC eta and centrality edges | ROOT |

## Using it

Repos made from root-analysis already have the submodule; after cloning,

```sh
git submodule update --init      # or clone with --recurse-submodules
```

To add it to some other repo:

```sh
git submodule add git@github.com:nsb-sw/nsbsw.git external/nsbsw
```

root-analysis already puts `external/` on the include path (CMake, SCRAM, and
`R__ADD_INCLUDE_PATH(external)` in macros), so:

```cpp
#include "nsbsw/plotting/PlotStyle.h"
#include "nsbsw/fitting/GaussFits.h"

auto cv = nsbsw::plotting::MakeSquareTwoPad("cv");
auto fit = nsbsw::fitting::FitIterGauss(h);
```

Using a package = including it; nothing to enable. Each package is
`namespace nsbsw::<package>`, matching its directory. Header-only means it
also works straight from `root -l -b -q`, no build.

The submodule is pinned to one nsbsw commit, so a change here reaches an
analysis only when that analysis moves its pin. Update to the newest nsbsw,
then commit the bump:

```sh
git submodule update --remote external/nsbsw
git commit -am "Bump nsbsw"
```

Other clones of that analysis (e.g. lxplus) then need
`git pull && git submodule update --init`.

A package may include another by full path (`fitting/` uses
`histograms/EffEntries`); the table lists each package's dependencies. If a
package ever needs compiled `.cxx` files it gets a CMake target, and analyses
add `add_subdirectory(external/nsbsw)`. Until then, nothing to build.

## Tests

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build
```

One compiled test per package (`tests/Test*.cxx`, throwing `CHECK` from
`tests/Check.h`) plus `tests/interpretedAll.C`, which includes every header
through `root -l -b -q`. The
checkout folder has to be named `nsbsw` (tests include `nsbsw/<pkg>/...` from
the parent directory, the same way analyses do from `external/`).
