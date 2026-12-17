// Generations with an editor that can change too. Axis A: what the solver solves. Axis B: what an editor achieves from the same original solver.
// usage: evo TASKS SEED0 SEEDS PROPOSALS GENERATIONS
#define NOMAIN
#include "lab.cpp"
static const int NO = 7; static const vector<int> DEPTH = {1, 4, 7, 60};
struct Editor { double f[NF], o[NO]; Editor() { fill(f, f + NF, 1.); fill(o, o + NO, 1.); } };
static double U(Rng& r) { return uniform_real_distribution<double>(0, 1)(r); } static int D(Rng& r, int n) { return r() % n; }
static int pickw(Rng& r, const double* w, int n, const vector<int>& no = {}) { double t = 0; auto ok = [&](int i) { return find(no.begin(), no.end(), i) == no.end(); }; for (int i = 0; i < n; i++) if (ok(i)) t += w[i]; double x = U(r) * t; int last = 0; for (int i = 0; i < n; i++) if (ok(i)) { last = i; if ((x -= w[i]) < 0) return i; } return last; }
struct Prop { Genome g; int op; vector<int> used; };
static Prop propose(const Editor& e, const Genome& g, Rng& r) { for (;;) { Prop p{g, pickw(r, e.o, NO), {}}; Genome& h = p.g; auto feat = [&](const vector<int>& no) { int x = pickw(r, e.f, NF, no); p.used.push_back(x); return x; };
    if (p.op == 0) { if (h.size() >= 8) continue; R1 n; if (U(r) < .8) n.f.push_back(0); int k = 1 + D(r, 3); while (k--) n.f.push_back(feat(n.f)); n.depth = DEPTH[D(r, 3)]; h.insert(h.begin() + D(r, h.size() + 1), n); return p; }
    if (h.empty()) continue; int i = D(r, h.size()); R1& x = h[i];
    if (p.op == 1) h.erase(h.begin() + i); else if (p.op == 2) { if (x.f.size() > 4) continue; x.f.push_back(feat(x.f)); } else if (p.op == 3) { if (x.f.size() < 2) continue; x.f.erase(x.f.begin() + D(r, x.f.size())); } else if (p.op == 4) { x.f.erase(x.f.begin() + D(r, x.f.size())); x.f.push_back(feat(x.f)); } else if (p.op == 5) { int d = DEPTH[D(r, 4)]; if (d == x.depth) continue; x.depth = d; } else { int j = D(r, h.size()); if (i == j) continue; swap(h[i], h[j]); } return p; } }
struct Ev { double score; int solved, wrong; long steps; };
static Ev eval(const Genome& g, const vector<int>& T) { Ev e{0, 0, 0, 0}; map<int, int> n; for (int t : T) n[W[t].type]++; for (int t : T) { Res r = run(W[t], g); double w = 1 / sqrt((double)n[W[t].type]); e.score += w * (r.s - .5 * r.w); e.solved += r.s; e.wrong += r.w; e.steps += r.steps; } EVALS++; return e; }
struct Log { int op; vector<int> used; double gain; };
static double size(const Genome& g) { double n = 0; for (auto& r : g) n += r.f.size(); return .01 * n; }
static Genome improve(Genome g, const Editor& e, const vector<int>& T, int n, Rng& r, vector<Log>* log = nullptr) { double best = eval(g, T).score - size(g); while (n--) { Prop p = propose(e, g, r); double v = eval(p.g, T).score - size(p.g); if (log) log->push_back({p.op, p.used, v - best}); if (v > best + 1e-9) { g = p.g; best = v; } } return g; }
static void learn(Editor& e, const vector<Log>& L) { for (auto& l : L) { e.o[l.op] *= .98; for (int x : l.used) e.f[x] *= .95; if (l.gain > 1e-9) { e.o[l.op] += .5; for (int x : l.used) e.f[x] += 1; } } for (double& x : e.f) x = max(x, .1); for (double& x : e.o) x = max(x, .1); }
static string text(const Genome& g) { string s; for (auto& r : g) { s += (s.empty() ? "" : " | ") + to_string(r.depth) + ":"; for (int f : r.f) s += " " + FN[f]; } return s; }
static vector<vector<int>> split(u64 seed, int parts) { map<string, vector<int>> by; for (size_t i = 0; i < Types.size(); i++) by[Types[i].substr(0, Types[i].find(':'))].push_back(i); Rng r(seed * 7919 + 13); vector<int> where(Types.size()); int k = 0; for (auto& [b, v] : by) { for (size_t i = v.size(); i > 1; i--) swap(v[i - 1], v[r() % i]); for (int t : v) where[t] = k++ % parts; } vector<vector<int>> o(parts); for (size_t t = 0; t < W.size(); t++) o[where[W[t].type]].push_back(t); return o; }
static Genome G0() { return {R1{{0}, 60}}; }
#ifndef EVOLIB
int main(int c, char** v) { steps(); Price.assign(S.size(), 3); load(v[1]); int s0 = atoi(v[2]), ns = atoi(v[3]), n = atoi(v[4]), K = atoi(v[5]); Genome hand = {{{0}, 60}, {{0, 1, 2}, 4}, {{0, 19}, 4}, {{0, 20}, 4}, {{0, 21, 22}, 4}, {{0, 11}, 4}};
  for (int s = s0; s < s0 + ns; s++) { auto P = split(s, 4); auto& A = P[0]; auto& V = P[1]; auto& TP = P[2]; auto& TS = P[3]; vector<int> unseen = TP; unseen.insert(unseen.end(), TS.begin(), TS.end());
    auto row = [&](const string& arm, int k, const Genome& g, const vector<int>& T, long work) { Ev e = eval(g, T); printf("%d\t%s\t%d\t%d\t%d\t%zu\t%ld\t%ld\t%s\n", s, arm.c_str(), k, e.solved, e.wrong, T.size(), e.steps, work, text(g).c_str()); };
    row("A.original", 0, G0(), unseen, 0); row("A.hand", 0, hand, unseen, 0);
    for (int mode = 0; mode < 2; mode++) { Rng r(s * 1000 + 1); Editor e; Genome g = G0(); long w0 = WORK; for (int k = 1; k <= K; k++) { vector<Log> L; Genome h = improve(g, e, A, n, r, &L); if (eval(h, V).score >= eval(g, V).score - 1e-9) g = h; if (mode) learn(e, L); long w = WORK - w0; row(mode ? "A.evolving-editor" : "A.fixed-editor", k, g, unseen, w); w0 = WORK - w;
        if (mode) { Rng q(s * 1000 + 500); long b0 = WORK; Genome b = improve(G0(), e, TP, n, q); row("B.evolved-editor", k, b, TS, WORK - b0); w0 += WORK - b0; } } }
    { Rng q(s * 1000 + 500); Genome b = improve(G0(), Editor(), TP, n, q); row("B.original-editor", 0, b, TS, 0); } { Rng q(s * 1000 + 501); Genome b = improve(G0(), Editor(), TP, n, q); row("B.original-other-luck", 0, b, TS, 0); } { Rng q(s * 1000 + 500); Genome b = improve(G0(), Editor(), TP, n * (K + 1), q); row("B.original-all-proposals", 0, b, TS, 0); }
    { Rng r(s * 1000 + 2); Genome g = G0(); double best = -1; for (int k = 0; k < K; k++) { Genome h = improve(G0(), Editor(), A, n, r); double x = eval(h, V).score; if (x > best) best = x, g = h; } row("A.no-inheritance", K, g, unseen, 0); }
    { Rng r(s * 1000 + 3); Genome g = G0(); double best = eval(g, A).score; for (int k = 0; k < n * K; k++) { Genome h; int m = 1 + D(r, 6); while (m--) { R1 x; int q = 1 + D(r, 4); while (q--) { int f = D(r, NF); if (find(x.f.begin(), x.f.end(), f) == x.f.end()) x.f.push_back(f); } x.depth = DEPTH[D(r, 4)]; h.push_back(x); } double z = eval(h, A).score; if (z > best) best = z, g = h; } row("A.random-search", K, g, unseen, 0); }
    fflush(stdout); } }
#endif
