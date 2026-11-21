#include "nsbsw/io/Chain.h"
#include "nsbsw/io/Leaves.h"
#include "nsbsw/io/ProgressBar.h"

#include "Check.h"

#include "TFile.h"
#include "TTree.h"

#include <cstdio>
#include <iostream>

using namespace nsbsw::io;

int main() {
  const char *input = "test_io_input.root";
  const char *list = "test_io_input.txt";
  try {
    {
      TFile f(input, "recreate");
      TTree t("Events", "Events");
      float vz = 0;
      t.Branch("vz", &vz, "vz/F");
      for (int i = 0; i < 5; i++) {
        t.Fill();
      }
      t.Write();
    }
    {
      FILE *f = std::fopen(list, "w");
      std::fprintf(f, "# comment\n%s\n\n  %s  \n", input, input);
      std::fclose(f);
    }

    CHECK(ReadInputFiles(input).size() == 1);
    CHECK(ReadInputFiles(list).size() == 2);
    auto chain = OpenChain("Events", list);
    CHECK(chain->GetEntries() == 10);

    CHECK(HasLeaf(chain.get(), "vz") && !HasLeaf(chain.get(), "hiBin"));
    RequireLeaf(chain.get(), "vz", "Float_t");
    bool threw = false;
    try {
      RequireLeaf(chain.get(), "vz", "Int_t");
    } catch (const std::exception &) {
      threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
      OpenChain("NoSuchTree", input);
    } catch (const std::exception &) {
      threw = true;
    }
    CHECK(threw);

    ProgressBar pb("events", 100000);
    for (int i = 0; i < 100000; i++) {
      pb.Update();
    }
    pb.Finish();
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  std::remove(input);
  std::remove(list);
  return 0;
}
