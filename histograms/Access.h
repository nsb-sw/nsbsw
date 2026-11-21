#ifndef NSBSW_HISTOGRAMS_ACCESS_H
#define NSBSW_HISTOGRAMS_ACCESS_H

// reading and writing objects, from HIN-L2Residuals-JER
// include/plotting/Utilities.h and include/Utilities.h

#include "TDirectory.h"
#include "TH1.h"
#include "TString.h"

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace nsbsw::histograms {

inline bool Has(TDirectory *dir, const TString &name) {
  return dir && dir->Get(name);
}

// clone of dir/name owned by the caller (detached from the file), or nullptr
template <typename T> T *GetClone(TDirectory *dir, const TString &name) {
  if (!dir) {
    return nullptr;
  }
  T *src = dynamic_cast<T *>(dir->Get(name));
  if (!src) {
    return nullptr;
  }
  T *obj = (T *)src->Clone(name + "_c");
  if constexpr (std::is_base_of_v<TH1, T>) {
    obj->SetDirectory(nullptr);
  }
  return obj;
}

// first of names that exists
template <typename T>
T *GetCloneAny(TDirectory *dir, const std::vector<TString> &names) {
  for (const auto &name : names) {
    if (T *obj = GetClone<T>(dir, name)) {
      return obj;
    }
  }
  return nullptr;
}

// GetClone that throws when missing
template <typename T>
std::unique_ptr<T> Require(TDirectory *dir, const TString &name) {
  T *obj = GetClone<T>(dir, name);
  if (!obj) {
    throw std::runtime_error(Form("%s not found in %s", name.Data(),
                                  dir ? dir->GetName() : "(null)"));
  }
  obj->SetName(name);
  return std::unique_ptr<T>(obj);
}

template <typename T> void WriteAll(T *h) {
  if (h) {
    h->Write();
  }
}

template <typename T> void WriteAll(const std::vector<T> &v) {
  for (const auto &entry : v) {
    WriteAll(entry);
  }
}

} // namespace nsbsw::histograms

#endif
