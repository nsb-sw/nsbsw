#ifndef NSBSW_HISTOGRAMS_OPERATIONS_H
#define NSBSW_HISTOGRAMS_OPERATIONS_H

// bin-by-bin math, from HIN-L2Residuals-JER include/plotting/Utilities.h

#include "TH1D.h"
#include "TString.h"

#include <cmath>
#include <vector>

namespace nsbsw::histograms {

// h1 / h2, bins left at zero where either is zero
inline TH1D *RatioH(const TH1D *h1, const TH1D *h2, const TString &name) {
  TH1D *r = (TH1D *)h1->Clone(name);
  r->SetDirectory(nullptr);
  r->Reset();
  for (int i = 1; i <= r->GetNbinsX(); i++) {
    const double v1 = h1->GetBinContent(i), e1 = h1->GetBinError(i);
    const double v2 = h2->GetBinContent(i), e2 = h2->GetBinError(i);
    if (std::abs(v2) < 1e-9 || std::abs(v1) < 1e-9) {
      continue;
    }
    const double rv = v1 / v2;
    r->SetBinContent(i, rv);
    r->SetBinError(i, rv * std::hypot(e1 / v1, e2 / v2));
  }
  return r;
}

inline void Normalize(TH1 *h) {
  const double integral = h->Integral();
  if (integral > 0.0) {
    h->Scale(1.0 / integral);
  }
}

// |eta| histogram mirrored onto full eta; fullEdges symmetric, twice the bins
inline TH1D *Reflect(const TH1D *hAbs, const std::vector<double> &fullEdges,
                     const TString &name) {
  const int n = hAbs->GetNbinsX();
  TH1D *h = new TH1D(name, "", (int)fullEdges.size() - 1, fullEdges.data());
  h->SetDirectory(nullptr);
  for (int i = 1; i <= 2 * n; i++) {
    const int a = (i <= n) ? (n - i + 1) : (i - n);
    h->SetBinContent(i, hAbs->GetBinContent(a));
    h->SetBinError(i, hAbs->GetBinError(a));
  }
  return h;
}

// (sum w)^2 / sum w^2, the entry count a weighted histogram is worth
inline double EffEntries(const TH1 *h, int binLo = 1, int binHi = -1) {
  if (binHi < 0) {
    binHi = h->GetNbinsX();
  }
  double sw = 0, sw2 = 0;
  for (int b = binLo; b <= binHi; b++) {
    sw += h->GetBinContent(b);
    sw2 += h->GetSumw2N() ? h->GetSumw2()->At(b) : h->GetBinContent(b);
  }
  return (sw > 0 && sw2 > 0) ? sw * sw / sw2 : 0.0;
}

} // namespace nsbsw::histograms

#endif
