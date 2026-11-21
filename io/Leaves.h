#ifndef NSBSW_IO_LEAVES_H
#define NSBSW_IO_LEAVES_H

// branch checks before reading; TTreeReader only notices a bad branch at the
// first entry, from JetHealth ForestTrees.cxx

#include "TLeaf.h"
#include "TString.h"
#include "TTree.h"

#include <stdexcept>

namespace nsbsw::io {

inline bool HasLeaf(TTree *t, const TString &name) {
  return t->GetLeaf(name) != nullptr;
}

// throws when missing or not of type (ROOT type name: "Float_t", "Int_t", ...)
inline void RequireLeaf(TTree *t, const TString &name, const TString &type) {
  TLeaf *l = t->GetLeaf(name);
  if (!l) {
    throw std::runtime_error(
        Form("branch '%s' not found in tree '%s'", name.Data(), t->GetName()));
  }
  if (type != l->GetTypeName()) {
    throw std::runtime_error(Form("branch '%s' in tree '%s' is %s, expected %s",
                                  name.Data(), t->GetName(), l->GetTypeName(),
                                  type.Data()));
  }
}

} // namespace nsbsw::io

#endif
