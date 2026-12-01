#include <cstdio>
#include <vector>
#include <map>
#include "geb/serial.hpp"
#include "geb/world.hpp"
using namespace oee::geb;
int main(int, char** argv) {
  std::FILE* f = std::fopen(argv[1], "rb"); std::vector<unsigned char> b; unsigned char buf[65536]; size_t n;
  while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) b.insert(b.end(), buf, buf + n); std::fclose(f);
  b.resize(b.size() - 8); Reader r(b.data(), b.size()); r.get<std::uint64_t>(); r.get_str(); auto w = World::load(r);
  long ones = 0, bits = 0; std::map<std::vector<signed char>, int> cnt;
  for (int c = 0; c < w->world_size(); ++c) if (auto o = w->at(c)) { for (auto g : o->genotype()) { ones += g; ++bits; } cnt[o->genotype()]++; }
  std::printf("fraction of 1 bits %.4f, distinct genomes %zu\n", double(ones) / bits, cnt.size());
}
