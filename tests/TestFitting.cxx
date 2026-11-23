#include "nsbsw/fitting/CrystalBall.h"
#include "nsbsw/fitting/FitGuards.h"
#include "nsbsw/fitting/GaussFits.h"
#include "nsbsw/fitting/Truncation.h"

#include "Check.h"

#include "TH1D.h"
#include "TRandom3.h"

#include <cmath>
#include <iostream>

using namespace nsbsw::fitting;

int main() {
  try {
    TRandom3 rng(1);

    TH1D h("h", "", 300, 0, 3);
    h.Sumw2();
    for (int i = 0; i < 100000; i++) {
      h.Fill(rng.Gaus(1.0, 0.1));
    }
    GaussFit core = FitIterGauss(&h);
    CHECK(core.ok);
    CHECK(std::fabs(core.mean - 1.0) < 0.02);
    CHECK(std::fabs(core.sigma - 0.1) < 0.002);
    CHECK(std::fabs(core.Resolution() - 0.1) < 0.003);

    const auto [lo, hi] = TruncBins(&h, 0.95);
    CHECK(h.Integral(lo, hi) >= 0.95 * h.Integral());

    GaussFit tg = FitTruncGauss(&h);
    CHECK(tg.ok);
    CHECK(std::fabs(tg.mean - 1.0) < 0.02);

    // Trunc* = TruncBins + *InRange, any fraction
    const auto [lo68, hi68] = TruncBins(&h, 0.68);
    GaussFit tg68 = FitTruncGauss(&h, 0.68);
    CHECK(tg68.ok);
    CHECK(tg68.mean == FitGaussInRange(&h, lo68, hi68).mean);
    CHECK(std::fabs(tg68.sigma - 0.1) < 0.005);

    // 70% narrow (0.08) + 30% wide (0.20)
    TH1D h2("h2", "", 300, 0, 3);
    h2.Sumw2();
    for (int i = 0; i < 200000; i++) {
      h2.Fill(rng.Uniform() < 0.7 ? rng.Gaus(1.0, 0.08) : rng.Gaus(1.0, 0.20));
    }
    DoubleGaussFit dg = FitTruncDoubleGauss(&h2);
    CHECK(dg.ok);
    CHECK(dg.sigma[0] < dg.sigma[1]);
    CHECK(std::fabs(dg.sigma[0] - 0.08) < 0.01);
    CHECK(std::fabs(dg.sigma[1] - 0.20) < 0.03);
    CHECK(std::fabs(dg.mix.mean - 1.0) < 0.02);

    // nothing response-specific: negative mean, wide scale
    TH1D h4("h4", "", 200, -50, 50);
    h4.Sumw2();
    for (int i = 0; i < 200000; i++) {
      h4.Fill(rng.Uniform() < 0.7 ? rng.Gaus(-5, 4) : rng.Gaus(-5, 10));
    }
    GaussFit it4 = FitIterGauss(&h4);
    CHECK(it4.ok && std::fabs(it4.mean + 5) < 0.3);
    CHECK(FitTruncGauss(&h4).ok);
    DoubleGaussFit dg4 = FitTruncDoubleGauss(&h4);
    CHECK(dg4.ok);
    CHECK(std::fabs(dg4.sigma[0] - 4) < 0.5);
    CHECK(std::fabs(dg4.sigma[1] - 10) < 1.5);
    CHECK(std::fabs(dg4.mix.mean + 5) < 0.3);

    // too few entries, with and without Sumw2
    TH1D h3("h3", "", 300, 0, 3);
    for (int i = 0; i < 20; i++) {
      h3.Fill(rng.Gaus(1.0, 0.1));
    }
    CHECK(!FitIterGauss(&h3).ok);
    h3.Sumw2();
    CHECK(!FitTruncDoubleGauss(&h3).ok);

    // trunc95 of a Gaussian: mean kept, width a bit under sigma
    TruncResult tr = TruncMean(&h, 0.95);
    CHECK(tr.ok);
    CHECK(std::fabs(tr.mean - 1.0) < 0.005);
    CHECK(tr.sigma < 0.1 && tr.sigma > 0.08);

    // caller's axis range survives, no range stays no range
    h.GetXaxis()->SetRange(50, 250);
    TruncMean(&h, 0.95);
    FitTruncGauss(&h);
    CHECK(h.GetXaxis()->GetFirst() == 50 && h.GetXaxis()->GetLast() == 250);
    h.GetXaxis()->SetRange(0, 0);
    TruncMean(&h, 0.95);
    CHECK(!h.GetXaxis()->TestBit(TAxis::kAxisRange));

    // Crystal Ball recovers the Gaussian core
    TF1 *cb = MakeDoubleSidedCB("cb", 0.6, 1.4);
    cb->SetParameters(h.GetMaximum(), 1.0, 0.1, 1.5, 5, 1.5, 5);
    cb->SetParLimits(3, 0.5, 5);
    cb->SetParLimits(4, 1.1, 50);
    cb->SetParLimits(5, 0.5, 5);
    cb->SetParLimits(6, 1.1, 50);
    CHECK(h.Fit(cb, "QNR0") == 0);
    CHECK(std::fabs(cb->GetParameter(1) - 1.0) < 0.005);
    CHECK(std::fabs(cb->GetParameter(2) - 0.1) < 0.005);
    delete cb;

    CHECK(CanFit(&h, 1000) && !CanFit(&h3, 1000));
    CHECK(CanFit(&h, {0.9, 1.1}, 1000) && !CanFit(&h, {2.5, 2.9}, 1));
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
