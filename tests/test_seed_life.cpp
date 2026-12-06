// A VIDA das seeds (4/12/2026). Autor: "verifique se todos os módulos estão
// funcionando" → a auditoria achou 32 % dos módulos de uma seed sem mudar o
// som; "melhore isso, em todas as saídas" e "explore o potencial dos
// módulos" → `seedPatch` reanima o que está mudo e poda o que não vive
// (`SeedLife.hpp`, `SeedLifeMap.hpp`).
//
// Este teste guarda duas coisas:
//  1. O MAPA medido confere com os módulos: cada tipo do catálogo tem a
//     mesma contagem de saídas, e as entradas do mapa são as do módulo. Se
//     um módulo ganhar ou perder porta, o teste pede uma nova medida
//     (`.local-build/manual-ferramentas/vida_modulos.py` + `gerar_vida.py`).
//  2. A RÉGUA: em 12 seeds, tirar os cabos de cada módulo usado e medir a
//     diferença na saída (16 s). Módulo "morto" = diferença abaixo de −60 dB.
//     A fração de mortos não pode passar do teto abaixo (era 32 % antes).

#include "core/SignalGraph.hpp"
#include "panel/ModuleCatalog.hpp"
#include "panel/PatchSeed.hpp"
#include "panel/SeedBalance.hpp"
#include "panel/SeedLifeMap.hpp"
#include "panel/SinkOut.hpp"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace rasgo::modular;

namespace {

int g_failures = 0;
void check(const bool c, const std::string& e) {
    if (!c) { std::fprintf(stderr, "CHECK FALHOU: %s\n", e.c_str()); ++g_failures; }
}

constexpr float kSr = 48000.0f;
constexpr std::size_t kB = 256;
constexpr double kSeconds = 16.0;
// teto da régua: a medida de 4/12/2026 com a VIDA deu 13,6 % (31 de 228) —
// o que sobra são modulações fracas ou lentas (o DAWN do SEASON, uma CV
// pequena num TIME) que 16 s não ouvem; sem a VIDA eram 32 %. Em 5/12, com a
// checagem de trás pra frente (a ligação tem de chegar ao som), 11,1 %
// (25 de 225): o teto desceu para 13 %.
constexpr double kMaxDeadFraction = 0.13;

std::unique_ptr<Signal> factory(const std::string& t) { return rasgo::panel::makeModule(t); }

struct Rack { SignalGraph g; std::size_t sink = 0; };

void build(Rack& r, std::uint64_t seed) {
    for (const auto& f : rasgo::panel::seedModuleCatalog())
        for (const char* t : f.types)
            if (auto n = rasgo::panel::makeModule(t)) r.g.add(std::move(n));
    r.sink = r.g.add(std::make_unique<rasgo::panel::SinkOut>());
    rasgo::panel::seedPatch(r.g, seed, 0, factory);
    r.g.prepare(kSr, 2, kB);
    r.g.setActiveOutput(r.sink);
    rasgo::panel::balanceSeedLevel(r.g, seed, kSr, kB);
}

std::vector<float> render(Rack& r) {
    r.g.prepare(kSr, 2, kB);
    r.g.setActiveOutput(r.sink);
    AudioBlock block(kSr, 2, kB);
    std::vector<float> out;
    const int blocks = static_cast<int>(kSeconds * kSr / kB);
    out.reserve(static_cast<std::size_t>(blocks) * kB);
    for (int b = 0; b < blocks; ++b) {
        r.g.process(block, r.sink, 0);
        for (std::size_t k = 0; k < kB; ++k) out.push_back(block.at(0, k));
    }
    return out;
}

void testMapMatchesModules() {
    int checked = 0;
    for (const auto& f : rasgo::panel::seedModuleCatalog())
        for (const char* t : f.types) {
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            const std::string ty = n->type();
            if (ty == "MIXER" || ty == "MASTER") continue;
            const auto* m = rasgo::panel::seedTypeMap(ty.c_str());
            check(m != nullptr, ty + ": fora do mapa de vida (medir de novo)");
            if (!m) continue;
            check(static_cast<std::size_t>(m->outputs) == n->outputCount(),
                  ty + ": número de saídas mudou (medir de novo)");
            std::size_t mapped = 0;
            for (const auto& in : m->in) if (in.input) ++mapped;
            check(mapped == n->inputCount(), ty + ": número de entradas mudou (medir de novo)");
            for (std::size_t i = 0; i < n->inputCount(); ++i)
                check(rasgo::panel::seedInMap(*m, n->inputDescriptor(i).name.c_str()) != nullptr,
                      ty + "." + n->inputDescriptor(i).name + ": entrada fora do mapa");
            ++checked;
        }
    std::printf("mapa de vida: %d tipos conferidos\n", checked);
}

void testDeadModulesRuler() {
    const std::uint64_t seeds[] = {9632931214563377924ULL, 14875948012763912839ULL,
                                   1490641462901976691ULL, 6565678274762527402ULL,
                                   14654204204460343769ULL, 11317375619208937653ULL,
                                   4187203762472019008ULL, 18118680613499085521ULL,
                                   4303935450909092226ULL, 8957428133109525748ULL,
                                   7ULL, 123456789ULL};
    int used = 0, dead = 0;
    for (const auto seed : seeds) {
        Rack full; build(full, seed);
        const std::vector<float> ref = render(full);
        std::vector<char> wired(full.g.nodeCount(), 0);
        for (std::size_t i = 0; i < full.g.cableCount(); ++i) {
            wired[full.g.cable(i).source().node] = 1;
            wired[full.g.cable(i).target().node] = 1;
        }
        for (std::size_t i = 0; i < full.g.parameterLinkCount(); ++i) {
            wired[full.g.parameterLink(i).sourceNode] = 1;
            wired[full.g.parameterLink(i).targetNode] = 1;
        }
        std::string mortos;
        for (std::size_t m = 0; m < full.g.nodeCount(); ++m) {
            const std::string t = full.g.node(m).type();
            if (!wired[m] || t == "MIXER" || t == "MASTER" || t == "OUT" || t == "NOTE-OUT") continue;
            Rack ab; build(ab, seed);
            for (std::size_t i = ab.g.cableCount(); i-- > 0;) {
                const auto s = ab.g.cable(i).source(), d = ab.g.cable(i).target();
                if (s.node == m || d.node == m) ab.g.disconnect(d.node, d.port);
            }
            ab.g.disconnectParameterLinks(m);
            ab.g.disconnectParameterLinksFrom(m);
            const std::vector<float> v = render(ab);
            double e = 0.0;
            for (std::size_t k = 0; k < ref.size() && k < v.size(); ++k)
                e += (double)(ref[k] - v[k]) * (ref[k] - v[k]);
            const double db = 20.0 * std::log10(std::sqrt(e / std::max<std::size_t>(1, ref.size())) + 1e-12);
            ++used;
            if (db < -60.0) { ++dead; mortos += " " + t; }
        }
        std::printf("seed %llu: mortos:%s\n", static_cast<unsigned long long>(seed),
                    mortos.empty() ? " nenhum" : mortos.c_str());
    }
    const double frac = used ? static_cast<double>(dead) / used : 0.0;
    std::printf("régua da vida: %d de %d módulos sem mudar o som (%.1f %%; teto %.0f %%)\n",
                dead, used, 100.0 * frac, 100.0 * kMaxDeadFraction);
    check(frac <= kMaxDeadFraction, "fração de módulos mortos acima do teto");
}

}  // namespace

int main() {
    testMapMatchesModules();
    testDeadModulesRuler();
    if (g_failures) { std::fprintf(stderr, "%d falha(s)\n", g_failures); return 1; }
    std::puts("TUDO OK");
    return 0;
}
