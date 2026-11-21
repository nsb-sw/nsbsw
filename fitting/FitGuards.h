#ifndef NSBSW_FITTING_FITGUARDS_H
#define NSBSW_FITTING_FITGUARDS_H

// enough data to fit? from HIN-L2Residuals-JER include/Utilities.h
//   CanFit(obj)              at least 1 entry / point
//   CanFit(obj, n)           at least n
//   CanFit(obj, {lo, hi}, n) at least n in [lo, hi]

#include "TGraphErrors.h"
#include "TH1.h"

#include <utility>

namespace nsbsw::fitting {

inline bool CanFit(const TH1 *h, int minEntries = 1) {
  return h && h->GetEntries() >= minEntries;
}

inline bool CanFit(const TH1 *h, std::pair<double, double> range,
                   int minEntries = 1) {
  if (!h) {
    return false;
  }
  const int blo = h->FindFixBin(range.first);
  const int bhi = h->FindFixBin(range.second);
  return h->Integral(blo, bhi) >= minEntries;
}

inline bool CanFit(const TGraph *gr, int minPts = 1) {
  return gr && gr->GetN() >= minPts;
}

inline bool CanFit(const TGraph *gr, std::pair<double, double> range,
                   int minPts = 1) {
  if (!gr) {
    return false;
  }
  int n = 0;
  for (int i = 0; i < gr->GetN(); i++) {
    if (gr->GetX()[i] >= range.first - 1e-9 &&
        gr->GetX()[i] <= range.second + 1e-9) {
      n++;
    }
  }
  return n >= minPts;
}

} // namespace nsbsw::fitting

#endif
