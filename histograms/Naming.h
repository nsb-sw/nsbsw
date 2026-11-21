#ifndef NSBSW_HISTOGRAMS_NAMING_H
#define NSBSW_HISTOGRAMS_NAMING_H

// object-name keys, from HIN-L2Residuals-JER include/Naming.h

#include "TString.h"

#include <cmath>
#include <vector>

namespace nsbsw::histograms {

inline TString CleanKey(const TString &s) {
  return s.BeginsWith("_") ? TString(s(1, s.Length() - 1)) : s;
}

// -1.305 -> m1p305, 2.5 -> 2p5, 30 -> 30p0
inline TString EdgeKey(double x) {
  TString s = Form("%.3f", std::abs(x));
  while (s.EndsWith("0")) {
    s.Chop();
  }
  if (s.EndsWith(".")) {
    s += "0";
  }
  s.ReplaceAll(".", "p");
  return x < 0.0 ? "m" + s : s;
}

// RangeKey("eta", 0, 1.3) -> eta_0p0_1p3
inline TString RangeKey(const TString &prefix, double lo, double hi) {
  return Form("%s_%s_%s", prefix.Data(), EdgeKey(lo).Data(),
              EdgeKey(hi).Data());
}

// non-empty parts joined
inline TString Join(const std::vector<TString> &parts,
                    const TString &sep = "_") {
  TString out;
  for (const auto &part : parts) {
    if (part.IsNull()) {
      continue;
    }
    if (!out.IsNull()) {
      out += sep;
    }
    out += part;
  }
  return out;
}

} // namespace nsbsw::histograms

#endif
