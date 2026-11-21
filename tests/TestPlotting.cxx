#include "nsbsw/plotting/Colors.h"
#include "nsbsw/plotting/PlotStyle.h"
#include "nsbsw/plotting/Ranges.h"
#include "nsbsw/plotting/Save.h"

#include "Check.h"

#include "TH1D.h"
#include "TROOT.h"
#include "TSystem.h"

#include <cstdio>
#include <iostream>

using namespace nsbsw::plotting;

int main() {
  try {
    gROOT->SetBatch(true);
    SetupPlotStyle();

    TH1D h("h", "", 10, 0, 1);
    h.FillRandom("gaus", 1000);
    StyleH(&h, HiroshigeBlue(), 20);

    TwoPad cv = MakeSquareTwoPad("cv");
    CHECK(cv.c && cv.main && cv.ratio);
    cv.main->cd();
    TuneMain(&h, "entries");
    h.Draw();
    DrawHeader(cv.main, "5.36 TeV", 0.05);
    InfoLegend(0.2, 0.85, 0.5, 0.05, 0.04, {"Foo", "Bar"}, 1)->Draw();

    Grid g = MakeGrid("grid", 3, 2);
    CHECK(g.cells.size() == 6);
    for (const TwoPad &cell : g.cells) {
      CHECK(cell.main && cell.ratio);
    }

    // ranges
    TH1D r("r", "", 10, 0, 10);
    for (int b = 3; b <= 6; b++) {
      r.SetBinContent(b, 1.0 + 0.01 * b);
      r.SetBinError(b, 0.001);
    }
    const auto [ylo, yhi] = YRange({&r});
    CHECK(ylo < 1.03 && yhi > 1.06);
    const auto [xlo, xhi] = OccupiedRange({&r});
    CHECK(xlo == 1 && xhi == 7);
    RatioRange rr = GetRatioRange(&r, 2, 6);
    CHECK(!rr.log && rr.lo < 1.03 && rr.hi > 1.06 && rr.hi < 1.1);
    // one noisy point (100% error) doesn't stretch the range
    r.SetBinContent(4, 3.0);
    r.SetBinError(4, 3.0);
    CHECK(GetRatioRange(&r, 2, 6).hi < 1.1);
    CHECK(GetRatioRange({{1, 0}, {5, 0}, {1.2, 0}}).log);

    TCanvas *cz = MakeColzCanvas("cz");
    cz->cd();
    h.Draw();
    DrawRefLine(0, 1, 50);

    // save into a new nested dir
    const TString dir = "test_plotting_out/sub";
    SavePlot(cv.c, dir, "cv", {"png", "pdf"});
    CHECK(!gSystem->AccessPathName(dir + "/cv.png"));
    CHECK(!gSystem->AccessPathName(dir + "/cv.pdf"));
    gSystem->Exec("rm -rf test_plotting_out");
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
