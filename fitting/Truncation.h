#ifndef NSBSW_FITTING_TRUNCATION_H
#define NSBSW_FITTING_TRUNCATION_H

// central-fraction truncated mean and width, from HIN-L2Residuals-JER
// include/Truncation.h

#include "TH1D.h"
#include "TMath.h"

#include <utility>

namespace nsbsw::fitting {

struct TruncResult {
  bool ok = false;
  double mean = 0, meanErr = 0, sigma = 0, sigmaErr = 0, nEff = 0;
};

// bin range holding the central fraction of the integral, half the rest cut
// off each side
inline std::pair<int, int> TruncBins(const TH1D *h, double fraction) {
  const int n = h->GetNbinsX();
  const double tail = 0.5 * (1.0 - fraction) * h->Integral(1, n);
  int lo = 1, hi = n;
  double run = 0;
  for (int b = 1; b <= n; b++) {
    run += h->GetBinContent(b);
    if (run > tail) {
      lo = b;
      break;
    }
  }
  run = 0;
  for (int b = n; b >= 1; b--) {
    run += h->GetBinContent(b);
    if (run > tail) {
      hi = b;
      break;
    }
  }
  return {lo, hi};
}

// mean and RMS of h in [binLo, binHi]; errors from the entries in range,
// large-N approximation for the width
inline TruncResult TruncMeanInRange(TH1D *h, int binLo, int binHi) {
  TruncResult r;
  const double total = h->Integral();
  if (binLo > binHi || total <= 0) {
    return r;
  }
  const double nIn = h->Integral(binLo, binHi);
  r.nEff = h->GetEntries() * nIn / total;
  if (r.nEff <= 1) {
    return r;
  }
  // put back whatever range the caller had
  TAxis *ax = h->GetXaxis();
  const bool hadRange = ax->TestBit(TAxis::kAxisRange);
  const int first = ax->GetFirst(), last = ax->GetLast();
  ax->SetRange(binLo, binHi);
  r.mean = h->GetMean();
  r.sigma = h->GetRMS();
  if (hadRange) {
    ax->SetRange(first, last);
  } else {
    ax->SetRange(0, 0);
  }
  r.meanErr = r.sigma / TMath::Sqrt(r.nEff);
  r.sigmaErr = r.sigma / TMath::Sqrt(2.0 * (r.nEff - 1.0));
  r.ok = true;
  return r;
}

// TruncMean(h, 0.95) = trunc95
inline TruncResult TruncMean(TH1D *h, double fraction) {
  const auto [lo, hi] = TruncBins(h, fraction);
  return TruncMeanInRange(h, lo, hi);
}

} // namespace nsbsw::fitting

#endif
