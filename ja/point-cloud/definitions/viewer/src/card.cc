#include "card.hh"

#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {
struct ChunkHeader {
  uint32_t reset, count;
};
static_assert(sizeof(ChunkHeader) == 8 && std::endian::native == std::endian::little);
constexpr size_t kPointBytes = 16;  // Three float32 coordinates and one RGBA word.
constexpr size_t kPayload = ((1u << 20) - sizeof(ChunkHeader)) / kPointBytes * kPointBytes;
}

auto run(const Card::Inputs& input) -> Card::Output {
  const auto* ref = input.get<const tsugumi::Artifact*>("points");
  std::unique_ptr<card::Artifact> artifact(ref->UnPack());
  std::ifstream file(artifact->open() / "points.bin", std::ios::binary);
  if (!file) throw std::runtime_error("Cannot open points.bin");

  const auto view = card::display::view_open("points", TSUGUMI_VIEW_WINDOW, 0, 960, 720);
  std::vector<uint8_t> bytes(sizeof(ChunkHeader) + kPayload);
  bool first = true;
  for (;;) {
    file.read(reinterpret_cast<char*>(bytes.data() + sizeof(ChunkHeader)), kPayload);
    const size_t size = static_cast<size_t>(file.gcount());
    if (file.bad() || (file.fail() && !file.eof()) || size % kPointBytes != 0)
      throw std::runtime_error("Invalid point cloud payload");
    if (size == 0) break;
    const ChunkHeader header{first ? 1u : 0u, static_cast<uint32_t>(size / kPointBytes)};
    std::memcpy(bytes.data(), &header, sizeof(header));
    if (card::display::send_raw(view.session, {bytes.data(), sizeof(header) + size}) != 0)
      throw std::runtime_error("Could not send the point cloud");
    first = false;
  }
  return {};
}
