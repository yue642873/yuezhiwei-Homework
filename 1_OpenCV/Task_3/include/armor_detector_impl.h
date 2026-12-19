#pragma once

#include <opencv2/core.hpp>
#include <vector>

#if defined(_WIN32)
#  if defined(ARMOR_DETECTOR_IMPL_BUILD)
#    define ARMOR_DETECTOR_IMPL_API __declspec(dllexport)
#  else
#    define ARMOR_DETECTOR_IMPL_API __declspec(dllimport)
#  endif
#else
#  define ARMOR_DETECTOR_IMPL_API __attribute__((visibility("default")))
#endif

// Detect both red and blue armor plates in a BGR image.
// Each returned plate contains exactly four integer points in this order:
// left-top, left-bottom, right-bottom, right-top.
// Returns an empty vector when no armor plate is detected.
ARMOR_DETECTOR_IMPL_API
std::vector<std::vector<cv::Point2i>> Detect(const cv::Mat& bgr);
