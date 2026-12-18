#pragma once
#include <atomic>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace ac {
inline constexpr const char *Version = "1.5.0";
inline constexpr const char *Author = "SunjooAn";
inline constexpr const char *FilterId = "sunjoo_auto_chroma";
struct Frame {
    uint32_t width = 0, height = 0;
    uint64_t timestamp = 0;
    std::vector<uint8_t> rgba;
    bool valid() const { return width && height && rgba.size() == size_t(width) * height * 4; }
};
struct Roi { int top = 0, bottom = 0, left = 0, right = 0; };
struct Rect { double x = 0, y = 0, width = 0, height = 0; };
enum class AnalysisMode { Auto, Plate };
inline constexpr int captureCount(uint32_t width, uint32_t height, AnalysisMode mode)
{
    if (!width || !height) return 0;
    const auto capacity = (512ULL * 1024 * 1024 / 4) / width / height;
    if (mode == AnalysisMode::Auto) return capacity >= 5 ? 5 : 0;
    return capacity < 10 ? 0 : capacity >= 30 ? 30 : int(capacity);
}
static_assert(captureCount(1920,1080,AnalysisMode::Plate)==30);
static_assert(captureCount(3840,2160,AnalysisMode::Plate)==16);
static_assert(captureCount(7680,4320,AnalysisMode::Plate)==0);
struct AnalysisResult {
    bool success = false, cancelled = false;
    std::string message, method;
    std::map<std::string, double> numbers;
    std::map<std::string, std::string> strings;
    Frame plate;
};
struct Preview {
    Frame original, processed;
    std::string error;
    uint64_t revision = 0;
    std::string appliedRequest;
};
using CancelFlag = std::shared_ptr<std::atomic_bool>;
}
