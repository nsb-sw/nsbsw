# histograms

`#include "nsbsw/histograms/<Header>.h"`, `namespace nsbsw::histograms`. Depends on ROOT only.

- `Binning.h`: `AxisBins` (uniform axis + title), `RangeBin` (a slice with title / color), `AxisBinsFromEdges`, `SetVariableBins`, `RangeBins(edges)`
- `Sparse.h`
  - `MakeTHnSparse<T>(name, title, {AxisBins...})`, titled axes, Sumw2 on
  - `Project1D` / `Project2D` with `{axis, lo, hi}` ranges, reset after, detached from any file
  - `FoldEtaAxis`: eta -> |eta|
- `Access.h`: `Has`, `GetClone<T>` / `GetCloneAny<T>` (detached clone or nullptr), `Require<T>` (throws when missing), `WriteAll`
- `Operations.h`: `RatioH`, `Normalize`, `Reflect` (|eta| -> eta), `EffEntries`
- `Naming.h`: `EdgeKey` (-1.305 -> m1p305), `RangeKey("eta", 0, 1.3)` -> eta_0p0_1p3, `Join`, `CleanKey`
