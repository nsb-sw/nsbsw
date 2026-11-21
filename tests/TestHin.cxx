#include "nsbsw/hin/Binning.h"
#include "nsbsw/hin/Forest.h"

#include "Check.h"

#include <iostream>

using namespace nsbsw::hin;

int main() {
  try {
    CHECK(kJecEtaEdges.size() == 2 * kJecAbsEtaEdges.size() - 1);
    for (size_t i = 0; i < kJecAbsEtaEdges.size(); i++) {
      CHECK(kJecEtaEdges[kJecAbsEtaEdges.size() - 1 + i] == kJecAbsEtaEdges[i]);
      CHECK(kJecEtaEdges[kJecAbsEtaEdges.size() - 1 - i] ==
            -kJecAbsEtaEdges[i]);
    }
    CHECK(HiBinFromPercent(30) == 60);
    CHECK(PercentFromHiBin(199) == 99.5);
    CHECK(tree::kEvent == "hiEvtAnalyzer/HiTree");
    CHECK(kFiltersPbPb.size() == 3);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
