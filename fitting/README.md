# fitting

`#include "nsbsw/fitting/<Header>.h"`, `namespace nsbsw::fitting`. Depends on ROOT and `histograms/` (`EffEntries`).

- `GaussFits.h` (all need `kFitMinEff` = 50 effective entries, else `ok == false`). Results are `GaussFit` (`mean`, `sigma` + errors, `Resolution()` = σ/mean, `ResolutionErr()`) or `DoubleGaussFit` (per component, narrow first). `ok` = converged, σ > 0, mean inside the fit window (no sign requirement, so guard `Resolution()` when the mean can be ≈ 0)
  - `FitIterGauss(h, nSigma = 1.5, nIter = 3)`: Gaussian over mean ± nSigma·σ, refit nIter times from the histogram mean / RMS (L2Res plotResponseStages)
  - `FitGaussInRange(h, binLo, binHi)` / `FitTruncGauss(h, fraction = 0.95)`: single Gaussian over a bin range / the `TruncBins` window
  - `FitDoubleGaussInRange(h, binLo, binHi)` / `FitTruncDoubleGauss(h, fraction = 0.95)`: two Gaussians, narrow component first, amplitude × σ fractions and mixture mean / σ in `.mix`; degenerate fits (component mean outside the window, σ pinned at a limit) rejected. Seeds scale with the window RMS, σ limited to [0.05 × RMS, half the window]
- `Truncation.h`: `TruncBins` (central-fraction bin range), `TruncMeanInRange`, `TruncMean(h, 0.95)`, both returning `TruncResult` (mean, sigma, errors, effective entries)
- `CrystalBall.h`: `DoubleSidedCB` (JetMETAnalysis fnc_dscb), `MakeDoubleSidedCB` (TF1 with named parameters, seed it yourself)
- `FitGuards.h`: `CanFit(h | graph, [range], [n])`
