#ifndef NSBSW_HISTOGRAMS_BINNING_H
#define NSBSW_HISTOGRAMS_BINNING_H

// axis descriptions, from HIN-L2Residuals-JER include/Binning.h

#include "Rtypes.h"
#include "TAxis.h"
#include "THnSparse.h"
#include "TString.h"

#include <vector>

namespace nsbsw::histograms {

// uniform axis
struct AxisBins {
  Int_t nBins;
  Double_t lo;
  Double_t hi;
  TString title = "";
};

// one slice of a variable, e.g. a pT or centrality range in a plot loop
struct RangeBin {
  Double_t lo;
  Double_t hi;
  TString title = "";
  TString shortName = "";
  Color_t color = kBlack;
};

// uniform placeholder spanning the edges, then SetVariableBins
inline AxisBins AxisBinsFromEdges(const std::vector<Double_t> &edges,
                                  const TString &title = "") {
  return {(Int_t)edges.size() - 1, edges.front(), edges.back(), title};
}

inline void SetVariableBins(THnSparse *h, Int_t axis,
                            const std::vector<Double_t> &edges) {
  h->GetAxis(axis)->Set((Int_t)edges.size() - 1, edges.data());
}

// consecutive edge pairs as slices
inline std::vector<RangeBin> RangeBins(const std::vector<Double_t> &edges) {
  std::vector<RangeBin> out;
  for (size_t i = 0; i + 1 < edges.size(); i++) {
    out.push_back({edges[i], edges[i + 1]});
  }
  return out;
}

} // namespace nsbsw::histograms

#endif
