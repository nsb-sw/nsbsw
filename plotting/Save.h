#ifndef NSBSW_PLOTTING_SAVE_H
#define NSBSW_PLOTTING_SAVE_H

// output directories and saving, from HIN-L2Residuals-JER
// include/plotting/Utilities.h

#include "TCanvas.h"
#include "TDatime.h"
#include "TString.h"
#include "TSystem.h"

#include <stdexcept>
#include <vector>

namespace nsbsw::plotting {

// mkdir -p, throws if it can't
inline TString MakeDir(const TString &dir) {
  if (gSystem->AccessPathName(dir) && gSystem->mkdir(dir, true) < 0) {
    throw std::runtime_error(Form("cannot create %s", dir.Data()));
  }
  return dir;
}

// <prefix>_YYYY-MM-DD_hh-mm-ss
inline TString MakeTimestampDir(const TString &prefix = "plots") {
  TDatime now;
  return MakeDir(Form("%s_%04d-%02d-%02d_%02d-%02d-%02d", prefix.Data(),
                      now.GetYear(), now.GetMonth(), now.GetDay(),
                      now.GetHour(), now.GetMinute(), now.GetSecond()));
}

// dir/base.<ext> for each ext, dir made as needed
inline void SavePlot(TCanvas *c, const TString &dir, const TString &base,
                     const std::vector<TString> &exts = {"png"}) {
  MakeDir(dir);
  for (const auto &ext : exts) {
    c->SaveAs(Form("%s/%s.%s", dir.Data(), base.Data(), ext.Data()));
  }
}

} // namespace nsbsw::plotting

#endif
