#ifndef NSBSW_PLOTTING_RANGES_H
#define NSBSW_PLOTTING_RANGES_H

// axis ranges from the data, from HIN-L2Residuals-JER
// include/plotting/Utilities.h and JetHealth plotPromptVsRereco.C

#include "TH1D.h"
#include "TH2D.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>
#include <vector>

namespace nsbsw::plotting {

// y range over all hists, empty bins ignored, padded by pad x span
inline std::pair<double, double> YRange(const std::vector<TH1D *> &hv,
                                        double pad = 0.15) {
  double lo = 1e9, hi = -1e9;
  for (auto *h : hv) {
    if (!h) {
      continue;
    }
    for (int i = 1; i <= h->GetNbinsX(); i++) {
      const double v = h->GetBinContent(i), e = h->GetBinError(i);
      if (v == 0 && e == 0) {
        continue;
      }
      lo = std::min(lo, v - e);
      hi = std::max(hi, v + e);
    }
  }
  if (lo > hi) {
    return {0.88, 1.12};
  }
  const double span = hi - lo;
  return {lo - pad * span, hi + pad * span};
}

// COLZ range ignoring empty cells, which would pull the default down to 0
inline std::pair<double, double> ZRange(const TH2D *h, double pad = 0.15) {
  double lo = 1e9, hi = -1e9;
  for (int ix = 1; ix <= h->GetNbinsX(); ix++) {
    for (int iy = 1; iy <= h->GetNbinsY(); iy++) {
      const double v = h->GetBinContent(ix, iy), e = h->GetBinError(ix, iy);
      if (v == 0 && e == 0) {
        continue;
      }
      lo = std::min(lo, v);
      hi = std::max(hi, v);
    }
  }
  if (lo > hi) {
    return {0.0, 1.0};
  }
  const double span = hi - lo;
  if (span < 1e-9) {
    return {lo - 0.05 * std::max(std::fabs(lo), 1.0),
            hi + 0.05 * std::max(std::fabs(hi), 1.0)};
  }
  return {lo - pad * span, hi + pad * span};
}

// x range of occupied bins (same binning in all hists) plus one bin each
// side; only bins with values in [yLo, yHi] count. {0, 0} when all empty
inline std::pair<double, double>
OccupiedRange(const std::vector<TH1D *> &hv,
              double yLo = -std::numeric_limits<double>::infinity(),
              double yHi = std::numeric_limits<double>::infinity()) {
  int loBin = -1, hiBin = -1;
  TH1D *ref = nullptr;
  for (auto *h : hv) {
    if (!h) {
      continue;
    }
    if (!ref) {
      ref = h;
    }
    for (int i = 1; i <= h->GetNbinsX(); i++) {
      const double v = h->GetBinContent(i), e = h->GetBinError(i);
      if ((v == 0 && e == 0) || v < yLo || v > yHi) {
        continue;
      }
      if (loBin < 0 || i < loBin) {
        loBin = i;
      }
      hiBin = std::max(hiBin, i);
    }
  }
  if (!ref || loBin < 0) {
    return {0.0, 0.0};
  }
  return {ref->GetXaxis()->GetBinLowEdge(std::max(1, loBin - 1)),
          ref->GetXaxis()->GetBinUpEdge(std::min(ref->GetNbinsX(), hiBin + 1))};
}

struct RatioRange {
  double lo = 1, hi = 1;
  bool log = false;
};

// ratio pad range from (value, error) points: only points with relative
// error < 20% count (loosened to 50%, then all, until 3 pass); log when
// hi / lo > 3, else padded and rounded to clean steps
inline RatioRange
GetRatioRange(const std::vector<std::pair<double, double>> &pts) {
  RatioRange rr;
  for (double maxRel : {0.2, 0.5, 1e9}) {
    double lo = 1, hi = 1;
    int n = 0;
    for (const auto &[v, ev] : pts) {
      if (v <= 0 || ev > maxRel * v) {
        continue;
      }
      lo = std::min(lo, v);
      hi = std::max(hi, v);
      n++;
    }
    rr.lo = lo;
    rr.hi = hi;
    if (n >= 3) {
      break;
    }
  }
  if (rr.hi / rr.lo > 3) {
    rr.log = true;
    rr.lo /= 1.3;
    rr.hi *= 1.3;
    return rr;
  }
  const double pad = 0.08 * (rr.hi - rr.lo) + 0.005;
  rr.lo -= pad;
  rr.hi += pad;
  const double span = rr.hi - rr.lo;
  const double step = span < 0.05  ? 0.005
                      : span < 0.2 ? 0.01
                      : span < 0.5 ? 0.05
                                   : 0.1;
  rr.lo = std::floor(rr.lo / step) * step;
  rr.hi = std::ceil(rr.hi / step) * step;
  return rr;
}

// GetRatioRange over a ratio histogram's bins in [xLo, xHi]
inline RatioRange GetRatioRange(const TH1D *r, double xLo, double xHi) {
  std::vector<std::pair<double, double>> pts;
  for (int b = r->FindFixBin(xLo); b <= r->FindFixBin(xHi * 0.9999); b++) {
    pts.push_back({r->GetBinContent(b), r->GetBinError(b)});
  }
  return GetRatioRange(pts);
}

} // namespace nsbsw::plotting

#endif
