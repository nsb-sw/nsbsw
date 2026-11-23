# plotting

`#include "nsbsw/plotting/<Header>.h"`, `namespace nsbsw::plotting`. Depends on ROOT only.

- `PlotStyle.h`
  - `SetupPlotStyle`, `StyleH`
  - `MakeSquareTwoPad(name)` -> `TwoPad` (canvas + main + ratio pad), `MakeGrid(name, nCol, nRow)` -> `Grid` (cells the size of one two-pad plot), `MakeSquareCanvas`, `MakeColzCanvas`; `SetMainMargins` / `SetRatioMargins` for hand-made pads
  - `TuneMain` / `TuneRatio` / `TuneSingle` axis styling
  - `DrawHeader` ("CMS Internal" + right-hand text), `InfoLegend`, `DrawErrorBars`, `DrawRefLine`, `FrameX`
- `Ranges.h`: `YRange`, `ZRange` (COLZ without empty cells), `OccupiedRange` (x range of filled bins), `GetRatioRange` (from points or a ratio TH1D; returns `RatioRange`, a range that ignores noisy points, log when wide)
- `Save.h`: `MakeDir`, `MakeTimestampDir`, `SavePlot(c, dir, base, {"png", "pdf"})`
- `Colors.h`: Hiroshige and Klimt palettes (MetBrewer) as `Color_t` functions
