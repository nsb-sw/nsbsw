#ifndef NSBSW_FITTING_CRYSTALBALL_H
#define NSBSW_FITTING_CRYSTALBALL_H

// double-sided Crystal Ball: Gaussian core, independent power-law tails,
// JetMETAnalysis jet_response_fitter_x.cc fnc_dscb (via HIN-L2Residuals-JER)

#include "TF1.h"
#include "TMath.h"
#include "TString.h"

namespace nsbsw::fitting {

// [0] N, [1] mu, [2] sigma, [3] a1, [4] p1 (low tail), [5] a2, [6] p2 (high)
inline double DoubleSidedCB(double *xx, double *pp) {
  const double x = xx[0];
  const double N = pp[0], mu = pp[1], sig = pp[2];
  const double a1 = pp[3], p1 = pp[4], a2 = pp[5], p2 = pp[6];

  const double u = (x - mu) / sig;
  const double A1 =
      TMath::Power(p1 / TMath::Abs(a1), p1) * TMath::Exp(-a1 * a1 / 2);
  const double A2 =
      TMath::Power(p2 / TMath::Abs(a2), p2) * TMath::Exp(-a2 * a2 / 2);
  const double B1 = p1 / TMath::Abs(a1) - TMath::Abs(a1);
  const double B2 = p2 / TMath::Abs(a2) - TMath::Abs(a2);

  if (u < -a1) {
    return N * A1 * TMath::Power(B1 - u, -p1);
  }
  if (u < a2) {
    return N * TMath::Exp(-u * u / 2);
  }
  return N * A2 * TMath::Power(B2 + u, -p2);
}

// TF1 over [lo, hi] with named parameters, unseeded
inline TF1 *MakeDoubleSidedCB(const TString &name, double lo, double hi) {
  TF1 *f = new TF1(name, DoubleSidedCB, lo, hi, 7);
  f->SetParNames("N", "#mu", "#sigma", "a_{1}", "p_{1}", "a_{2}", "p_{2}");
  return f;
}

} // namespace nsbsw::fitting

#endif
