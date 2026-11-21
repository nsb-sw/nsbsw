// every header through the interpreter: ctest runs
// root -l -b -q tests/interpretedAll.C with the parent dir on the path

#include "nsbsw/fitting/CrystalBall.h"
#include "nsbsw/fitting/FitGuards.h"
#include "nsbsw/fitting/ResponseFits.h"
#include "nsbsw/fitting/Truncation.h"
#include "nsbsw/hin/Binning.h"
#include "nsbsw/hin/Forest.h"
#include "nsbsw/histograms/Access.h"
#include "nsbsw/histograms/Binning.h"
#include "nsbsw/histograms/Naming.h"
#include "nsbsw/histograms/Operations.h"
#include "nsbsw/histograms/Sparse.h"
#include "nsbsw/io/Chain.h"
#include "nsbsw/io/Leaves.h"
#include "nsbsw/io/ProgressBar.h"
#include "nsbsw/plotting/Colors.h"
#include "nsbsw/plotting/PlotStyle.h"
#include "nsbsw/plotting/Ranges.h"
#include "nsbsw/plotting/Save.h"

#include "TH1D.h"
#include "TRandom3.h"
#include "TSystem.h"

#include <iostream>

using namespace nsbsw;

void interpretedAll() {
  TRandom3 rng(3);
  auto *hs = histograms::MakeTHnSparse("hs", "", {{150, 0, 3, "R"}});
  for (int i = 0; i < 20000; i++) {
    const double x[1] = {rng.Gaus(1.0, 0.1)};
    hs->Fill(x);
  }
  TH1D *h = histograms::Project1D(hs, 0);
  const fitting::RespFit r = fitting::FitResponseCore(h);
  plotting::TwoPad cv = plotting::MakeSquareTwoPad("cv");
  cv.main->cd();
  h->Draw();
  plotting::DrawHeader(cv.main, "test", 0.05);
  if (!r.ok || std::fabs(r.mean - 1.0) > 0.01 ||
      hin::HiBinFromPercent(10) != 20 || io::TerminalWidth() < 1) {
    std::cerr << "interpretedAll failed\n";
    gSystem->Exit(1);
  }
}
