#ifndef NSBSW_FITTING_GAUSSFITS_H
#define NSBSW_FITTING_GAUSSFITS_H

// Gaussian fits: iterated mean +- n sigma window (L2Res plotResponseStages), single and double
// Gaussian over a bin range or a TruncBins window (L2Res
// local/checks/PlotFinalResponseFit.C)

#include "nsbsw/fitting/Truncation.h"
#include "nsbsw/histograms/Operations.h"

#include "TF1.h"
#include "TFitResult.h"
#include "TH1D.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace nsbsw::fitting {

constexpr double kFitMinEff = 50.0;
constexpr double kIterSigma = 1.5;
constexpr int kIterN = 3;
constexpr double kTruncFraction = 0.95;

struct GaussFit {
  bool ok = false;
  double amp = 0, mean = 0, meanErr = 0, sigma = 0, sigmaErr = 0;

  // sigma / mean, the JER for a response
  double Resolution() const { return sigma / mean; }
  double ResolutionErr() const {
    return Resolution() * std::sqrt(std::pow(sigmaErr / sigma, 2) +
                                    std::pow(meanErr / mean, 2));
  }
};

// Gaussian over mean +- nSigma sigma, refit nIter times starting from the
// histogram mean and RMS
inline GaussFit FitIterGauss(TH1D *h, double nSigma = kIterSigma,
                             int nIter = kIterN) {
  GaussFit r;
  if (histograms::EffEntries(h) < kFitMinEff) {
    return r;
  }
  double m = h->GetMean(), s = h->GetRMS(), lo = 0, hi = 0;
  TF1 f("itergauss", "gaus", h->GetXaxis()->GetXmin(),
        h->GetXaxis()->GetXmax());
  for (int i = 0; i < nIter; i++) {
    f.SetParameters(h->GetMaximum(), m, s);
    lo = m - nSigma * s;
    hi = m + nSigma * s;
    if (h->Fit(&f, "QNR0", "", lo, hi) != 0) {
      return r;
    }
    m = f.GetParameter(1);
    s = std::fabs(f.GetParameter(2));
  }
  // runaway: mean left the last window
  r.ok = s > 0 && m >= lo && m <= hi;
  r.amp = f.GetParameter(0);
  r.mean = m;
  r.meanErr = f.GetParError(1);
  r.sigma = s;
  r.sigmaErr = f.GetParError(2);
  return r;
}

// single Gaussian over bins [binLo, binHi], seeded at the peak with the
// window RMS
inline GaussFit FitGaussInRange(TH1D *h, int binLo, int binHi) {
  GaussFit r;
  if (histograms::EffEntries(h) < kFitMinEff || binHi <= binLo) {
    return r;
  }
  const double rms = TruncMeanInRange(h, binLo, binHi).sigma;
  if (rms <= 0) {
    return r;
  }
  TF1 f("gaussrange", "gaus", h->GetBinLowEdge(binLo),
        h->GetBinLowEdge(binHi + 1));
  f.SetParameters(h->GetMaximum(), h->GetBinCenter(h->GetMaximumBin()), rms);
  TFitResultPtr res = h->Fit(&f, "NQSR0");
  if (!res.Get() || !res->IsValid()) {
    return r;
  }
  r.amp = res->Parameter(0);
  r.mean = res->Parameter(1);
  r.meanErr = res->ParError(1);
  r.sigma = std::fabs(res->Parameter(2));
  r.sigmaErr = res->ParError(2);
  r.ok = r.sigma > 0 && r.mean >= f.GetXmin() && r.mean <= f.GetXmax();
  return r;
}

// FitTruncGauss(h) = single Gaussian over the trunc95 window
inline GaussFit FitTruncGauss(TH1D *h, double fraction = kTruncFraction) {
  const auto [lo, hi] = TruncBins(h, fraction);
  return FitGaussInRange(h, lo, hi);
}

struct DoubleGaussFit {
  bool ok = false;
  // component 0 = narrower
  double amp[2] = {0, 0}, mean[2] = {0, 0}, sigma[2] = {0, 0};
  double meanErr[2] = {0, 0}, sigmaErr[2] = {0, 0};
  // amplitude x sigma fraction
  double frac[2] = {0, 0};
  double lo = 0, hi = 0;
  // mixture mean / sigma
  GaussFit mix;
};

// gaus(0) + gaus(3) over bins [binLo, binHi], narrow seeded at the peak
// (0.7 x window RMS), wide at the window mean (1.5 x window RMS); sigma
// limited to [0.05 x RMS, half the window]
inline DoubleGaussFit FitDoubleGaussInRange(TH1D *h, int binLo, int binHi) {
  DoubleGaussFit d;
  if (histograms::EffEntries(h) < kFitMinEff || binHi <= binLo) {
    return d;
  }
  const TruncResult win = TruncMeanInRange(h, binLo, binHi);
  if (win.sigma <= 0) {
    return d;
  }
  d.lo = h->GetBinLowEdge(binLo);
  d.hi = h->GetBinLowEdge(binHi + 1);
  const double max = h->GetMaximum();
  const double rms = win.sigma;
  const double sMin = 0.05 * rms, sMax = 0.5 * (d.hi - d.lo);
  TF1 f("doublegauss", "gaus(0)+gaus(3)", d.lo, d.hi);
  f.SetParameters(0.7 * max, h->GetBinCenter(h->GetMaximumBin()), 0.7 * rms,
                  0.3 * max, win.mean, 1.5 * rms);
  f.SetParLimits(0, 0, 10 * max);
  f.SetParLimits(2, sMin, sMax);
  f.SetParLimits(3, 0, 10 * max);
  f.SetParLimits(5, sMin, sMax);
  TFitResultPtr res = h->Fit(&f, "NQSR0");
  if (!res.Get() || !res->IsValid()) {
    return d;
  }
  int k[2] = {0, 3};
  if (std::fabs(res->Parameter(5)) < std::fabs(res->Parameter(2))) {
    std::swap(k[0], k[1]);
  }
  double w[2];
  for (int c = 0; c < 2; c++) {
    d.amp[c] = res->Parameter(k[c]);
    d.mean[c] = res->Parameter(k[c] + 1);
    d.sigma[c] = std::fabs(res->Parameter(k[c] + 2));
    d.meanErr[c] = res->ParError(k[c] + 1);
    d.sigmaErr[c] = res->ParError(k[c] + 2);
    w[c] = std::fabs(d.amp[c] * d.sigma[c]);
  }
  // degenerate: a component outside the window or pinned at a sigma limit
  for (int c = 0; c < 2; c++) {
    if (d.mean[c] < d.lo || d.mean[c] > d.hi || d.sigma[c] < 1.01 * sMin ||
        d.sigma[c] > 0.99 * sMax) {
      return d;
    }
  }
  const double wsum = w[0] + w[1];
  if (wsum <= 0) {
    return d;
  }
  d.frac[0] = w[0] / wsum;
  d.frac[1] = w[1] / wsum;
  GaussFit &m = d.mix;
  m.mean = d.frac[0] * d.mean[0] + d.frac[1] * d.mean[1];
  m.meanErr = std::sqrt(std::pow(d.frac[0] * d.meanErr[0], 2) +
                        std::pow(d.frac[1] * d.meanErr[1], 2));
  m.sigma = std::sqrt(std::max(
      0.0, d.frac[0] * (d.sigma[0] * d.sigma[0] + d.mean[0] * d.mean[0]) +
               d.frac[1] * (d.sigma[1] * d.sigma[1] + d.mean[1] * d.mean[1]) -
               m.mean * m.mean));
  m.sigmaErr = std::sqrt(std::pow(d.frac[0] * d.sigmaErr[0], 2) +
                         std::pow(d.frac[1] * d.sigmaErr[1], 2));
  m.ok = m.sigma > 0;
  d.ok = m.ok;
  return d;
}

// FitTruncDoubleGauss(h) = double Gaussian over the trunc95 window
inline DoubleGaussFit FitTruncDoubleGauss(TH1D *h,
                                          double fraction = kTruncFraction) {
  const auto [lo, hi] = TruncBins(h, fraction);
  return FitDoubleGaussInRange(h, lo, hi);
}

} // namespace nsbsw::fitting

#endif
