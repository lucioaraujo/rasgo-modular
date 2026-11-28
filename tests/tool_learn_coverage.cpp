// Cobertura de tradução do LEARN, por família.
//
// Existe porque a tradução dos 803 verbetes de widget é feita por lotes, e
// sem um medidor o progresso fica invisível — e trabalho invisível é
// trabalho que se abandona pela metade sem ninguém notar.
//
// Mede o que IMPORTA: um verbete só conta como traduzido se TODOS os
// campos preenchidos no português também estiverem preenchidos no outro
// idioma. Contar por campo mostraria 80% quando metade das caixas ainda
// apareceria bilíngue.
#include "core/SignalGraph.hpp"
#include "panel/LearnCatalog.hpp"
#include "panel/ModuleCatalog.hpp"

#include <cstdio>
#include <map>
#include <string>
#include <vector>

using namespace rasgo::modular;
using rasgo::panel::Lang;

namespace {

struct Conta { long total = 0, feitos = 0, carFaltando = 0; };

bool traduzido(const char* tipo, const std::string& bind, Lang l) {
    const auto* pt = rasgo::panel::lookupLearn(tipo, bind, Lang::pt);
    const auto* x  = rasgo::panel::lookupLearn(tipo, bind, l);
    if (pt == nullptr || x == nullptr) return false;
    if (x == pt) return false;                       // caiu no português
    // todo campo preenchido no pt tem de estar preenchido aqui
    if (!pt->quick.empty()      && x->quick.empty())      return false;
    if (!pt->understand.empty() && x->understand.empty()) return false;
    if (!pt->explore.empty()    && x->explore.empty())    return false;
    return true;
}


// Escapa uma string para JSON. Só o necessário: aspas, contrabarra e os
// controles. UTF-8 passa cru — o arquivo é lido por `json.load` em modo
// UTF-8 e o acento não precisa de \u.
std::string json(const std::string& s) {
    std::string o = "\"";
    for (const unsigned char c : s) {
        if (c == '"' || c == '\\') { o += '\\'; o += (char)c; }
        else if (c == '\n') o += "\\n";
        else if (c < 0x20) { char b[8]; std::snprintf(b, sizeof b, "\\u%04x", c); o += b; }
        else o += (char)c;
    }
    return o + "\"";
}

// Despeja o PORTUGUÊS de uma família como JSON, para servir de base ao
// lote de tradução. Existe porque os `bind` e a ordem vêm do código, não
// da minha lembrança: um bind digitado errado no JSON entra como verbete
// órfão, nunca é consultado, e o medidor continua mostrando 0% sem dizer
// por quê.
// Despeja os verbetes de MÓDULO nos quatro idiomas, agrupados por família,
// como JSON — a fonte de dados das páginas de guia do site.
//
// O site NÃO deve ter uma segunda cópia desses textos escrita à mão: eles
// já existem no catálogo, traduzidos e testados, e duas cópias divergem na
// primeira correção. O gerador do site lê este despejo.
void despejarModulos() {
    const char* nomes[4] = {"pt", "en", "fr", "es"};
    const Lang langs[4] = {Lang::pt, Lang::en, Lang::fr, Lang::es};
    std::printf("[\n");
    bool primeiraFam = true;
    for (const auto& grp : rasgo::panel::moduleCatalog()) {
        if (!primeiraFam) std::printf(",\n");
        primeiraFam = false;
        std::printf(" {\"familia\": %s, \"modulos\": [\n", json(grp.family).c_str());
        bool primeiro = true;
        for (const char* t : grp.types) {
            // só o que existe de verdade: um tipo sem módulo construível
            // não deve aparecer numa página pública
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            if (!primeiro) std::printf(",\n");
            primeiro = false;
            std::printf("  {\"tipo\": %s", json(t).c_str());
            for (int i = 0; i < 4; ++i) {
                const auto* e = rasgo::panel::lookupLearnModule(t, langs[i]);
                std::printf(", %s: ", json(nomes[i]).c_str());
                if (e == nullptr) { std::printf("null"); continue; }
                std::printf("[%s, %s, %s]", json(e->quick).c_str(),
                            json(e->understand).c_str(),
                            json(e->explore).c_str());
            }
            // os DADOS TÉCNICOS (28/11/2026, pedido do autor: "dados técnicos de
            // cada módulo (voltagem, etc, como são feitos nos sites de módulos
            // analógicos)"): largura, portas e controles, lidos do próprio motor
            const auto rotulo = [&](const std::string& bind) {
                for (const auto& w : n->panel().widgets)
                    if (w.bind == bind) return w.label;
                return std::string();
            };
            std::printf(", \"tec\": {\"hp\": %d, \"ent\": [", n->panel().hp);
            for (std::size_t i = 0; i < n->inputCount(); ++i) {
                const auto& pd = n->inputDescriptor(i);
                std::printf("%s[%s, %s, %s, %s]", i ? ", " : "", json(rotulo("in:" + pd.name)).c_str(),
                            json(pd.name).c_str(), json(portKindName(pd.kind)).c_str(), json(pd.unit).c_str());
            }
            std::printf("], \"sai\": [");
            for (std::size_t i = 0; i < n->outputCount(); ++i) {
                const auto& pd = n->outputDescriptor(i);
                std::printf("%s[%s, %s, %s, %s]", i ? ", " : "", json(rotulo("out:" + pd.name)).c_str(),
                            json(pd.name).c_str(), json(portKindName(pd.kind)).c_str(), json(pd.unit).c_str());
            }
            std::printf("], \"par\": [");
            bool pp = true;
            for (const auto& p : n->parameters()) {
                const auto& d = p.descriptor;
                const std::string r = rotulo(d.id);
                if (r.empty()) continue;   // só o que está no painel
                const char* tipoW = "knob";
                for (const auto& w : n->panel().widgets)
                    if (w.bind == d.id) tipoW = w.kind == rasgo::modular::Widget::Kind::Toggle ? "toggle"
                                              : w.kind == rasgo::modular::Widget::Kind::Slider ? "slider" : "knob";
                std::printf("%s[%s, %s, %.6g, %.6g, %.6g, %s, %s]", pp ? "" : ", ", json(r).c_str(),
                            json(d.id).c_str(), d.minimum, d.maximum, d.defaultValue, json(d.unit).c_str(),
                            json(tipoW).c_str());
                pp = false;
            }
            std::printf("]}");
            std::printf("}");
        }
        std::printf("\n ]}");
    }
    std::printf("\n]\n");
}

// `--referencia`: a FICHA TÉCNICA de cada módulo, tirada do próprio motor —
// parâmetros (faixa, padrão, unidade), portas e painel, com o rótulo que o
// músico vê. Existe para a revisão didática do guia do site (2 out. 2026):
// todo texto público sobre um controle tem que bater com o que o módulo
// de fato expõe, e ler isso do código evita repetir de memória um nome ou
// uma faixa errados (o LEARN chamava o FILTER de "multimodo", e ele tem
// três saídas simultâneas).
void despejarReferencia() {
    for (const auto& grp : rasgo::panel::moduleCatalog()) {
        for (const char* t : grp.types) {
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            std::printf("## %s  (%s)\n", t, grp.family);
            const auto rotulo = [&](const std::string& bind) {
                for (const auto& w : n->panel().widgets)
                    if (w.bind == bind) return w.label;
                return std::string("-");
            };
            for (const auto& p : n->parameters()) {
                const auto& d = p.descriptor;
                std::printf("  param %-14s [%s]  %g..%g  padrão %g %s\n",
                            d.id.c_str(), rotulo(d.id).c_str(), d.minimum,
                            d.maximum, d.defaultValue, d.unit.c_str());
            }
            for (std::size_t i = 0; i < n->inputCount(); ++i) {
                const auto& pd = n->inputDescriptor(i);
                std::printf("  in    %-14s [%s]  %s %s\n", pd.name.c_str(),
                            rotulo("in:" + pd.name).c_str(),
                            portKindName(pd.kind), pd.unit.c_str());
            }
            for (std::size_t i = 0; i < n->outputCount(); ++i) {
                const auto& pd = n->outputDescriptor(i);
                std::printf("  out   %-14s [%s]  %s %s\n", pd.name.c_str(),
                            rotulo("out:" + pd.name).c_str(),
                            portKindName(pd.kind), pd.unit.c_str());
            }
        }
    }
}

void despejar(const char* familia) {
    std::printf("[\n");
    bool primeiro = true;
    for (const auto& grp : rasgo::panel::moduleCatalog()) {
        if (std::string(grp.family) != familia) continue;
        for (const char* t : grp.types) {
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            for (const auto& w : n->panel().widgets) {
                if (w.bind.empty()) continue;
                const auto* pt = rasgo::panel::lookupLearn(t, w.bind, Lang::pt);
                if (pt == nullptr) continue;
                if (!primeiro) std::printf(",\n");
                primeiro = false;
                std::printf(" [%s, %s, [%s, %s, %s]]",
                            json(t).c_str(), json(w.bind).c_str(),
                            json(pt->quick).c_str(),
                            json(pt->understand).c_str(),
                            json(pt->explore).c_str());
            }
        }
    }
    std::printf("\n]\n");
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 2 && std::string(argv[1]) == "--despejar") { despejar(argv[2]); return 0; }
    if (argc > 1 && std::string(argv[1]) == "--referencia") {
        despejarReferencia();
        return 0;
    }
    if (argc > 1 && std::string(argv[1]) == "--despejar-modulos") {
        despejarModulos();
        return 0;
    }
    // `--exigir` transforma o medidor em GUARDA DE REGRESSÃO, e é assim que
    // ele entra no ctest. Sem isso, os 803 verbetes traduzidos apodrecem em
    // silêncio: o próximo módulo novo entra com o painel em português e mais
    // nada avisa — nem o compilador (o `lookupLearn` cai no pt por projeto),
    // nem a interface (a caixa aparece, só na língua errada).
    //
    // Consequência aceita: acrescentar um widget passa a exigir seus três
    // idiomas no MESMO incremento. É a regra que o RASGO já aplica ao Atlas
    // e ao inventário, agora executável em vez de lembrada.
    const bool exigir = (argc > 1 && std::string(argv[1]) == "--exigir");

    const char* nomes[3] = {"en", "fr", "es"};
    const Lang langs[3] = {Lang::en, Lang::fr, Lang::es};

    std::printf("COBERTURA DE TRADUÇÃO DO LEARN — verbetes de WIDGET\n\n");
    std::printf("%-12s %7s", "família", "total");
    for (const char* n : nomes) std::printf(" %10s", n);
    std::printf("\n");

    std::map<std::string, Conta> porFam[3];
    Conta geral[3];
    std::vector<std::string> pendentes;

    for (const auto& grp : rasgo::panel::moduleCatalog()) {
        long total = 0;
        long feitos[3] = {0,0,0};
        long falta[3] = {0,0,0};
        for (const char* t : grp.types) {
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            for (const auto& w : n->panel().widgets) {
                if (w.bind.empty()) continue;
                const auto* pt = rasgo::panel::lookupLearn(t, w.bind, Lang::pt);
                if (pt == nullptr) continue;
                ++total;
                for (int i = 0; i < 3; ++i) {
                    if (traduzido(t, w.bind, langs[i])) ++feitos[i];
                    else falta[i] += (long)(pt->quick.size()
                                          + pt->understand.size()
                                          + pt->explore.size());
                }
            }
        }
        std::printf("%-12s %7ld", grp.family, total);
        for (int i = 0; i < 3; ++i) {
            std::printf(" %9.0f%%", total ? 100.0*feitos[i]/total : 100.0);
            geral[i].total += total;
            geral[i].feitos += feitos[i];
            geral[i].carFaltando += falta[i];
        }
        std::printf("\n");
        if (feitos[0] < total) pendentes.push_back(grp.family);
    }

    std::printf("\n%-12s %7ld", "TOTAL", geral[0].total);
    for (int i = 0; i < 3; ++i)
        std::printf(" %9.0f%%", geral[i].total
                    ? 100.0*geral[i].feitos/geral[i].total : 100.0);
    std::printf("\n\n");
    for (int i = 0; i < 3; ++i)
        std::printf("  falta escrever em %s: %ld caracteres\n",
                    nomes[i], geral[i].carFaltando);
    if (!pendentes.empty()) {
        std::printf("\nfamílias pendentes: ");
        for (const auto& f : pendentes) std::printf("%s ", f.c_str());
        std::printf("\n");
    } else {
        std::printf("\nTodas as famílias traduzidas.\n");
    }

    if (exigir) {
        long falta = 0;
        for (int i = 0; i < 3; ++i) falta += geral[i].total - geral[i].feitos;
        if (falta > 0) {
            std::printf("\nFALHOU: %ld verbete-idioma sem tradução.\n"
                        "Escreva o lote em tools/traducao/<FAMILIA>.json e rode\n"
                        "  python3 tools/traducao/gerar.py\n", falta);
            return 1;
        }
        std::printf("tool_learn_coverage: OK (803 verbetes × 3 idiomas)\n");
    }
    return 0;
}
