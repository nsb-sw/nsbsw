#ifndef NSBSW_IO_PROGRESSBAR_H
#define NSBSW_IO_PROGRESSBAR_H

// terminal progress bar, from HIN-L2Residuals-JER include/ProgressBar.h
//
// ProgressBar pb("events", n);
// while (reader.Next()) { ...; pb.Update(); }
// pb.Finish();
//
// Redraws at most once per percent or second, so it's cheap per event. When
// stdout isn't a terminal (condor logs) it prints one plain line per 10%.

#include "Rtypes.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>
#include <vector>

namespace nsbsw::io {

// terminal width, less one column (writing the last one makes \r walk the
// bar down the screen)
inline int TerminalWidth(int fallback = 80) {
  struct winsize w;
  int cols = fallback;
  if (isatty(STDOUT_FILENO) && ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 &&
      w.ws_col > 0) {
    cols = w.ws_col;
  }
  return cols - 1;
}

class ProgressBar {
public:
  enum Color {
    kBlack = 0,
    kGreen,
    kBlue,
    kRed,
    kPink,
    kPurple,
    kOrange,
    kYellow,
    kCyan,
    kWhite,
    kRandom
  };

  ProgressBar(const std::string &label, Long64_t total, Color color = kRandom)
      : label_(label), total_(total), color_(color), startTime_(time(nullptr)),
        tty_(isatty(STDOUT_FILENO)) {
    if (color_ == kRandom) {
      color_ = NextColor();
    }
  }

  void Update(Long64_t n = 1) {
    current_ += n;
    const int pct = Percent();
    const time_t now = time(nullptr);
    if (pct != lastPct_ || now != lastDraw_) {
      Draw(now);
    }
  }

  void Finish() {
    current_ = total_;
    Draw(time(nullptr));
    printf(tty_ ? "\n\n" : "");
    fflush(stdout);
  }

private:
  std::string label_;
  Long64_t total_;
  Long64_t current_ = 0;
  Color color_;
  time_t startTime_;
  bool tty_;
  int lastPct_ = -1;
  int lastLogDecile_ = -1;
  time_t lastDraw_ = 0;

  // rate over the last ~5% of total, not since the start
  std::vector<Long64_t> histCur_;
  std::vector<time_t> histTime_;
  std::string rateStr_;
  std::string etaStr_;

  static constexpr int kMinBarWidth = 10;

  // shuffled deck so consecutive bars differ
  static Color NextColor() {
    static const Color all[] = {kGreen,  kBlue,   kRed,  kPink, kPurple,
                                kOrange, kYellow, kCyan, kWhite};
    static const int N = (int)(sizeof(all) / sizeof(all[0]));
    static bool seeded = false;
    static Color last = kRandom;
    static Color deck[N];
    static int remaining = 0;
    if (!seeded) {
      srand((unsigned int)(time(nullptr) ^ (unsigned int)getpid()));
      seeded = true;
    }
    if (remaining == 0) {
      for (int i = 0; i < N; i++) {
        deck[i] = all[i];
      }
      for (int i = N - 1; i > 0; i--) {
        const int j = rand() % (i + 1);
        const Color t = deck[i];
        deck[i] = deck[j];
        deck[j] = t;
      }
      if (deck[0] == last) {
        const Color t = deck[0];
        deck[0] = deck[1];
        deck[1] = t;
      }
      remaining = N;
    }
    last = deck[N - remaining--];
    return last;
  }

  int Percent() const {
    if (total_ <= 0 || current_ >= total_) {
      return 100;
    }
    return (int)(current_ * 100 / total_);
  }

  const char *AnsiColor() const {
    switch (color_) {
    case kGreen:
      return "\033[32m";
    case kBlue:
      return "\033[34m";
    case kRed:
      return "\033[31m";
    case kPink:
      return "\033[35m";
    case kPurple:
      return "\033[95m";
    case kOrange:
      return "\033[33m";
    case kYellow:
      return "\033[93m";
    case kCyan:
      return "\033[96m";
    case kWhite:
      return "\033[97m";
    default:
      return "\033[30m";
    }
  }

  static std::string Clock(long s) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%02ld:%02ld", s / 60, s % 60);
    return buf;
  }

  void UpdateRate(time_t now) {
    histCur_.push_back(current_);
    histTime_.push_back(now);
    Long64_t window = total_ * 5 / 100;
    if (window < 1) {
      window = 1;
    }
    while (histCur_.size() > 1 && histCur_.front() < current_ - window) {
      histCur_.erase(histCur_.begin());
      histTime_.erase(histTime_.begin());
    }
    const long winElapsed = (long)(now - histTime_.front());
    const Long64_t winDelta = current_ - histCur_.front();
    const long elapsed = (long)(now - startTime_);
    if (winElapsed >= 1 && winDelta > 0) {
      char buf[24];
      snprintf(buf, sizeof(buf), "  %.1f/s", (double)winDelta / winElapsed);
      rateStr_ = buf;
    }
    if (current_ >= total_) {
      etaStr_ = "  " + Clock(elapsed);
    } else if (Percent() >= 5 && elapsed >= 1) {
      const long eta = (winElapsed >= 1 && winDelta > 0)
                           ? (long)(winElapsed * (total_ - current_) / winDelta)
                           : (long)(elapsed * (total_ - current_) / current_);
      etaStr_ = "  " + Clock(eta) + " ETA";
    } else {
      etaStr_ = "  --:-- ETA";
    }
  }

  void Draw(time_t now) {
    const int pct = Percent();
    lastPct_ = pct;
    lastDraw_ = now;
    UpdateRate(now);

    char count[48];
    snprintf(count, sizeof(count), "%lld/%lld", (long long)current_,
             (long long)total_);

    if (!tty_) {
      const int decile = pct / 10;
      if (decile != lastLogDecile_) {
        lastLogDecile_ = decile;
        printf("  %s  %s  %3d%%%s%s\n", label_.c_str(), count, pct,
               rateStr_.c_str(), etaStr_.c_str());
        fflush(stdout);
      }
      return;
    }

    // drop rate, then time, then label as the terminal narrows
    const char *useLabel = label_.c_str();
    const char *useRate = rateStr_.c_str();
    const char *useTime = etaStr_.c_str();
    const int termWidth = TerminalWidth();
    int barWidth = 0;
    for (int stage = 0; stage < 4; stage++) {
      if (stage == 1) {
        useRate = "";
      }
      if (stage == 2) {
        useTime = "";
      }
      if (stage == 3) {
        useLabel = "";
      }
      const int overhead = 2 + (int)strlen(useLabel) + 2 + 1 + 1 + 2 +
                           (int)strlen(count) + 2 + 4 + (int)strlen(useRate) +
                           (int)strlen(useTime) + 1;
      barWidth = termWidth - overhead;
      if (barWidth >= kMinBarWidth) {
        break;
      }
    }
    if (barWidth < kMinBarWidth) {
      printf("\r  %s  %3d%%%s%s\033[K", count, pct, useRate, useTime);
      fflush(stdout);
      return;
    }

    const int filled = (total_ <= 0 || current_ >= total_)
                           ? barWidth
                           : (int)(current_ * barWidth / total_);
    std::string bar, gap;
    for (int i = 0; i < filled; i++) {
      bar += "\xe2\x96\x88";
    }
    for (int i = filled; i < barWidth; i++) {
      gap += "\xe2\x96\x91";
    }
    printf("\r  %s  [%s%s\033[90m%s\033[0m]  %s  %3d%%%s%s\033[K", useLabel,
           AnsiColor(), bar.c_str(), gap.c_str(), count, pct, useRate, useTime);
    fflush(stdout);
  }
};

} // namespace nsbsw::io

#endif
