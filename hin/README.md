# hin

`#include "nsbsw/hin/<Header>.h"`, `namespace nsbsw::hin`. Depends on ROOT only.

- `Forest.h`: HiForest tree paths (`tree::kEvent`, `kSkim`, `kHlt`, `kGgHi`, `kJetsPbPb`, `kJetsPP`), event filters (`kFiltersPbPb`, `kFiltersPP`), `kFlavorBranch`, and known differences between forest versions (comment block)
- `Binning.h`: JEC eta edges (`kJecAbsEtaEdges`, `kJecEtaEdges`), detector regions, centrality classes in percent, `HiBinFromPercent` / `PercentFromHiBin`

Constants live in headers, not JSON: compile-checked, and they work in the interpreter with no file paths.
