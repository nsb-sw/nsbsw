#ifndef NSBSW_HISTOGRAMS_SPARSE_H
#define NSBSW_HISTOGRAMS_SPARSE_H

// THnSparse booking, projections and eta folding, from HIN-L2Residuals-JER
// include/Utilities.h

#include "nsbsw/histograms/Binning.h"

#include "TArrayD.h"
#include "TH1D.h"
#include "TH2D.h"
#include "THnSparse.h"
#include "TMath.h"
#include "TString.h"

#include <vector>

namespace nsbsw::histograms {

// one axis titled per AxisBins, Sumw2 on
template <typename T = THnSparseD>
T *MakeTHnSparse(const TString &name, const TString &title,
                 const std::vector<AxisBins> &axes) {
  const Int_t ndim = axes.size();
  std::vector<Int_t> nbins;
  std::vector<Double_t> xmin, xmax;
  for (const auto &ax : axes) {
    nbins.push_back(ax.nBins);
    xmin.push_back(ax.lo);
    xmax.push_back(ax.hi);
  }
  T *h = new T(name, title, ndim, nbins.data(), xmin.data(), xmax.data());
  for (Int_t i = 0; i < ndim; i++) {
    h->GetAxis(i)->SetTitle(axes[i].title);
  }
  h->Sumw2();
  return h;
}

struct SparseRange {
  Int_t axis;
  Double_t lo;
  Double_t hi;
};

inline void SetAxisRange(THnSparse *h, Int_t axis, Double_t lo, Double_t hi) {
  h->GetAxis(axis)->SetRangeUser(lo, hi);
}

inline void ResetAxisRange(THnSparse *h, Int_t axis) {
  h->GetAxis(axis)->SetRange(0, 0);
}

// projection with ranges applied, ranges reset after
inline TH1D *Project1D(THnSparse *h, Int_t projAxis,
                       const std::vector<SparseRange> &ranges = {},
                       const TString &suffix = "") {
  for (const auto &r : ranges) {
    SetAxisRange(h, r.axis, r.lo, r.hi);
  }
  TH1D *out = h->Projection(projAxis);
  out->SetName(out->GetName() + suffix);
  out->SetTitle("");
  out->SetDirectory(nullptr);
  for (const auto &r : ranges) {
    ResetAxisRange(h, r.axis);
  }
  return out;
}

inline TH2D *Project2D(THnSparse *h, Int_t xAxis, Int_t yAxis,
                       const std::vector<SparseRange> &ranges = {},
                       const TString &suffix = "") {
  for (const auto &r : ranges) {
    SetAxisRange(h, r.axis, r.lo, r.hi);
  }
  TH2D *out = h->Projection(yAxis, xAxis);
  out->SetName(out->GetName() + suffix);
  out->SetTitle("");
  out->SetDirectory(nullptr);
  for (const auto &r : ranges) {
    ResetAxisRange(h, r.axis);
  }
  return out;
}

// eta -> |eta|: eta axis symmetric around 0 with an even number of bins,
// other axes copied unchanged
inline THnSparse *FoldEtaAxis(THnSparse *h, Int_t etaAxis,
                              const TString &newName = "") {
  const Int_t ndim = h->GetNdimensions();
  const Int_t nAbsEta = h->GetAxis(etaAxis)->GetNbins() / 2;

  std::vector<Int_t> nbins(ndim);
  std::vector<Double_t> xmin(ndim), xmax(ndim);
  for (Int_t i = 0; i < ndim; i++) {
    TAxis *ax = h->GetAxis(i);
    nbins[i] = (i == etaAxis) ? nAbsEta : ax->GetNbins();
    xmin[i] = (i == etaAxis) ? 0.0 : ax->GetXmin();
    xmax[i] = ax->GetXmax();
  }

  TString name = newName.IsNull() ? TString(h->GetName()) + "_abseta" : newName;
  THnSparse *hfold = new THnSparseD(name, h->GetTitle(), ndim, nbins.data(),
                                    xmin.data(), xmax.data());
  hfold->Sumw2();

  for (Int_t i = 0; i < ndim; i++) {
    TAxis *axOld = h->GetAxis(i);
    TAxis *axNew = hfold->GetAxis(i);
    const TArrayD *edges = axOld->GetXbins();
    const bool variable = edges && edges->GetSize() > 0;
    if (i == etaAxis) {
      axNew->SetTitle("|" + TString(axOld->GetTitle()) + "|");
      if (variable) {
        std::vector<Double_t> absEdges(nAbsEta + 1);
        for (Int_t e = 0; e <= nAbsEta; e++) {
          absEdges[e] = edges->At(nAbsEta + e);
        }
        axNew->Set(nAbsEta, absEdges.data());
      }
    } else {
      axNew->SetTitle(axOld->GetTitle());
      if (variable) {
        axNew->Set(axOld->GetNbins(), edges->GetArray());
      }
    }
  }

  std::vector<Int_t> coords(ndim), newCoords(ndim);
  for (Long64_t bin = 0; bin < h->GetNbins(); bin++) {
    const Double_t val = h->GetBinContent(bin, coords.data());
    const Double_t err = h->GetBinError(bin);
    const Int_t etaBin = coords[etaAxis];
    const Int_t absEtaBin =
        (etaBin <= nAbsEta) ? (nAbsEta - etaBin + 1) : (etaBin - nAbsEta);
    for (Int_t i = 0; i < ndim; i++) {
      newCoords[i] = (i == etaAxis) ? absEtaBin : coords[i];
    }
    const Double_t oldVal = hfold->GetBinContent(newCoords.data());
    const Double_t oldErr = hfold->GetBinError(newCoords.data());
    hfold->SetBinContent(newCoords.data(), oldVal + val);
    hfold->SetBinError(newCoords.data(),
                       TMath::Sqrt(oldErr * oldErr + err * err));
  }
  // SetBinContent doesn't count entries
  hfold->SetEntries(h->GetEntries());
  return hfold;
}

} // namespace nsbsw::histograms

#endif
