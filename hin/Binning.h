#ifndef NSBSW_HIN_BINNING_H
#define NSBSW_HIN_BINNING_H

// standard CMS / HIN bin edges

#include "Rtypes.h"

#include <vector>

namespace nsbsw::hin {

// JEC |eta| binning (JME L2Residual)
inline const std::vector<Double_t> kJecAbsEtaEdges = {
    0,     0.261, 0.522, 0.783, 1.044, 1.305, 1.479, 1.653, 1.930, 2.172,
    2.322, 2.500, 2.650, 2.853, 2.964, 3.139, 3.489, 3.839, 5.191};

// JEC eta binning, both signs
inline const std::vector<Double_t> kJecEtaEdges = {
    -5.191, -3.839, -3.489, -3.139, -2.964, -2.853, -2.650, -2.500,
    -2.322, -2.172, -1.930, -1.653, -1.479, -1.305, -1.044, -0.783,
    -0.522, -0.261, 0,      0.261,  0.522,  0.783,  1.044,  1.305,
    1.479,  1.653,  1.930,  2.172,  2.322,  2.500,  2.650,  2.853,
    2.964,  3.139,  3.489,  3.839,  5.191};

// detector regions: barrel, endcap, transition, HF
inline const std::vector<Double_t> kDetectorAbsEtaEdges = {0.0, 1.305, 2.5,
                                                           2.964, 5.191};

// centrality classes in percent, as jet analyses use them
inline const std::vector<Double_t> kCentPercentEdges = {0, 10, 30, 50, 70, 90};

// hiBin is 0-199, 0.5% each, 0 = most central
constexpr Int_t kNHiBins = 200;

inline Int_t HiBinFromPercent(Double_t percent) { return (Int_t)(2 * percent); }

inline Double_t PercentFromHiBin(Int_t hiBin) { return 0.5 * hiBin; }

} // namespace nsbsw::hin

#endif
