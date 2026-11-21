#ifndef NSBSW_IO_CHAIN_H
#define NSBSW_IO_CHAIN_H

// input files -> TChain

#include "TChain.h"
#include "TString.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace nsbsw::io {

// one .root, or a .txt list with one .root per line (# comments)
inline std::vector<TString> ReadInputFiles(const TString &input) {
  if (input.EndsWith(".root")) {
    return {input};
  }
  std::ifstream in(input.Data());
  if (!in) {
    throw std::runtime_error(Form("cannot open file list %s", input.Data()));
  }
  std::vector<TString> files;
  std::string line;
  while (std::getline(in, line)) {
    TString f = TString(line.c_str()).Strip(TString::kBoth);
    if (f.IsNull() || f.BeginsWith("#")) {
      continue;
    }
    files.push_back(f);
  }
  if (files.empty()) {
    throw std::runtime_error(Form("no files in %s", input.Data()));
  }
  return files;
}

// throws if the tree isn't in the first file
inline std::unique_ptr<TChain> OpenChain(const TString &treeName,
                                         const std::vector<TString> &files) {
  auto chain = std::make_unique<TChain>(treeName);
  for (const TString &f : files) {
    chain->Add(f);
  }
  if (files.empty() || chain->LoadTree(0) < 0) {
    throw std::runtime_error(
        Form("tree '%s' not found in %s", treeName.Data(),
             files.empty() ? "(no files)" : files.front().Data()));
  }
  return chain;
}

inline std::unique_ptr<TChain> OpenChain(const TString &treeName,
                                         const TString &input) {
  return OpenChain(treeName, ReadInputFiles(input));
}

} // namespace nsbsw::io

#endif
