# fitting

`#include "nsbsw/fitting/<Header>.h"`, `namespace nsbsw::fitting`. Depends on ROOT and `histograms/` (`EffEntries`).

- `ResponseFits.h` (all need 50 effective entries, else `ok == false`)
  - `FitResponseCore`: Gaussian over mean ± 1.5σ, 3 iterations (L2Res plotResponseStages)
  - `FitResponseTruncGauss`: single Gaussian over the trunc95 window
  - `FitResponseDoubleGauss`: two Gaussians over trunc95, narrow component first, amplitude × σ fractions and mixture mean / σ in `.mix`; degenerate fits rejected
- `Truncation.h`: `TruncBins` (central-fraction bin range), `TruncMeanInRange`, `TruncMean(h, 0.95)`
- `CrystalBall.h`: `DoubleSidedCB` (JetMETAnalysis fnc_dscb), `MakeDoubleSidedCB` (TF1 with named parameters, seed it yourself)
- `FitGuards.h`: `CanFit(h | graph, [range], [n])`
