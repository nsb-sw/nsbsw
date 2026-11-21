#ifndef NSBSW_HIN_FOREST_H
#define NSBSW_HIN_FOREST_H

// HiForest tree paths, filter names and known differences between forest
// versions

#include "TString.h"

#include <vector>

namespace nsbsw::hin {

namespace tree {
// vz, hiBin, hiHF, run, lumi, evt; MC: weight, pthat
inline const TString kEvent = "hiEvtAnalyzer/HiTree";
// event filter bits
inline const TString kSkim = "skimanalysis/HltTree";
// HLT bits
inline const TString kHlt = "hltanalysis/HltTree";
// photons / electrons / muons
inline const TString kGgHi = "ggHiNtuplizer/EventTree";
// constituent-subtracted R = 0.4 PF jets, PbPb
inline const TString kJetsPbPb = "akCs4PFJetAnalyzer/t";
// R = 0.4 PF jets, pp
inline const TString kJetsPP = "ak4PFJetAnalyzer/t";
} // namespace tree

// PbPb event selection filters (skim tree branches)
inline const std::vector<TString> kFiltersPbPb = {"pprimaryVertexFilter",
                                                  "pclusterCompatibilityFilter",
                                                  "pphfCoincFilter2Th4"};

// pp event selection filter
inline const std::vector<TString> kFiltersPP = {"pprimaryVertexFilter"};

// Known forest differences:
// - CMSSW_13_2 forests name matched-jet branches mjt* (later: matched*).
// - CMSSW_13_2 skim trees have only 4 filters; kFiltersPbPb are in all of
//   them.
// - Stock forests fill refparton_flavor with -999; use kFlavorBranch.
// - hiBin comes from the GlobalTag's centrality table, so it isn't comparable
//   between forests made with different GTs; recompute from hiHF.
// - Stock forest jets: raw pT > 15 GeV, |eta| < ~4.6.
inline const TString kFlavorBranch = "refparton_flavorForB";

} // namespace nsbsw::hin

#endif
