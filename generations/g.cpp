// CAIN-42 common core, generational version. One searcher for every domain: whole numbers, sequences (lists, strings, rows) and grids (sequences of rows).
// usage: core TASKS MEMORY_IN|- BUDGET PARTS [FIRST STRIDE]
// PARTS: letters switch parts on. c = learned step prices, l = learned library, s = symbol matching, j = joining, '-' = none
// Prints one line per task: task BENCH NAME FAMILY solved=0/1 found=0/1 ops=N prog=...   A task counts as solved only if every test output is exactly right.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std; using u64 = uint64_t; using Seq = vector<int>;
struct Val { char t = 'I'; int i = 0; Seq d; vector<Seq> g; bool operator==(const Val& o) const { return t == o.t && i == o.i && d == o.d && g == o.g; } };
static u64 mixh(u64 h, u64 x) { h ^= x + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2); h *= 0xBF58476D1CE4E5B9ull; return h ^ (h >> 29); }
static u64 hashv(const Val& v, u64 h) { h = mixh(h, v.t); if (v.t == 'I') return mixh(h, (u64)(int64_t)v.i); if (v.t == 'L') { h = mixh(h, v.d.size()); for (int x : v.d) h = mixh(h, x); return h; } h = mixh(h, v.g.size()); for (auto& r : v.g) { h = mixh(h, r.size() + 1000003); for (int x : r) h = mixh(h, x); } return h; }
static Val I(int x) { Val v; v.i = x; return v; } static Val L(Seq s) { Val v; v.t = 'L'; v.d = move(s); return v; } static Val G(vector<Seq> s) { Val v; v.t = 'G'; v.g = move(s); return v; }
static bool rect(const vector<Seq>& g) { for (auto& r : g) if (r.size() != g[0].size()) return false; return !g.empty() && !g[0].empty(); }
static int modeof(const Seq& s, bool most) { map<int, int> c; for (int x : s) c[x]++; int b = s[0], n = c[b]; for (int x : s) if (most ? c[x] > n : c[x] < n) { b = x; n = c[x]; } return b; }
static Seq flat(const vector<Seq>& g) { Seq r; for (auto& x : g) r.insert(r.end(), x.begin(), x.end()); return r; }

// Steps. sig = argument types then '>' result. A step returns false if it makes no sense for its input.
struct Step { string name, sig; function<bool(const Val*, Val&)> f; };
static vector<Step> S; static map<string, int> ID;
static void def(const char* n, const char* sig, function<bool(const Val*, Val&)> f) { ID[n] = S.size(); S.push_back({n, sig, f}); }
#define F [](const Val* a, Val& o) -> bool
static void steps() {
  // sequences: the same steps serve number lists, text, rows and (through 'each' and 'turn') grids
  def("rev", "L>L", F{ o = L(Seq(a[0].d.rbegin(), a[0].d.rend())); return true; });
  def("sort", "L>L", F{ Seq s = a[0].d; stable_sort(s.begin(), s.end()); o = L(s); return true; });
  def("uniq", "L>L", F{ Seq s; set<int> q; for (int x : a[0].d) if (q.insert(x).second) s.push_back(x); o = L(s); return true; });
  def("tail", "L>L", F{ if (a[0].d.empty()) return false; o = L(Seq(a[0].d.begin() + 1, a[0].d.end())); return true; });
  def("init", "L>L", F{ if (a[0].d.empty()) return false; o = L(Seq(a[0].d.begin(), a[0].d.end() - 1)); return true; });
  def("cumsum", "L>L", F{ Seq s = a[0].d; for (size_t i = 1; i < s.size(); i++) { s[i] += s[i - 1]; if (abs(s[i]) > 1000000) return false; } o = L(s); return true; });
  def("diff", "L>L", F{ if (a[0].d.size() < 2) return false; Seq s; for (size_t i = 1; i < a[0].d.size(); i++) s.push_back(a[0].d[i] - a[0].d[i - 1]); o = L(s); return true; });
  def("evens", "L>L", F{ Seq s; for (size_t i = 0; i < a[0].d.size(); i += 2) s.push_back(a[0].d[i]); o = L(s); return true; });
  def("odds", "L>L", F{ Seq s; for (size_t i = 1; i < a[0].d.size(); i += 2) s.push_back(a[0].d[i]); o = L(s); return true; });
  def("counts", "L>L", F{ map<int, int> c; for (int x : a[0].d) c[x]++; Seq s; for (int x : a[0].d) s.push_back(c[x]); o = L(s); return true; });
  def("rank", "L>L", F{ set<int> q(a[0].d.begin(), a[0].d.end()); Seq k(q.begin(), q.end()), s; for (int x : a[0].d) s.push_back(lower_bound(k.begin(), k.end(), x) - k.begin()); o = L(s); return true; });
  def("holes", "L>L", F{ Seq s = a[0].d; int p = -1; for (int i = 0; i < (int)s.size(); i++) if (s[i]) { if (p >= 0 && s[p] == s[i]) for (int j = p + 1; j < i; j++) s[j] = s[i]; p = i; } o = L(s); return true; });
  def("rim", "L>L", F{ const Seq& x = a[0].d; Seq s = x; for (size_t i = 1; i + 1 < x.size(); i++) if (x[i - 1] == x[i] && x[i + 1] == x[i]) s[i] = 0; o = L(s); return true; });
  def("smooth", "L>L", F{ Seq s = a[0].d; for (size_t i = 1; i + 1 < s.size(); i++) if (a[0].d[i - 1] == a[0].d[i + 1]) s[i] = a[0].d[i - 1]; o = L(s); return true; });
  def("right", "L>L", F{ Seq s; if (a[0].d.empty()) return false; s.push_back(0); s.insert(s.end(), a[0].d.begin(), a[0].d.end() - 1); o = L(s); return true; });
  def("upper", "L>L", F{ Seq s = a[0].d; for (int& x : s) if (x >= 97 && x <= 122) x -= 32; o = L(s); return true; });
  def("lower", "L>L", F{ Seq s = a[0].d; for (int& x : s) if (x >= 65 && x <= 90) x += 32; o = L(s); return true; });
  def("digits", "L>L", F{ Seq s; for (int x : a[0].d) if (x >= 48 && x <= 57) s.push_back(x); o = L(s); return true; });
  def("letters", "L>L", F{ Seq s; for (int x : a[0].d) if ((x >= 65 && x <= 90) || (x >= 97 && x <= 122)) s.push_back(x); o = L(s); return true; });
  def("take", "LI>L", F{ int k = a[1].i; if (k < 0 || k > (int)a[0].d.size()) return false; o = L(Seq(a[0].d.begin(), a[0].d.begin() + k)); return true; });
  def("drop", "LI>L", F{ int k = a[1].i; if (k < 0 || k > (int)a[0].d.size()) return false; o = L(Seq(a[0].d.begin() + k, a[0].d.end())); return true; });
  def("push", "LI>L", F{ o = a[0]; o.d.push_back(a[1].i); return true; });
  def("cons", "IL>L", F{ o = a[1]; o.d.insert(o.d.begin(), a[0].i); return true; });
  def("cat", "LL>L", F{ o = a[0]; o.d.insert(o.d.end(), a[1].d.begin(), a[1].d.end()); return o.d.size() <= 900; });
  def("without", "LI>L", F{ Seq s; for (int x : a[0].d) if (x != a[1].i) s.push_back(x); o = L(s); return true; });
  def("only", "LI>L", F{ Seq s; for (int x : a[0].d) if (x == a[1].i) s.push_back(x); o = L(s); return true; });
  def("above", "LI>L", F{ Seq s; for (int x : a[0].d) if (x > a[1].i) s.push_back(x); o = L(s); return true; });
  def("below", "LI>L", F{ Seq s; for (int x : a[0].d) if (x < a[1].i) s.push_back(x); o = L(s); return true; });
  def("addall", "LI>L", F{ Seq s = a[0].d; for (int& x : s) x += a[1].i; o = L(s); return abs(a[1].i) < 100000; });
  def("mulall", "LI>L", F{ Seq s = a[0].d; for (int& x : s) { if (abs((int64_t)x * a[1].i) > 1000000) return false; x *= a[1].i; } o = L(s); return true; });
  def("modall", "LI>L", F{ if (a[1].i < 2) return false; Seq s = a[0].d; for (int& x : s) x = ((x % a[1].i) + a[1].i) % a[1].i; o = L(s); return true; });
  def("same", "LI>L", F{ Seq s; for (int x : a[0].d) s.push_back(x == a[1].i); o = L(s); return true; });
  def("shift", "LI>L", F{ int n = a[0].d.size(), k = a[1].i; if (abs(k) > n) return false; Seq s(n, 0); for (int i = 0; i < n; i++) if (i + k >= 0 && i + k < n) s[i + k] = a[0].d[i]; o = L(s); return true; });
  def("turnby", "LI>L", F{ int n = a[0].d.size(); if (!n) return false; int k = ((a[1].i % n) + n) % n; o = a[0]; rotate(o.d.begin(), o.d.begin() + k, o.d.end()); return true; });
  def("fill", "II>L", F{ if (a[1].i < 0 || a[1].i > 60) return false; o = L(Seq(a[1].i, a[0].i)); return true; });
  def("range", "I>L", F{ if (a[0].i < 0 || a[0].i > 200) return false; Seq s; for (int i = 0; i < a[0].i; i++) s.push_back(i); o = L(s); return true; });
  def("over", "LL>L", F{ if (a[0].d.size() != a[1].d.size()) return false; Seq s = a[0].d; for (size_t i = 0; i < s.size(); i++) if (a[1].d[i]) s[i] = a[1].d[i]; o = L(s); return true; });
  def("plus", "LL>L", F{ if (a[0].d.size() != a[1].d.size()) return false; Seq s = a[0].d; for (size_t i = 0; i < s.size(); i++) { s[i] += a[1].d[i]; if (abs(s[i]) > 1000000) return false; } o = L(s); return true; });
  def("mask", "LL>L", F{ if (a[0].d.size() != a[1].d.size()) return false; Seq s = a[0].d; for (size_t i = 0; i < s.size(); i++) if (!a[1].d[i]) s[i] = 0; o = L(s); return true; });
  def("swap", "LLL>L", F{ if (a[1].d.empty()) return false; Seq s; const Seq &x = a[0].d, &p = a[1].d; for (size_t i = 0; i < x.size();) if (i + p.size() <= x.size() && equal(p.begin(), p.end(), x.begin() + i)) { s.insert(s.end(), a[2].d.begin(), a[2].d.end()); i += p.size(); } else s.push_back(x[i++]); o = L(s); return s.size() <= 900; });
  def("replace", "LII>L", F{ Seq s = a[0].d; for (int& x : s) if (x == a[1].i) x = a[2].i; o = L(s); return true; });
  // numbers
  def("len", "L>I", F{ o = I(a[0].d.size()); return true; });
  def("first", "L>I", F{ if (a[0].d.empty()) return false; o = I(a[0].d[0]); return true; });
  def("last", "L>I", F{ if (a[0].d.empty()) return false; o = I(a[0].d.back()); return true; });
  def("max", "L>I", F{ if (a[0].d.empty()) return false; o = I(*max_element(a[0].d.begin(), a[0].d.end())); return true; });
  def("min", "L>I", F{ if (a[0].d.empty()) return false; o = I(*min_element(a[0].d.begin(), a[0].d.end())); return true; });
  def("sum", "L>I", F{ int64_t s = 0; for (int x : a[0].d) s += x; if (abs(s) > 1000000) return false; o = I(s); return true; });
  def("most", "L>I", F{ if (a[0].d.empty()) return false; o = I(modeof(a[0].d, true)); return true; });
  def("least", "L>I", F{ if (a[0].d.empty()) return false; o = I(modeof(a[0].d, false)); return true; });
  def("at", "LI>I", F{ if (a[1].i < 0 || a[1].i >= (int)a[0].d.size()) return false; o = I(a[0].d[a[1].i]); return true; });
  def("find", "LI>I", F{ auto p = find(a[0].d.begin(), a[0].d.end(), a[1].i); if (p == a[0].d.end()) return false; o = I(p - a[0].d.begin()); return true; });
  def("count", "LI>I", F{ o = I(count(a[0].d.begin(), a[0].d.end(), a[1].i)); return true; });
  def("add", "II>I", F{ o = I(a[0].i + a[1].i); return abs(o.i) < 100000; });
  def("sub", "II>I", F{ o = I(a[0].i - a[1].i); return abs(o.i) < 100000; });
  def("mul", "II>I", F{ int64_t x = (int64_t)a[0].i * a[1].i; o = I(x); return abs(x) < 100000; });
  def("half", "I>I", F{ o = I(a[0].i / 2); return true; });
  def("show", "I>L", F{ string s = to_string(a[0].i); o = L(Seq(s.begin(), s.end())); return true; });
  def("read", "L>I", F{ if (a[0].d.empty() || a[0].d.size() > 6) return false; int x = 0; for (int c : a[0].d) { if (c < 48 || c > 57) return false; x = x * 10 + c - 48; } o = I(x); return true; });
  // sequences of rows: grids, words of a text, runs of a list
  def("cut", "LI>G", F{ vector<Seq> g(1); for (int x : a[0].d) if (x == a[1].i) g.emplace_back(); else g.back().push_back(x); o = G(g); return g.size() > 1 && g.size() <= 60; });
  def("runs", "L>G", F{ if (a[0].d.empty()) return false; vector<Seq> g; for (int x : a[0].d) { if (g.empty() || g.back().back() != x) g.emplace_back(); g.back().push_back(x); } o = G(g); return g.size() <= 60; });
  def("chop", "LI>G", F{ int k = a[1].i; if (k < 1 || a[0].d.empty() || a[0].d.size() % k) return false; vector<Seq> g; for (size_t i = 0; i < a[0].d.size(); i += k) g.emplace_back(a[0].d.begin() + i, a[0].d.begin() + i + k); o = G(g); return g.size() <= 60; });
  def("flat", "G>L", F{ o = L(flat(a[0].g)); return o.d.size() <= 900; });
  def("join", "GI>L", F{ Seq s; for (size_t i = 0; i < a[0].g.size(); i++) { if (i) s.push_back(a[1].i); s.insert(s.end(), a[0].g[i].begin(), a[0].g[i].end()); } o = L(s); return s.size() <= 900; });
  def("grev", "G>G", F{ o = G(vector<Seq>(a[0].g.rbegin(), a[0].g.rend())); return true; });
  def("turn", "G>G", F{ if (!rect(a[0].g)) return false; vector<Seq> g(a[0].g[0].size(), Seq(a[0].g.size())); for (size_t r = 0; r < a[0].g.size(); r++) for (size_t c = 0; c < g.size(); c++) g[c][r] = a[0].g[r][c]; o = G(g); return true; });
  def("gtail", "G>G", F{ if (a[0].g.size() < 2) return false; o = G(vector<Seq>(a[0].g.begin() + 1, a[0].g.end())); return true; });
  def("ginit", "G>G", F{ if (a[0].g.size() < 2) return false; o = G(vector<Seq>(a[0].g.begin(), a[0].g.end() - 1)); return true; });
  def("gtake", "GI>G", F{ int k = a[1].i; if (k < 1 || k > (int)a[0].g.size()) return false; o = G(vector<Seq>(a[0].g.begin(), a[0].g.begin() + k)); return true; });
  def("gdrop", "GI>G", F{ int k = a[1].i; if (k < 0 || k >= (int)a[0].g.size()) return false; o = G(vector<Seq>(a[0].g.begin() + k, a[0].g.end())); return true; });
  def("guniq", "G>G", F{ set<Seq> q; vector<Seq> g; for (auto& r : a[0].g) if (q.insert(r).second) g.push_back(r); o = G(g); return true; });
  def("gsort", "G>G", F{ auto g = a[0].g; stable_sort(g.begin(), g.end(), [](const Seq& x, const Seq& y) { return x.size() < y.size(); }); o = G(g); return true; });
  def("gcat", "GG>G", F{ auto g = a[0].g; g.insert(g.end(), a[1].g.begin(), a[1].g.end()); o = G(g); return g.size() <= 30; });
  def("beside", "GG>G", F{ auto g = a[0].g; if (g.size() != a[1].g.size()) return false; for (size_t i = 0; i < g.size(); i++) { g[i].insert(g[i].end(), a[1].g[i].begin(), a[1].g[i].end()); if (g[i].size() > 60) return false; } o = G(g); return true; });
  def("glen", "G>I", F{ o = I(a[0].g.size()); return true; });
  def("row", "GI>L", F{ if (a[1].i < 0 || a[1].i >= (int)a[0].g.size()) return false; o = L(a[0].g[a[1].i]); return true; });
  def("lastrow", "G>L", F{ if (a[0].g.empty()) return false; o = L(a[0].g.back()); return true; });
  def("longest", "G>L", F{ if (a[0].g.empty()) return false; size_t b = 0; for (size_t i = 1; i < a[0].g.size(); i++) if (a[0].g[i].size() > a[0].g[b].size()) b = i; o = L(a[0].g[b]); return true; });
  def("rowset", "LI>G", F{ if (a[1].i < 1 || a[1].i > 30 || a[0].d.empty()) return false; o = G(vector<Seq>(a[1].i, a[0].d)); return true; });
  def("crop", "G>G", F{ if (!rect(a[0].g)) return false; int H = a[0].g.size(), W = a[0].g[0].size(), t = H, b = -1, l = W, r = -1; for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) if (a[0].g[i][j]) { t = min(t, i); b = max(b, i); l = min(l, j); r = max(r, j); } if (b < 0) return false; vector<Seq> g; for (int i = t; i <= b; i++) g.emplace_back(a[0].g[i].begin() + l, a[0].g[i].begin() + r + 1); o = G(g); return true; });
  def("gover", "GG>G", F{ auto g = a[0].g; if (g.size() != a[1].g.size()) return false; for (size_t i = 0; i < g.size(); i++) { if (g[i].size() != a[1].g[i].size()) return false; for (size_t j = 0; j < g[i].size(); j++) if (a[1].g[i][j]) g[i][j] = a[1].g[i][j]; } o = G(g); return true; });
  def("gsame", "GG>G", F{ auto g = a[0].g; if (g.size() != a[1].g.size()) return false; for (size_t i = 0; i < g.size(); i++) { if (g[i].size() != a[1].g[i].size()) return false; for (size_t j = 0; j < g[i].size(); j++) if (a[1].g[i][j] != g[i][j]) g[i][j] = 0; } o = G(g); return true; });
  def("gonly", "GI>G", F{ auto g = a[0].g; for (auto& r : g) for (int& x : r) if (x != a[1].i) x = 0; o = G(g); return true; });
  def("gwithout", "GI>G", F{ auto g = a[0].g; for (auto& r : g) for (int& x : r) if (x == a[1].i) x = 0; o = G(g); return true; });
  def("bigger", "GI>G", F{ int k = a[1].i; if (k < 2 || k > 10 || !rect(a[0].g) || a[0].g.size() * k > 30 || a[0].g[0].size() * k > 30) return false; vector<Seq> g; for (auto& r : a[0].g) { Seq s; for (int x : r) s.insert(s.end(), k, x); g.insert(g.end(), k, s); } o = G(g); return true; });
  def("fall", "G>G", F{ if (!rect(a[0].g)) return false; int H = a[0].g.size(), W = a[0].g[0].size(); vector<Seq> g(H, Seq(W, 0)); for (int c = 0; c < W; c++) { int p = H; for (int r = H; r--;) if (a[0].g[r][c]) g[--p][c] = a[0].g[r][c]; } o = G(g); return true; });
  for (int big = 1; big >= 0; big--) def(big ? "bigobj" : "smallobj", "G>G", [big](const Val* a, Val& o) { if (!rect(a[0].g)) return false; auto g = a[0].g; int H = g.size(), W = g[0].size(); vector<pair<int, int>> best; bool have = false; for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) if (g[i][j]) { vector<pair<int, int>> q{{i, j}}; g[i][j] = 0; for (size_t k = 0; k < q.size(); k++) for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) { int x = q[k].first + dx, y = q[k].second + dy; if (x >= 0 && y >= 0 && x < H && y < W && g[x][y]) { g[x][y] = 0; q.push_back({x, y}); } } if (!have || (big ? q.size() > best.size() : q.size() < best.size())) { best = q; have = true; } } if (!have) return false; int t = H, b = -1, l = W, r = -1; for (auto& p : best) { t = min(t, p.first); b = max(b, p.first); l = min(l, p.second); r = max(r, p.second); } vector<Seq> s(b - t + 1, Seq(r - l + 1, 0)); for (auto& p : best) s[p.first - t][p.second - l] = a[0].g[p.first][p.second]; o = G(s); return true; });
  def("inside", "G>G", F{ if (!rect(a[0].g)) return false; auto g = a[0].g; int H = g.size(), W = g[0].size(); vector<pair<int, int>> q; vector<Seq> out(H, Seq(W, 0)); auto go = [&](int x, int y) { if (x >= 0 && y >= 0 && x < H && y < W && !g[x][y] && !out[x][y]) { out[x][y] = 1; q.push_back({x, y}); } }; for (int i = 0; i < H; i++) go(i, 0), go(i, W - 1); for (int j = 0; j < W; j++) go(0, j), go(H - 1, j); for (size_t k = 0; k < q.size(); k++) { auto [x, y] = q[k]; go(x + 1, y); go(x - 1, y); go(x, y + 1); go(x, y - 1); } for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) if (!g[i][j] && !out[i][j]) g[i][j] = -1; o = G(g); return true; });
}
// Expressions. A library item is an expression with one hole, written X. 'each' runs a sequence step or item on every row.
struct Ex { int op; vector<int> a; };   // op >= 0 step; -1 input k (a[0]); -2 constant index; -3 library item (a[0] item, a[1] argument); -4 each step (a[0] step, a[1] arg); -5 each item
struct Item { string text; char from, to; vector<Ex> nodes; int price; };
static vector<Item> Lib;
static long OPS = 0;
static bool apply(int s, const Val* a, Val& o) { OPS++; return S[s].f(a, o); }
static bool runItem(const Item& m, const Val& x, Val& o) { vector<Val> v(m.nodes.size()); for (size_t i = 0; i < m.nodes.size(); i++) { const Ex& e = m.nodes[i]; if (e.op == -1) v[i] = x; else if (e.op == -2) v[i] = I(e.a[0]); else if (e.op == -4) { const Val& q = v[e.a[1]]; vector<Seq> g; Seq s; for (auto& r : q.g) { Val y, z = L(r); if (!apply(e.a[0], &z, y) || y.t == 'G') return false; if (y.t == 'L') g.push_back(y.d); else s.push_back(y.i); } if (q.g.empty()) return false; v[i] = g.empty() ? L(s) : G(g); } else { Val a[3]; for (size_t k = 0; k < e.a.size(); k++) a[k] = v[e.a[k]]; if (!apply(e.op, a, v[i])) return false; } } o = v.back(); return true; }
static bool each(const Val& q, Val& o, char to, const function<bool(const Val&, Val&)>& f) { if (q.g.empty()) return false; vector<Seq> g; Seq s; for (auto& r : q.g) { Val y; if (!f(L(r), y)) return false; if (to == 'L') g.push_back(y.d); else s.push_back(y.i); } o = to == 'L' ? G(g) : L(s); return true; }
// text form: (step arg arg), X, #number, (each step arg)
static char build(const string& t, size_t& p, Item& m, int& id) { while (t[p] == ' ') p++; if (t[p] == 'X') { p++; m.nodes.push_back({-1, {0}}); id = m.nodes.size() - 1; return m.from; } if (t[p] == '#') { size_t q = p + 1; int v = stoi(t.substr(q), &p); p += q; m.nodes.push_back({-2, {v}}); id = m.nodes.size() - 1; return 'I'; }
  if (t[p] != '(') throw runtime_error("bad item " + t); p++; size_t q = t.find_first_of(" )", p); string n = t.substr(p, q - p); p = q; bool ea = n == "each"; if (ea) { p++; q = t.find_first_of(" )", p); n = t.substr(p, q - p); p = q; } int s = ID.at(n); vector<int> a; while (t[p] == ' ') { int k; build(t, p, m, k); a.push_back(k); } p++; if (ea) { m.nodes.push_back({-4, {s, a[0]}}); id = m.nodes.size() - 1; return S[s].sig.back() == 'L' ? 'G' : 'L'; } m.nodes.push_back({s, a}); id = m.nodes.size() - 1; return S[s].sig.back(); }

// Local rules. Each cell of a row or grid is described by a few features; a rule is a set of features. If one table from those features to the target cell fits all examples, it is the answer.
static const vector<string> FN = {"self","left","right","up","down","col","row","colback","rowback","colodd","rowodd","times","isodd","mirrorcol","mirrorrow","swapped","near4","near8","runlen","size","hidden","prevfull","nextfull","abovefull","belowfull","rowfull","colfull","biggest","commonest","rowfirst","colfirst"};
struct Rule { vector<int> f; int depth; string text; }; static vector<Rule> Rules;
static const vector<Seq>& rowsOf(const Val& v, vector<Seq>& tmp) { if (v.t == 'G') return v.g; tmp.assign(1, v.d); return tmp; }
static vector<Seq> feats(const vector<Seq>& g, int f) {   // one number per cell; g is a rectangle, or one row
  int H = g.size(), W = H ? g[0].size() : 0; vector<Seq> o(H, Seq(W, 0)); const int out = -99; auto at = [&](int r, int c) { return r < 0 || c < 0 || r >= H || c >= W ? out : g[r][c]; }; map<int, int> cnt; if (f == 11 || f == 28) for (auto& r : g) for (int x : r) cnt[x]++;
  if (f == 19 || f == 27) { vector<Seq> id(H, Seq(W, -1)); vector<int> sz; for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) if (g[i][j] && id[i][j] < 0) { vector<pair<int, int>> q{{i, j}}; id[i][j] = sz.size(); for (size_t k = 0; k < q.size(); k++) for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) { int x = q[k].first + a, y = q[k].second + b; if (x >= 0 && y >= 0 && x < H && y < W && g[x][y] && id[x][y] < 0) { id[x][y] = sz.size(); q.push_back({x, y}); } } sz.push_back(q.size()); } int m = 0; for (int x : sz) m = max(m, x); for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) if (id[i][j] >= 0) o[i][j] = f == 19 ? sz[id[i][j]] : 1 + (sz[id[i][j]] == m); return o; }
  if (f == 20) { vector<pair<int, int>> q; auto go = [&](int x, int y) { if (x >= 0 && y >= 0 && x < H && y < W && !g[x][y] && !o[x][y]) { o[x][y] = 1; q.push_back({x, y}); } }; for (int i = 0; i < H; i++) go(i, 0), go(i, W - 1); if (H > 1) for (int j = 0; j < W; j++) go(0, j), go(H - 1, j); for (size_t k = 0; k < q.size(); k++) { auto [x, y] = q[k]; go(x + 1, y); go(x - 1, y); go(x, y + 1); go(x, y - 1); } return o; }
  for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) { int& x = o[i][j]; auto ray = [&](int a, int b) { int r = i + a, c = j + b; while (at(r, c) == 0) r += a, c += b; return at(r, c); };
    switch (f) { case 0: x = g[i][j]; break; case 1: x = at(i, j - 1); break; case 2: x = at(i, j + 1); break; case 3: x = at(i - 1, j); break; case 4: x = at(i + 1, j); break; case 5: x = j; break; case 6: x = i; break; case 7: x = W - 1 - j; break; case 8: x = H - 1 - i; break; case 9: x = j % 2; break; case 10: x = i % 2; break; case 11: x = cnt[g[i][j]]; break; case 12: x = (g[i][j] % 2 + 2) % 2; break; case 13: x = g[i][W - 1 - j]; break; case 14: x = g[H - 1 - i][j]; break; case 15: x = at(j, i); break;
      case 16: x = (at(i, j - 1) > 0) + (at(i, j + 1) > 0) + (at(i - 1, j) > 0) + (at(i + 1, j) > 0); break; case 17: for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) if (a || b) x += at(i + a, j + b) > 0; break; case 18: { int a = j, b = j; while (a && g[i][a - 1] == g[i][j]) a--; while (b + 1 < W && g[i][b + 1] == g[i][j]) b++; x = b - a + 1; break; }
      case 21: x = ray(0, -1); break; case 22: x = ray(0, 1); break; case 23: x = ray(-1, 0); break; case 24: x = ray(1, 0); break; case 25: for (int y : g[i]) x += y != 0; break; case 26: for (int r = 0; r < H; r++) x += g[r][j] != 0; break; case 28: { int m = 0; for (auto& p : cnt) m = max(m, p.second); x = cnt[g[i][j]] == m; break; } case 29: x = g[i][0]; break; case 30: x = g[0][j]; break; } }
  return o; }
struct TaskT { string bench, name, fam; vector<Val> consts; vector<vector<Val>> in; vector<Val> out; int ntrain = 0; };
static Val parseV(const string& s) { if (s[0] == 'I') return I(stoi(s.substr(2))); auto row = [](const string& r) { Seq q; stringstream z(r); string w; while (getline(z, w, ',')) if (!w.empty()) q.push_back(stoi(w)); return q; }; if (s[0] == 'L') return L(row(s.size() > 2 ? s.substr(2) : "")); vector<Seq> g; stringstream z(s.substr(2)); string w; while (getline(z, w, '/')) g.push_back(row(w)); return G(g); }
static vector<TaskT> readTasks(const string& f) { vector<TaskT> T; ifstream z(f); string l; while (getline(z, l)) { if (l.rfind("task ", 0) == 0) { T.emplace_back(); stringstream q(l.substr(5)); q >> T.back().bench >> T.back().name >> T.back().fam; } else if (l.rfind("const ", 0) == 0) T.back().consts.push_back(parseV(l.substr(6))); else if (!l.empty()) { bool tr = l.rfind("train ", 0) == 0; size_t p = l.find(" => "); string i = l.substr(tr ? 6 : 5, p - (tr ? 6 : 5)); vector<Val> v; size_t q; while ((q = i.find(" ; ")) != string::npos) { v.push_back(parseV(i.substr(0, q))); i = i.substr(q + 3); } v.push_back(parseV(i)); T.back().in.push_back(v); T.back().out.push_back(parseV(l.substr(p + 4))); T.back().ntrain += tr; } } return T; }

static vector<int> Price;   // per step
struct Cand { vector<Val> v; int cost; long at; }; static vector<Cand>* REC = nullptr;   // when set, candidates with the target's shape are recorded and rules are not tried
struct Found { bool found = false, solved = false; string prog; long ops = 0; };
static Found solve(const TaskT& t, long budget, bool lib, bool sym, bool joins) {
  const int N = t.in.size(), K = t.ntrain; const char goal = t.out[0].t; OPS = 0; long limit = budget; Found R;
  vector<Ex> E; vector<vector<Val>> C; vector<char> ty; unordered_map<u64, int> seen, train; map<pair<char, int>, vector<int>> B; unordered_map<u64, vector<pair<int, int>>> want;   // want: rest needed after v (side 0) or before v (side 1)
  auto key = [&](const vector<Val>& v, int n) { u64 h = 7; for (int i = 0; i < n; i++) h = hashv(v[i], h); return h; };
  function<string(int)> show = [&](int i) -> string { const Ex& e = E[i]; if (e.op == -1) return "IN" + to_string(e.a[0]); if (e.op == -2) { const Val& v = C[i][0]; if (v.t == 'I') return "#" + to_string(v.i); string s = "'"; for (int x : v.d) s += to_string(x) + "."; return s + "'"; } if (e.op == -3) { string s = Lib[e.a[0]].text, a = show(e.a[1]), o; for (char c : s) if (c == 'X') o += a; else o += c; return o; } if (e.op == -4) return "(each " + S[e.a[0]].name + " " + show(e.a[1]) + ")"; if (e.op == -5) return "(eachitem{" + Lib[e.a[0]].text + "} " + show(e.a[1]) + ")"; string s = "(" + S[e.op].name; for (int a : e.a) s += " " + show(a); return s + ")"; };
  auto finish = [&](const vector<Val>& pred, const string& prog) { R.found = true; R.prog = prog; R.solved = true; for (int i = K; i < N; i++) R.solved &= pred[i] == t.out[i]; R.ops = OPS; return true; };
  // symbol matching: the target has the same shape and one fixed table turns symbols into target symbols
  auto symbols = [&](const vector<Val>& v, int id) { map<int, int> m; vector<Val> p = v; auto walk = [&](const Seq& a, const Seq& b) { if (a.size() != b.size()) return false; for (size_t k = 0; k < a.size(); k++) { auto it = m.emplace(a[k], b[k]).first; if (it->second != b[k]) return false; } return true; };
    for (int i = 0; i < K; i++) { if (goal == 'L') { if (!walk(v[i].d, t.out[i].d)) return false; } else { if (v[i].g.size() != t.out[i].g.size()) return false; for (size_t r = 0; r < v[i].g.size(); r++) if (!walk(v[i].g[r], t.out[i].g[r])) return false; } } if (m.size() < 2) return false; set<int> im; for (auto& q : m) im.insert(q.second); if (im.size() < 2) return false;
    for (int i = K; i < N; i++) { for (int& x : p[i].d) { auto it = m.find(x); if (it == m.end()) return false; x = it->second; } for (auto& r : p[i].g) for (int& x : r) { auto it = m.find(x); if (it == m.end()) return false; x = it->second; } } return finish(p, "(symbols " + show(id) + ")"); };
  auto rules = [&](const vector<Val>& v, int id, int cost) { vector<Seq> t1, t2; int cells = 0; for (int i = 0; i < K; i++) { auto &a = rowsOf(v[i], t1), &b = rowsOf(t.out[i], t2); if (a.size() != b.size()) return false; for (size_t r = 0; r < a.size(); r++) if (a[r].size() != b[r].size() || a[r].size() != a[0].size()) return false; } for (int i = 0; i < N; i++) { auto& a = rowsOf(v[i], t1); for (auto& r : a) { if (r.size() != a[0].size()) return false; cells += r.size(); } } if (!cells) return false; if (REC) { REC->push_back({v, cost, OPS}); return false; }
    map<int, vector<vector<Seq>>> Fea; for (auto& R_ : Rules) { if (cost > R_.depth) continue; if (OPS >= limit) return false; OPS++; for (int f : R_.f) if (!Fea.count(f)) { OPS++; auto& z = Fea[f]; for (int i = 0; i < N; i++) z.push_back(feats(rowsOf(v[i], t1), f)); }
      unordered_map<u64, int> m; set<int> im; bool ok = true; auto k = [&](int i, int r, int c) { u64 h = 3; for (int f : R_.f) h = mixh(h, (u64)(int64_t)Fea[f][i][r][c]); return h; }; for (int i = 0; i < K && ok; i++) { auto& b = rowsOf(t.out[i], t2); for (int r = 0; r < (int)b.size() && ok; r++) for (int c = 0; c < (int)b[r].size(); c++) { auto it = m.emplace(k(i, r, c), b[r][c]).first; im.insert(b[r][c]); if (it->second != b[r][c]) { ok = false; break; } } } if (!ok || im.size() < 2) continue;
      vector<Val> p = v; for (int i = K; i < N && ok; i++) { vector<Seq> o = rowsOf(v[i], t1); for (int r = 0; r < (int)o.size() && ok; r++) for (int c = 0; c < (int)o[r].size(); c++) { auto it = m.find(k(i, r, c)); if (it == m.end()) { ok = false; break; } o[r][c] = it->second; } if (goal == 'G') p[i].g = o; else if (!o.empty()) p[i].d = o[0]; } if (ok) return finish(p, "(rule{" + R_.text + "} " + show(id) + ")"); }
    return false; };
  auto addV = [&](Ex e, vector<Val>& v, char ty_, int cost) -> bool {
    if (!seen.emplace(key(v, N), E.size()).second) return false; int id = E.size(); E.push_back(e); C.push_back(v); ty.push_back(ty_); B[{ty_, cost}].push_back(id);
    if (ty_ != goal) return false; bool hit = true; for (int i = 0; i < K && hit; i++) hit = v[i] == t.out[i]; if (hit) return finish(v, show(id));
    if (sym && goal != 'I') { OPS++; if (symbols(v, id)) return true; }
    if ((REC || !Rules.empty()) && goal != 'I' && rules(v, id, cost)) return true;
    if (joins && goal == 'L') { OPS++; u64 h = key(v, K); train.emplace(h, id); auto w = want.find(h); if (w != want.end()) { auto [o, side] = w->second[0]; vector<Val> p(N); for (int i = 0; i < N; i++) { p[i] = side ? v[i] : C[o][i]; const Seq& q = side ? C[o][i].d : v[i].d; p[i].d.insert(p[i].d.end(), q.begin(), q.end()); } return finish(p, side ? "(cat " + show(id) + " " + show(o) + ")" : "(cat " + show(o) + " " + show(id) + ")"); }
      for (int side = 0; side < 2; side++) { vector<Val> rest(K); bool ok = true, some = false; for (int i = 0; i < K && ok; i++) { const Seq &x = v[i].d, &y = t.out[i].d; ok = x.size() <= y.size() && (side ? equal(x.rbegin(), x.rend(), y.rbegin()) : equal(x.begin(), x.end(), y.begin())); if (!ok) break; some |= !x.empty(); rest[i] = side ? L(Seq(y.begin(), y.end() - x.size())) : L(Seq(y.begin() + x.size(), y.end())); } if (ok && some) { u64 r = key(rest, K); want[r].push_back({id, side}); auto f = train.find(r); if (f != train.end()) { int b = f->second; vector<Val> p(N); for (int i = 0; i < N; i++) { p[i] = side ? C[b][i] : v[i]; const Seq& q = side ? v[i].d : C[b][i].d; p[i].d.insert(p[i].d.end(), q.begin(), q.end()); } return finish(p, side ? "(cat " + show(b) + " " + show(id) + ")" : "(cat " + show(id) + " " + show(b) + ")"); } } } }
    return false; };
  for (size_t k = 0; k < t.in[0].size(); k++) { vector<Val> v; for (int i = 0; i < N; i++) v.push_back(t.in[i][k]); if (addV({-1, {(int)k}}, v, v[0].t, 1)) return R; }
  for (int x : {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}) { vector<Val> v(N, I(x)); if (addV({-2, {x}}, v, 'I', x < 3 ? 2 : 4)) return R; }
  for (auto& c : t.consts) { vector<Val> v(N, c); if (addV({-2, {}}, v, c.t, 3)) return R; if (c.t == 'L' && c.d.size() == 1) { vector<Val> w(N, I(c.d[0])); if (addV({-2, {}}, w, 'I', 3)) return R; } }
  const size_t CAP = 400000; auto done = [&] { return OPS >= limit || E.size() > CAP; }; size_t cells = 0;
  for (int c = 2; c <= 60 && !done(); c++) {
    for (int s = 0; s < (int)S.size() && !done(); s++) { const string& g = S[s].sig; const int n = g.size() - 2, left = c - Price[s]; if (left < n) continue; vector<int> a(n); function<bool(int, int)> rec = [&](int k, int rem) -> bool { if (k == n) { if (rem) return false; vector<Val> v(N); Val x[3]; for (int i = 0; i < N; i++) { for (int j = 0; j < n; j++) x[j] = C[a[j]][i]; if (!apply(s, x, v[i])) return false; } for (auto& q : v) cells += q.d.size() + 1; return addV({s, a}, v, g.back(), c); } for (int cc = k == n - 1 ? rem : 1; cc <= rem - (n - 1 - k); cc++) { auto it = B.find({g[k], cc}); if (it == B.end()) continue; const size_t m = it->second.size(); for (size_t q = 0; q < m; q++) { if (done()) return false; a[k] = B[{g[k], cc}][q]; if (rec(k + 1, rem - cc)) return true; } } return false; }; if (rec(0, left)) return R;
      if (n == 1 && g[0] == 'L' && g.back() != 'G') { auto it = B.find({'G', left - 1}); if (it != B.end()) { auto ids = it->second; for (int id : ids) { if (done()) break; vector<Val> v(N); bool ok = true; for (int i = 0; i < N && ok; i++) ok = each(C[id][i], v[i], g.back(), [&](const Val& r, Val& y) { return apply(s, &r, y); }); if (ok && addV({-4, {s, id}}, v, v[0].t, c)) return R; } } } }
    if (lib) for (int m = 0; m < (int)Lib.size() && !done(); m++) { const Item& M = Lib[m]; auto it = B.find({M.from, c - M.price}); if (it != B.end()) { auto ids = it->second; for (int id : ids) { if (done()) break; vector<Val> v(N); bool ok = true; for (int i = 0; i < N && ok; i++) ok = runItem(M, C[id][i], v[i]); if (ok && addV({-3, {m, id}}, v, M.to, c)) return R; } }
      if (M.from == 'L') { it = B.find({'G', c - M.price - 1}); if (it != B.end()) { auto ids = it->second; for (int id : ids) { if (done()) break; vector<Val> v(N); bool ok = M.to != 'G'; for (int i = 0; i < N && ok; i++) ok = each(C[id][i], v[i], M.to, [&](const Val& r, Val& y) { return runItem(M, r, y); }); if (ok && addV({-5, {m, id}}, v, v[0].t, c)) return R; } } } } }
  R.ops = OPS; return R; }
#ifndef LIB
int main(int c, char** v) { if (c < 5) return 2; steps(); Price.assign(S.size(), 3); string parts = v[4]; auto on = [&](char x) { return parts.find(x) != string::npos; };
  if (strcmp(v[2], "-")) { ifstream z(v[2]); string l; while (getline(z, l)) { stringstream q(l); string k; q >> k; if (k == "price" && on('c')) { string n; int p; q >> n >> p; Price[ID.at(n)] = p; } else if (k == "rule" && on('r')) { Rule m; q >> m.depth; string w; while (q >> w) { auto p = find(FN.begin(), FN.end(), w); if (p == FN.end()) throw runtime_error("no feature " + w); m.f.push_back(p - FN.begin()); m.text += (m.text.empty() ? "" : " ") + w; } Rules.push_back(m); } else if (k == "item" && on('l')) { Item m; q >> m.price >> m.from; getline(q, m.text); m.text = m.text.substr(1); size_t p = 0; int id; m.to = build(m.text, p, m, id); Lib.push_back(m); } } }
  auto T = readTasks(v[1]); int first = c > 5 ? atoi(v[5]) : 0, stride = c > 6 ? atoi(v[6]) : 1;
  for (size_t i = first; i < T.size(); i += stride) { Found r = solve(T[i], atol(v[3]), on('l'), on('s'), on('j')); printf("task %s %s %s solved=%d found=%d ops=%ld prog=%s\n", T[i].bench.c_str(), T[i].name.c_str(), T[i].fam.c_str(), r.solved, r.found, r.ops, r.prog.c_str()); fflush(stdout); } }
#endif
