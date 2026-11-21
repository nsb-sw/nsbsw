#include "nsbsw/histograms/Access.h"
#include "nsbsw/histograms/Binning.h"
#include "nsbsw/histograms/Naming.h"
#include "nsbsw/histograms/Operations.h"
#include "nsbsw/histograms/Sparse.h"

#include "Check.h"

#include "TFile.h"
#include "TH1D.h"
#include "THnSparse.h"

#include <cmath>
#include <cstdio>
#include <iostream>
#include <memory>

using namespace nsbsw::histograms;

int main() {
  try {
    // book (pt, eta) with variable eta bins, fill, project in a range
    const std::vector<Double_t> eta = {-2, -1, 0, 1, 2};
    std::unique_ptr<THnSparseD> hs(MakeTHnSparse(
        "hs", "", {{10, 0, 100, "p_{T}"}, AxisBinsFromEdges(eta, "#eta")}));
    SetVariableBins(hs.get(), 1, eta);
    CHECK(hs->GetAxis(0)->GetTitle() == TString("p_{T}"));
    CHECK(hs->GetCalculateErrors());
    for (double e : {-1.5, -0.5, 0.5, 1.5}) {
      const double x[2] = {25, e};
      hs->Fill(x, 2.0);
    }
    std::unique_ptr<TH1D> pt(Project1D(hs.get(), 0, {{1, 0, 2}}, "_pos"));
    CHECK(pt->Integral() == 4.0);
    CHECK(TString(pt->GetName()).EndsWith("_pos"));
    CHECK(hs->GetAxis(1)->GetFirst() == 1); // range reset

    // fold: -1.5 and 1.5 land in |eta| bin 2, -0.5 and 0.5 in bin 1
    std::unique_ptr<THnSparse> folded(FoldEtaAxis(hs.get(), 1));
    CHECK(folded->GetAxis(1)->GetNbins() == 2);
    const Int_t c1[2] = {3, 1}, c2[2] = {3, 2};
    CHECK(folded->GetBinContent(c1) == 4.0);
    CHECK(folded->GetBinContent(c2) == 4.0);

    // ratio, reflect, effective entries
    TH1D a("a", "", 2, 0, 2), b("b", "", 2, 0, 2);
    a.SetBinContent(1, 4);
    b.SetBinContent(1, 2);
    std::unique_ptr<TH1D> r(RatioH(&a, &b, "r"));
    CHECK(r->GetBinContent(1) == 2 && r->GetBinContent(2) == 0);
    std::unique_ptr<TH1D> full(Reflect(&a, {-2, -1, 0, 1, 2}, "full"));
    CHECK(full->GetBinContent(2) == 4 && full->GetBinContent(3) == 4);
    TH1D w("w", "", 1, 0, 1);
    w.Sumw2();
    for (int i = 0; i < 100; i++) {
      w.Fill(0.5, i % 2 ? 1.0 : 3.0);
    }
    CHECK(std::fabs(EffEntries(&w) - 80.0) < 1e-6);

    // names
    CHECK(EdgeKey(-1.305) == "m1p305");
    CHECK(EdgeKey(30) == "30p0");
    CHECK(RangeKey("eta", 0, 1.3) == "eta_0p0_1p3");
    CHECK(Join({"h", "", "pt"}) == "h_pt");
    CHECK(RangeBins({0, 10, 30}).size() == 2);

    // write and read back
    const char *path = "test_histograms.root";
    {
      TFile f(path, "recreate");
      WriteAll(hs.get());
      a.Write();
    }
    {
      TFile f(path, "read");
      CHECK(Has(&f, "hs") && !Has(&f, "nope"));
      std::unique_ptr<TH1D> back(GetClone<TH1D>(&f, "a"));
      CHECK(back && back->GetDirectory() == nullptr);
      CHECK(GetCloneAny<TH1D>(&f, {"nope", "a"}) != nullptr);
      auto hsBack = Require<THnSparseD>(&f, "hs");
      CHECK(hsBack->GetEntries() == 4);
      bool threw = false;
      try {
        Require<TH1D>(&f, "nope");
      } catch (const std::exception &) {
        threw = true;
      }
      CHECK(threw);
    }
    std::remove(path);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
