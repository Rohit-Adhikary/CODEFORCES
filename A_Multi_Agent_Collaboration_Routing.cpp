#include <bits/stdc++.h>
using namespace std;

struct FastIn {
 static const int SZ = 1 << 20;
 char buf[SZ];
 int p = 0, len = 0;
 inline int gc() {
  if (p >= len) {
   len = fread(buf, 1, SZ, stdin);
   p = 0;
   if (!len) return EOF;
  }
  return (unsigned char)buf[p++];
 }
 long long read_ll() {
  int c = gc();
  while (c != EOF && c <= ' ') c = gc();
  long long x = 0;
  while (c >= '0' && c <= '9') {
   x = x * 10 + (c - '0');
   c = gc();
  }
  return x;
 }
 long long read_s3() {
  int c = gc();
  while (c != EOF && c <= ' ') c = gc();
  long long x = 0;
  while (c >= '0' && c <= '9') {
   x = x * 10 + (c - '0');
   c = gc();
  }
  x *= 1000;
  if (c == '.') {
   c = gc();
   long long m = 100;
   while (c >= '0' && c <= '9') {
    x += (c - '0') * m;
    m /= 10;
    c = gc();
   }
  }
  return x;
 }
};

struct RNG {
 uint64_t s;
 RNG(uint64_t seed = 88172645463325252ULL) : s(seed) {}
 inline uint64_t next() {
  s ^= s << 7;
  s ^= s >> 9;
  return s;
 }
 inline int next_int(int n) {
  return (int)(next() % (uint64_t)n);
 }
 inline int range(int l, int r) {
  return l + next_int(r - l + 1);
 }
 inline double next_double() {
  return (next() >> 11) * (1.0 / 9007199254740992.0);
 }
};

const int MAXN = 505;
int N, M;
long long L0, B;
long long Q_int[MAXN], O[MAXN], p_in[MAXN], p_out[MAXN];
int S_int[MAXN][MAXN], R_int[MAXN][MAXN];
int l_orig[MAXN], r_orig[MAXN];
int l_bnd[MAXN], r_bnd[MAXN];
vector<int> out_nbr[MAXN], in_nbr[MAXN];
bitset<MAXN> anc[MAXN], desc[MAXN];
vector<int> topo;
long long C0 = 0, Q_total_int = 0;

struct State {
 int pi[MAXN];
 int pos[MAXN];
 long long prefP[MAXN], prefO[MAXN];
 long long G_int, E_int, Cost;
 double obj;

 inline double eval_obj(long long g, long long e, long long c) const {
  long long qg = Q_total_int + g;
  if (qg > 0) {
   return log((double)qg) - (double)c / (double)B - 2e-6 * (double)e;
  }
  return -1e9 - (double)c / (double)B - 2e-6 * (double)e;
 }

 void recompute() {
  prefP[0] = 0;
  prefO[0] = 0;
  G_int = 0;
  E_int = 0;
  Cost = C0;
  for (int k = 1; k <= N; ++k) {
   int u = pi[k];
   pos[u] = k;
   Cost += prefO[k - 1] * p_in[u];
   prefP[k] = prefP[k - 1] + p_in[u];
   prefO[k] = prefO[k - 1] + O[u];
   if (k > 1) {
    G_int += S_int[pi[k - 1]][u];
    E_int += R_int[pi[k - 1]][u];
   }
  }
  obj = eval_obj(G_int, E_int, Cost);
 }

 void update_range(int L, int R) {
  for (int k = L; k <= R; ++k) {
   int u = pi[k];
   pos[u] = k;
   prefP[k] = prefP[k - 1] + p_in[u];
   prefO[k] = prefO[k - 1] + O[u];
  }
 }

 inline void delta_swap(int p, int q, long long &dG, long long &dE, long long &dCost) const {
  int x = pi[p], y = pi[q];
  dG = 0;
  dE = 0;
  if (q == p + 1) {
   if (p > 1) {
    int prv = pi[p - 1];
    dG += S_int[prv][y] - S_int[prv][x];
    dE += R_int[prv][y] - R_int[prv][x];
   }
   dG += S_int[y][x] - S_int[x][y];
   dE += R_int[y][x] - R_int[x][y];
   if (q < N) {
    int nxt = pi[q + 1];
    dG += S_int[x][nxt] - S_int[y][nxt];
    dE += R_int[x][nxt] - R_int[y][nxt];
   }
   dCost = O[y] * p_in[x] - O[x] * p_in[y];
  } else {
   if (p > 1) {
    int prv = pi[p - 1];
    dG += S_int[prv][y] - S_int[prv][x];
    dE += R_int[prv][y] - R_int[prv][x];
   }
   {
    int nxt = pi[p + 1];
    dG += S_int[y][nxt] - S_int[x][nxt];
    dE += R_int[y][nxt] - R_int[x][nxt];
   }
   {
    int prv = pi[q - 1];
    dG += S_int[prv][x] - S_int[prv][y];
    dE += R_int[prv][x] - R_int[prv][y];
   }
   if (q < N) {
    int nxt = pi[q + 1];
    dG += S_int[x][nxt] - S_int[y][nxt];
    dE += R_int[x][nxt] - R_int[y][nxt];
   }
   long long PM = prefP[q - 1] - prefP[p];
   long long OM = prefO[q - 1] - prefO[p];
   dCost = (O[y] - O[x]) * PM - (p_in[y] - p_in[x]) * OM + (O[y] * p_in[x] - O[x] * p_in[y]);
  }
 }

 void apply_swap(int p, int q, long long dG, long long dE, long long dCost) {
  std::swap(pi[p], pi[q]);
  update_range(p, q);
  G_int += dG;
  E_int += dE;
  Cost += dCost;
  obj = eval_obj(G_int, E_int, Cost);
 }

 inline void delta_equal_block_swap(int a, int b, int L, long long &dG, long long &dE, long long &dCost) const {
  if (b == a + L) {
   delta_block_swap(a, a + L - 1, b + L - 1, dG, dE, dCost);
   return;
  }
  int xa = pi[a], xb = pi[a + L - 1];
  int ya = pi[b], yb = pi[b + L - 1];
  dG = 0;
  dE = 0;
  if (a > 1) {
   int prv = pi[a - 1];
   dG += S_int[prv][ya] - S_int[prv][xa];
   dE += R_int[prv][ya] - R_int[prv][xa];
  }
  {
   int nxt = pi[a + L];
   dG += S_int[yb][nxt] - S_int[xb][nxt];
   dE += R_int[yb][nxt] - R_int[xb][nxt];
  }
  {
   int prv = pi[b - 1];
   dG += S_int[prv][xa] - S_int[prv][ya];
   dE += R_int[prv][xa] - R_int[prv][ya];
  }
  if (b + L - 1 < N) {
   int nxt = pi[b + L];
   dG += S_int[xb][nxt] - S_int[yb][nxt];
   dE += R_int[xb][nxt] - R_int[yb][nxt];
  }
  long long PX = prefP[a + L - 1] - prefP[a - 1];
  long long OX = prefO[a + L - 1] - prefO[a - 1];
  long long PY = prefP[b + L - 1] - prefP[b - 1];
  long long OY = prefO[b + L - 1] - prefO[b - 1];
  long long PM = prefP[b - 1] - prefP[a + L - 1];
  long long OM = prefO[b - 1] - prefO[a + L - 1];
  dCost = (OY - OX) * PM - (PY - PX) * OM + (OY * PX - OX * PY);
 }

 void apply_equal_block_swap(int a, int b, int L, long long dG, long long dE, long long dCost) {
  for (int i = 0; i < L; ++i) std::swap(pi[a + i], pi[b + i]);
  update_range(a, b + L - 1);
  G_int += dG;
  E_int += dE;
  Cost += dCost;
  obj = eval_obj(G_int, E_int, Cost);
 }

 inline void delta_block_swap(int l1, int r1, int r2, long long &dG, long long &dE, long long &dCost) const {
  int l2 = r1 + 1;
  dG = 0;
  dE = 0;
  if (l1 > 1) {
   int prv = pi[l1 - 1];
   dG += S_int[prv][pi[l2]] - S_int[prv][pi[l1]];
   dE += R_int[prv][pi[l2]] - R_int[prv][pi[l1]];
  }
  dG += S_int[pi[r2]][pi[l1]] - S_int[pi[r1]][pi[l2]];
  dE += R_int[pi[r2]][pi[l1]] - R_int[pi[r1]][pi[l2]];
  if (r2 < N) {
   int nxt = pi[r2 + 1];
   dG += S_int[pi[r1]][nxt] - S_int[pi[r2]][nxt];
   dE += R_int[pi[r1]][nxt] - R_int[pi[r2]][nxt];
  }
  long long PX = prefP[r1] - prefP[l1 - 1];
  long long OX = prefO[r1] - prefO[l1 - 1];
  long long PY = prefP[r2] - prefP[r1];
  long long OY = prefO[r2] - prefO[r1];
  dCost = OY * PX - PY * OX;
 }

 void apply_block_swap(int l1, int r1, int r2, long long dG, long long dE, long long dCost) {
  std::rotate(pi + l1, pi + r1 + 1, pi + r2 + 1);
  update_range(l1, r2);
  G_int += dG;
  E_int += dE;
  Cost += dCost;
  obj = eval_obj(G_int, E_int, Cost);
 }

 void delta_rev(int a, int b, long long &dG, long long &dE, long long &dCost) const {
  dG = 0;
  dE = 0;
  if (a > 1) {
   int prv = pi[a - 1];
   dG += S_int[prv][pi[b]] - S_int[prv][pi[a]];
   dE += R_int[prv][pi[b]] - R_int[prv][pi[a]];
  }
  if (b < N) {
   int nxt = pi[b + 1];
   dG += S_int[pi[a]][nxt] - S_int[pi[b]][nxt];
   dE += R_int[pi[a]][nxt] - R_int[pi[b]][nxt];
  }
  dCost = 0;
  for (int k = a; k <= b; ++k) {
   if (k < b) {
    dG += S_int[pi[k + 1]][pi[k]] - S_int[pi[k]][pi[k + 1]];
    dE += R_int[pi[k + 1]][pi[k]] - R_int[pi[k]][pi[k + 1]];
   }
   long long p_bef = prefP[k - 1] - prefP[a - 1];
   long long p_aft = prefP[b] - prefP[k];
   dCost += O[pi[k]] * (p_bef - p_aft);
  }
 }

 void apply_rev(int a, int b, long long dG, long long dE, long long dCost) {
  std::reverse(pi + a, pi + b + 1);
  update_range(a, b);
  G_int += dG;
  E_int += dE;
  Cost += dCost;
  obj = eval_obj(G_int, E_int, Cost);
 }

 bool is_valid_hard() const {
  static int seen[MAXN];
  for (int i = 1; i <= N; ++i) seen[i] = 0;
  for (int k = 1; k <= N; ++k) {
   int u = pi[k];
   if (u < 1 || u > N || seen[u]) return false;
   seen[u] = k;
   if (k < l_orig[u] || k > r_orig[u]) return false;
  }
  for (int u = 1; u <= N; ++u) {
   for (int v : out_nbr[u]) {
    if (seen[u] >= seen[v]) return false;
   }
  }
  return Cost <= B;
 }
};

bool check_swap_valid(const State &st, int p, int q) {
 int x = st.pi[p], y = st.pi[q];
 if (q < l_bnd[x] || q > r_bnd[x] || p < l_bnd[y] || p > r_bnd[y]) return false;
 for (int v : out_nbr[x]) {
  if (st.pos[v] <= q) return false;
 }
 for (int u : in_nbr[y]) {
  if (st.pos[u] >= p) return false;
 }
 return true;
}

bool check_equal_block_swap_valid(const State &st, int a, int b, int L) {
 for (int i = 0; i < L; ++i) {
  int u = st.pi[a + i], v = st.pi[b + i];
  if (b + i < l_bnd[u] || b + i > r_bnd[u] || a + i < l_bnd[v] || a + i > r_bnd[v]) return false;
 }
 int b_end = b + L - 1;
 for (int i = 0; i < L; ++i) {
  int u = st.pi[a + i];
  for (int v : out_nbr[u]) {
   if (st.pos[v] <= b_end) return false;
  }
  int w = st.pi[b + i];
  for (int z : in_nbr[w]) {
   if (st.pos[z] >= a) return false;
  }
 }
 return true;
}

bool check_block_swap_valid(const State &st, int l1, int r1, int r2) {
 int l2 = r1 + 1;
 int lx = r1 - l1 + 1;
 int ly = r2 - l2 + 1;
 for (int k = l1; k <= r1; ++k) {
  int u = st.pi[k];
  if (k + ly > r_bnd[u] || k + ly < l_bnd[u]) return false;
 }
 for (int k = l2; k <= r2; ++k) {
  int v = st.pi[k];
  if (k - lx < l_bnd[v] || k - lx > r_bnd[v]) return false;
 }
 if (lx <= ly) {
  for (int k = l1; k <= r1; ++k) {
   int u = st.pi[k];
   for (int v : out_nbr[u]) {
    if (st.pos[v] <= r2) return false;
   }
  }
 } else {
  for (int k = l2; k <= r2; ++k) {
   int v = st.pi[k];
   for (int u : in_nbr[v]) {
    if (st.pos[u] >= l1) return false;
   }
  }
 }
 return true;
}

bool check_rev_valid(const State &st, int a, int b) {
 for (int k = a; k <= b; ++k) {
  int u = st.pi[k];
  int np = a + b - k;
  if (np < l_bnd[u] || np > r_bnd[u]) return false;
  for (int v : out_nbr[u]) {
   if (st.pos[v] <= b) return false;
  }
 }
 return true;
}

void tighten_intervals() {
 for (int i = 1; i <= N; ++i) {
  l_bnd[i] = l_orig[i];
  r_bnd[i] = r_orig[i];
 }
 vector<int> indeg(N + 1, 0);
 for (int u = 1; u <= N; ++u) {
  for (int v : out_nbr[u]) indeg[v]++;
 }
 queue<int> q;
 for (int i = 1; i <= N; ++i) {
  if (indeg[i] == 0) q.push(i);
 }
 topo.clear();
 while (!q.empty()) {
  int u = q.front();
  q.pop();
  topo.push_back(u);
  for (int v : out_nbr[u]) {
   if (--indeg[v] == 0) q.push(v);
  }
 }
 for (int u : topo) {
  for (int v : out_nbr[u]) {
   anc[v] |= anc[u];
   anc[v].set(u);
  }
 }
 for (int idx = N - 1; idx >= 0; --idx) {
  int u = topo[idx];
  for (int v : out_nbr[u]) {
   desc[u] |= desc[v];
   desc[u].set(v);
  }
 }

 bitset<MAXN> all_nodes;
 for (int i = 1; i <= N; ++i) all_nodes.set(i);

 for (int pass = 0; pass < 20; ++pass) {
  bool changed = false;
  for (int u : topo) {
   for (int v : out_nbr[u]) {
    if (l_bnd[v] < l_bnd[u] + 1) {
     l_bnd[v] = l_bnd[u] + 1;
     changed = true;
    }
   }
  }
  for (int idx = N - 1; idx >= 0; --idx) {
   int u = topo[idx];
   for (int v : out_nbr[u]) {
    if (r_bnd[u] > r_bnd[v] - 1) {
     r_bnd[u] = r_bnd[v] - 1;
     changed = true;
    }
   }
  }
  vector<int> vals;
  for (int u = 1; u <= N; ++u) {
   vals.clear();
   for (int w = 1; w <= N; ++w) {
    if (desc[u].test(w)) vals.push_back(r_bnd[w]);
   }
   if (!vals.empty()) {
    sort(vals.begin(), vals.end());
    for (int k = 0; k < (int)vals.size(); ++k) {
     if (r_bnd[u] > vals[k] - (k + 1)) {
      r_bnd[u] = vals[k] - (k + 1);
      changed = true;
     }
    }
   }
   vals.clear();
   for (int w = 1; w <= N; ++w) {
    if (anc[u].test(w)) vals.push_back(l_bnd[w]);
   }
   if (!vals.empty()) {
    sort(vals.rbegin(), vals.rend());
    for (int k = 0; k < (int)vals.size(); ++k) {
     if (l_bnd[u] < vals[k] + (k + 1)) {
      l_bnd[u] = vals[k] + (k + 1);
      changed = true;
     }
    }
   }
  }

  vector<bitset<MAXN>> r_le(N + 1), r_ge(N + 1), l_le(N + 1), l_ge(N + 1);
  vector<vector<int>> by_r(N + 1);
  for (int i = 1; i <= N; ++i) {
   by_r[r_bnd[i]].push_back(i);
   for (int d = r_bnd[i]; d <= N; ++d) r_le[d].set(i);
   for (int a = 1; a <= r_bnd[i]; ++a) r_ge[a].set(i);
   for (int d = l_bnd[i]; d <= N; ++d) l_le[d].set(i);
   for (int a = 1; a <= l_bnd[i]; ++a) l_ge[a].set(i);
  }
  for (int a = 1; a <= N; ++a) {
   bitset<MAXN> in_win, anc_in, desc_in;
   int cnt = 0;
   for (int d = a; d <= N; ++d) {
    for (int w : by_r[d]) {
     if (l_bnd[w] >= a) {
      in_win.set(w);
      cnt++;
      anc_in |= anc[w];
      desc_in |= desc[w];
     }
    }
    if (cnt == d - a + 1) {
     bitset<MAXN> out_win = (~in_win) & all_nodes;
     bitset<MAXN> must_left = (anc_in | r_le[d]) & out_win & r_ge[a];
     if (must_left.any()) {
      for (int u = 1; u <= N; ++u) {
       if (must_left.test(u)) {
        int old_r = r_bnd[u];
        int new_r = a - 1;
        if (new_r < old_r) {
         r_bnd[u] = new_r;
         for (int k = new_r + 1; k <= old_r; ++k) r_ge[k].reset(u);
         for (int k = new_r; k < old_r; ++k) r_le[k].set(u);
         changed = true;
        }
       }
      }
     }
     bitset<MAXN> must_right = (desc_in | l_ge[a]) & out_win & l_le[d];
     if (must_right.any()) {
      for (int u = 1; u <= N; ++u) {
       if (must_right.test(u)) {
        int old_l = l_bnd[u];
        int new_l = d + 1;
        if (new_l > old_l) {
         l_bnd[u] = new_l;
         for (int k = old_l; k < new_l; ++k) l_le[k].reset(u);
         for (int k = old_l + 1; k <= new_l; ++k) l_ge[k].set(u);
         changed = true;
        }
       }
      }
     }
    }
   }
  }
  if (!changed) break;
 }
}

bool can_edf_finish(int start_k, const int *base_indeg, const char *base_done) {
 static int indeg[MAXN];
 static char pushed[MAXN];
 static int by_l[MAXN], nxt_l[MAXN];
 int n_rem = N - start_k + 1;
 if (n_rem <= 0) return true;
 for (int i = 1; i <= N; ++i) {
  indeg[i] = base_indeg[i];
  pushed[i] = base_done[i];
  by_l[i] = 0;
 }
 typedef pair<int, int> P;
 priority_queue<P, vector<P>, greater<P>> pq;
 for (int u = 1; u <= N; ++u) {
  if (!pushed[u] && indeg[u] == 0) {
   if (l_bnd[u] <= start_k) {
    pq.push({r_bnd[u], u});
    pushed[u] = 1;
   } else {
    nxt_l[u] = by_l[l_bnd[u]];
    by_l[l_bnd[u]] = u;
   }
  }
 }
 for (int k = start_k; k <= N; ++k) {
  int cur = by_l[k];
  while (cur) {
   int nx = nxt_l[cur];
   if (!pushed[cur]) {
    pq.push({r_bnd[cur], cur});
    pushed[cur] = 1;
   }
   cur = nx;
  }
  if (pq.empty()) return false;
  auto [ru, u] = pq.top();
  pq.pop();
  if (ru < k) return false;
  for (int v : out_nbr[u]) {
   if (--indeg[v] == 0 && !pushed[v]) {
    if (l_bnd[v] <= k) {
     pq.push({r_bnd[v], v});
     pushed[v] = 1;
    } else {
     nxt_l[v] = by_l[l_bnd[v]];
     by_l[l_bnd[v]] = v;
    }
   }
  }
 }
 return true;
}

bool edf_construct(int mode, double wR, double wC, RNG &rng, State &st) {
 int indeg[MAXN];
 char done[MAXN];
 for (int i = 1; i <= N; ++i) {
  indeg[i] = (int)in_nbr[i].size();
  done[i] = 0;
 }
 int prev_u = 0;
 for (int k = 1; k <= N; ++k) {
  vector<int> cands;
  for (int u = 1; u <= N; ++u) {
   if (!done[u] && indeg[u] == 0 && l_bnd[u] <= k) {
    if (r_bnd[u] < k) return false;
    cands.push_back(u);
   }
  }
  if (cands.empty()) return false;

  if (mode == 0) {
   sort(cands.begin(), cands.end(), [&](int a, int b) {
    if (r_bnd[a] != r_bnd[b]) return r_bnd[a] < r_bnd[b];
    return O[a] * p_in[b] < O[b] * p_in[a];
   });
  } else if (mode == 1) {
   sort(cands.begin(), cands.end(), [&](int a, int b) {
    return O[a] * p_in[b] < O[b] * p_in[a];
   });
  } else if (mode == 2) {
   sort(cands.begin(), cands.end(), [&](int a, int b) {
    double sa = (prev_u ? (S_int[prev_u][a] - wR * R_int[prev_u][a]) : 0.0) - wC * ((double)O[a] / (double)p_in[a]);
    double sb = (prev_u ? (S_int[prev_u][b] - wR * R_int[prev_u][b]) : 0.0) - wC * ((double)O[b] / (double)p_in[b]);
    return sa > sb;
   });
  } else {
   vector<pair<double, int>> sc;
   sc.reserve(cands.size());
   for (int u : cands) {
    double val = (double)r_bnd[u] + rng.next_double() * 2.5;
    sc.push_back({val, u});
   }
   sort(sc.begin(), sc.end());
   for (int i = 0; i < (int)cands.size(); ++i) cands[i] = sc[i].second;
  }

  int picked = -1;
  if (mode == 0 || mode == 3) {
   picked = cands[0];
  } else {
   int tries = 0;
   for (int u : cands) {
    if (++tries > 16) {
     int min_r = N + 1, best_u = -1;
     for (int w : cands) {
      if (r_bnd[w] < min_r) {
       min_r = r_bnd[w];
       best_u = w;
      }
     }
     picked = best_u;
     break;
    }
    done[u] = 1;
    for (int v : out_nbr[u]) indeg[v]--;
    if (can_edf_finish(k + 1, indeg, done)) {
     picked = u;
     for (int v : out_nbr[u]) indeg[v]++;
     done[u] = 0;
     break;
    }
    for (int v : out_nbr[u]) indeg[v]++;
    done[u] = 0;
   }
   if (picked == -1) return false;
  }

  st.pi[k] = picked;
  done[picked] = 1;
  for (int v : out_nbr[picked]) indeg[v]--;
  prev_u = picked;
 }
 st.recompute();
 return true;
}

long long calc_int_viol(const State &st) {
 long long viol = 0;
 for (int k = 1; k <= N; ++k) {
  int u = st.pi[k];
  if (k < l_bnd[u]) viol += l_bnd[u] - k;
  else if (k > r_bnd[u]) viol += k - r_bnd[u];
 }
 return viol;
}

bool repair_intervals_sa(State &st, RNG &rng) {
 for (int i = 1; i <= N; ++i) st.pi[i] = topo[i - 1];
 st.recompute();
 long long viol = calc_int_viol(st);
 if (viol == 0) return true;

 double T = 2.0;
 for (int iter = 0; iter < 500000 && viol > 0; ++iter) {
  if ((iter & 4095) == 0) {
   T = max(0.05, T * 0.96);
  }
  int p = rng.range(1, N);
  int x = st.pi[p];
  int min_p = 1, max_p = N;
  for (int u : in_nbr[x]) min_p = max(min_p, st.pos[u] + 1);
  for (int v : out_nbr[x]) max_p = min(max_p, st.pos[v] - 1);
  if (min_p >= max_p) continue;
  int q = rng.range(min_p, max_p);
  if (q == p) continue;

  long long dv = 0;
  auto item_viol = [&](int u, int k) -> long long {
   if (k < l_bnd[u]) return l_bnd[u] - k;
   if (k > r_bnd[u]) return k - r_bnd[u];
   return 0;
  };
  if (q < p) {
   dv += item_viol(x, q) - item_viol(x, p);
   for (int k = q; k < p; ++k) {
    dv += item_viol(st.pi[k], k + 1) - item_viol(st.pi[k], k);
   }
  } else {
   dv += item_viol(x, q) - item_viol(x, p);
   for (int k = p + 1; k <= q; ++k) {
    dv += item_viol(st.pi[k], k - 1) - item_viol(st.pi[k], k);
   }
  }
  if (dv <= 0 || rng.next_double() < exp(-(double)dv / T)) {
   if (q < p) {
    rotate(st.pi + q, st.pi + p, st.pi + p + 1);
    st.update_range(q, p);
   } else {
    rotate(st.pi + p, st.pi + p + 1, st.pi + q + 1);
    st.update_range(p, q);
   }
   viol += dv;
  }
 }
 st.recompute();
 return viol == 0;
}

void minimize_cost_sa(State &st, RNG &rng, double time_limit_sec, chrono::steady_clock::time_point start_tp) {
 State best = st;
 double T = max(1.0, (double)B * 0.02);
 for (int iter = 0; iter < 500000; ++iter) {
  if ((iter & 2047) == 0) {
   if (best.Cost <= B && iter > 10000) break;
   double el = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
   if (el > time_limit_sec * 0.6) break;
   T = max(1.0, T * 0.97);
  }
  int mv = rng.next_int(100);
  if (mv < 55) {
   int p = rng.range(1, N);
   int x = st.pi[p];
   int min_p = l_bnd[x], max_p = r_bnd[x];
   for (int u : in_nbr[x]) min_p = max(min_p, st.pos[u] + 1);
   for (int v : out_nbr[x]) max_p = min(max_p, st.pos[v] - 1);
   if (min_p >= max_p) continue;
   int q = rng.range(min_p, max_p);
   if (q == p) continue;
   int l1, r1, r2;
   if (q < p) { l1 = q; r1 = p - 1; r2 = p; }
   else { l1 = p; r1 = p; r2 = q; }
   if (!check_block_swap_valid(st, l1, r1, r2)) continue;
   long long dG, dE, dCost;
   st.delta_block_swap(l1, r1, r2, dG, dE, dCost);
   if (dCost <= 0 || rng.next_double() < exp(-(double)dCost / T)) {
    st.apply_block_swap(l1, r1, r2, dG, dE, dCost);
    if (st.Cost < best.Cost) best = st;
   }
  } else if (mv < 85 && N >= 2) {
   int p = rng.range(1, N);
   int q = rng.range(1, N);
   if (p == q) continue;
   if (p > q) swap(p, q);
   if (!check_swap_valid(st, p, q)) continue;
   long long dG, dE, dCost;
   st.delta_swap(p, q, dG, dE, dCost);
   if (dCost <= 0 || rng.next_double() < exp(-(double)dCost / T)) {
    st.apply_swap(p, q, dG, dE, dCost);
    if (st.Cost < best.Cost) best = st;
   }
  } else if (N >= 3) {
   int L = rng.range(2, min(8, N - 1));
   int a = rng.range(1, N - L + 1);
   int b = a + L - 1;
   int l1, r1, r2;
   if (rng.next_int(2) && a > 1) {
    int q = rng.range(1, a - 1);
    l1 = q; r1 = a - 1; r2 = b;
   } else if (b < N) {
    int r = rng.range(b + 1, N);
    l1 = a; r1 = b; r2 = r;
   } else continue;
   if (!check_block_swap_valid(st, l1, r1, r2)) continue;
   long long dG, dE, dCost;
   st.delta_block_swap(l1, r1, r2, dG, dE, dCost);
   if (dCost <= 0 || rng.next_double() < exp(-(double)dCost / T)) {
    st.apply_block_swap(l1, r1, r2, dG, dE, dCost);
    if (st.Cost < best.Cost) best = st;
   }
  }
 }
 if (best.Cost > B) {
  State soft = best;
  long long viol = calc_int_viol(soft);
  double W_viol = max(1.0, (double)B * 0.05);
  double cur_pen = (double)soft.Cost + W_viol * (double)viol;
  T = max(1.0, (double)B * 0.02);
  auto item_viol = [&](int u, int k) -> long long {
   if (k < l_bnd[u]) return l_bnd[u] - k;
   if (k > r_bnd[u]) return k - r_bnd[u];
   return 0;
  };
  for (int iter = 0; iter < 500000; ++iter) {
   if ((iter & 2047) == 0) {
    if (best.Cost <= B) break;
    double el = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
    if (el > time_limit_sec) break;
    T = max(1.0, T * 0.97);
    if (iter > 150000) W_viol = max(W_viol, (double)B * 0.25);
    cur_pen = (double)soft.Cost + W_viol * (double)viol;
   }
   int p = rng.range(1, N);
   int x = soft.pi[p];
   int min_p = 1, max_p = N;
   for (int u : in_nbr[x]) min_p = max(min_p, soft.pos[u] + 1);
   for (int v : out_nbr[x]) max_p = min(max_p, soft.pos[v] - 1);
   if (min_p >= max_p) continue;
   int q = rng.range(min_p, max_p);
   if (q == p) continue;
   long long dv = item_viol(x, q) - item_viol(x, p);
   if (q < p) {
    for (int k = q; k < p; ++k) dv += item_viol(soft.pi[k], k + 1) - item_viol(soft.pi[k], k);
   } else {
    for (int k = p + 1; k <= q; ++k) dv += item_viol(soft.pi[k], k - 1) - item_viol(soft.pi[k], k);
   }
   int l1 = (q < p) ? q : p;
   int r1 = (q < p) ? (p - 1) : p;
   int r2 = (q < p) ? p : q;
   long long dG, dE, dCost;
   soft.delta_block_swap(l1, r1, r2, dG, dE, dCost);
   double np = (double)(soft.Cost + dCost) + W_viol * (double)(viol + dv);
   if (np <= cur_pen || rng.next_double() < exp((cur_pen - np) / T)) {
    soft.apply_block_swap(l1, r1, r2, dG, dE, dCost);
    viol += dv;
    cur_pen = np;
    if (viol == 0 && soft.Cost < best.Cost) best = soft;
   }
  }
 }
 st = best;
}

vector<int> cand_next[MAXN], cand_prev[MAXN];

void build_candidates(long long cur_G_int) {
 double wR = 2e-6 * (double)(Q_total_int + cur_G_int);
 for (int i = 1; i <= N; ++i) {
  cand_next[i].clear();
  cand_prev[i].clear();
  vector<pair<double, int>> nxt, prv;
  for (int j = 1; j <= N; ++j) {
   if (i == j) continue;
   if (!anc[i].test(j)) {
    int lo = max(l_bnd[i], l_bnd[j] - 1);
    int hi = min(r_bnd[i], r_bnd[j] - 1);
    if (lo <= hi) {
     double sc = (double)S_int[i][j] - wR * (double)R_int[i][j];
     nxt.push_back({sc, j});
    }
   }
   if (!anc[j].test(i)) {
    int lo = max(l_bnd[j], l_bnd[i] - 1);
    int hi = min(r_bnd[j], r_bnd[i] - 1);
    if (lo <= hi) {
     double sc = (double)S_int[j][i] - wR * (double)R_int[j][i];
     prv.push_back({sc, j});
    }
   }
  }
  sort(nxt.rbegin(), nxt.rend());
  sort(prv.rbegin(), prv.rend());
  int lim = min(32, (int)nxt.size());
  for (int k = 0; k < lim; ++k) cand_next[i].push_back(nxt[k].second);
  lim = min(32, (int)prv.size());
  for (int k = 0; k < lim; ++k) cand_prev[i].push_back(prv[k].second);
 }
}

void local_polish(State &st, RNG &rng) {
 if (N <= 1) return;
 vector<int> order(N);
 iota(order.begin(), order.end(), 1);
 int min_pred[MAXN], max_succ[MAXN];

 auto recompute_pm = [&]() {
  for (int u = 1; u <= N; ++u) {
   int mp = 0;
   for (int p : in_nbr[u]) mp = max(mp, st.pos[p]);
   min_pred[u] = mp;
   int ms = N + 1;
   for (int s : out_nbr[u]) ms = min(ms, st.pos[s]);
   max_succ[u] = ms;
  }
 };

 for (int round = 0; round < 6; ++round) {
  bool improved = false;

  shuffle(order.begin(), order.end(), mt19937_64(rng.next()));
  recompute_pm();
  for (int x : order) {
   int p = st.pos[x];
   int best_q = p;
   double best_obj = st.obj;
   long long best_dG = 0, best_dE = 0, best_dC = 0;

   int lim_l = max(l_bnd[x], min_pred[x] + 1);
   for (int q = p - 1; q >= lim_l; --q) {
    if (r_bnd[st.pi[q]] < q + 1) break;
    long long dG, dE, dC;
    st.delta_block_swap(q, p - 1, p, dG, dE, dC);
    if (st.Cost + dC <= B) {
     double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
     if (no > best_obj + 1e-12) {
      best_obj = no;
      best_q = q;
      best_dG = dG; best_dE = dE; best_dC = dC;
     }
    }
   }
   int lim_r = min(r_bnd[x], max_succ[x] - 1);
   for (int q = p + 1; q <= lim_r; ++q) {
    if (l_bnd[st.pi[q]] > q - 1) break;
    long long dG, dE, dC;
    st.delta_block_swap(p, p, q, dG, dE, dC);
    if (st.Cost + dC <= B) {
     double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
     if (no > best_obj + 1e-12) {
      best_obj = no;
      best_q = q;
      best_dG = dG; best_dE = dE; best_dC = dC;
     }
    }
   }
   if (best_q != p) {
    if (best_q < p) st.apply_block_swap(best_q, p - 1, p, best_dG, best_dE, best_dC);
    else st.apply_block_swap(p, p, best_q, best_dG, best_dE, best_dC);
    recompute_pm();
    improved = true;
   }
  }

  recompute_pm();
  for (int p = 1; p < N; ++p) {
   int x = st.pi[p];
   int lim_q = min(r_bnd[x], max_succ[x] - 1);
   int best_q = -1;
   double best_obj = st.obj;
   long long best_dG = 0, best_dE = 0, best_dC = 0;
   for (int q = p + 1; q <= lim_q; ++q) {
    int y = st.pi[q];
    if (p < l_bnd[y] || p > r_bnd[y] || min_pred[y] >= p) continue;
    long long dG, dE, dC;
    st.delta_swap(p, q, dG, dE, dC);
    if (st.Cost + dC <= B) {
     double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
     if (no > best_obj + 1e-12) {
      best_obj = no;
      best_q = q;
      best_dG = dG; best_dE = dE; best_dC = dC;
     }
    }
   }
   if (best_q != -1) {
    st.apply_swap(p, best_q, best_dG, best_dE, best_dC);
    recompute_pm();
    improved = true;
   }
  }

  for (int L = 2; L <= min(6, N - 1); ++L) {
   recompute_pm();
   for (int a = 1; a <= N - L + 1; ++a) {
    int b = a + L - 1;
    int lim_l = 1;
    int lim_r = N;
    for (int k = a; k <= b; ++k) {
     int u = st.pi[k];
     lim_l = max(lim_l, max(a - (k - l_bnd[u]), min_pred[u] + 1));
     lim_r = min(lim_r, min(b + (r_bnd[u] - k), max_succ[u] - 1));
    }
    int best_l1 = -1, best_r1 = -1, best_r2 = -1;
    double best_obj = st.obj;
    long long best_dG = 0, best_dE = 0, best_dC = 0;
    for (int q = a - 1; q >= lim_l; --q) {
     if (r_bnd[st.pi[q]] < q + L) break;
     long long dG, dE, dC;
     st.delta_block_swap(q, a - 1, b, dG, dE, dC);
     if (st.Cost + dC <= B) {
      double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
      if (no > best_obj + 1e-12) {
       best_obj = no;
       best_l1 = q; best_r1 = a - 1; best_r2 = b;
       best_dG = dG; best_dE = dE; best_dC = dC;
      }
     }
    }
    for (int r = b + 1; r <= lim_r; ++r) {
     if (l_bnd[st.pi[r]] > r - L) break;
     long long dG, dE, dC;
     st.delta_block_swap(a, b, r, dG, dE, dC);
     if (st.Cost + dC <= B) {
      double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
      if (no > best_obj + 1e-12) {
       best_obj = no;
       best_l1 = a; best_r1 = b; best_r2 = r;
       best_dG = dG; best_dE = dE; best_dC = dC;
      }
     }
    }
    if (best_l1 != -1) {
     st.apply_block_swap(best_l1, best_r1, best_r2, best_dG, best_dE, best_dC);
     recompute_pm();
     improved = true;
    }
   }
  }

  if (N >= 4) {
   recompute_pm();
   for (int a = 1; a <= N - 3; ++a) {
    int u0 = st.pi[a], u1 = st.pi[a + 1];
    int lim_b = min(min(r_bnd[u0], max_succ[u0] - 1) - 1, min(r_bnd[u1], max_succ[u1] - 1) - 1);
    if (lim_b < a + 2) continue;
    int best_b = -1;
    double best_obj = st.obj;
    long long best_dG = 0, best_dE = 0, best_dC = 0;
    for (int b = a + 2; b <= lim_b; ++b) {
     int v0 = st.pi[b], v1 = st.pi[b + 1];
     if (a < l_bnd[v0] || a > r_bnd[v0] || a + 1 < l_bnd[v1] || a + 1 > r_bnd[v1]) continue;
     if (min_pred[v0] >= a || min_pred[v1] >= a) continue;
     long long dG, dE, dC;
     st.delta_equal_block_swap(a, b, 2, dG, dE, dC);
     if (st.Cost + dC <= B) {
      double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
      if (no > best_obj + 1e-12) {
       best_obj = no;
       best_b = b;
       best_dG = dG; best_dE = dE; best_dC = dC;
      }
     }
    }
    if (best_b != -1) {
     st.apply_equal_block_swap(a, best_b, 2, best_dG, best_dE, best_dC);
     recompute_pm();
     improved = true;
    }
   }
  }

  if (N >= 3) {
   recompute_pm();
   int max_rev = (M == 0) ? min(N, 48) : min(N, 24);
   for (int a = 1; a <= N - 2; ++a) {
    long long rev_G = 0, rev_E = 0, rev_C = 0;
    int lim_b = min(N, a + max_rev - 1);
    int best_b = -1;
    double best_obj = st.obj;
    long long best_dG = 0, best_dE = 0, best_dC = 0;
    for (int b = a + 1; b <= lim_b; ++b) {
     if (min_pred[st.pi[b]] >= a) break;
     rev_G += S_int[st.pi[b]][st.pi[b - 1]] - S_int[st.pi[b - 1]][st.pi[b]];
     rev_E += R_int[st.pi[b]][st.pi[b - 1]] - R_int[st.pi[b - 1]][st.pi[b]];
     long long p_sub = st.prefP[b - 1] - st.prefP[a - 1];
     long long o_sub = st.prefO[b - 1] - st.prefO[a - 1];
     rev_C += O[st.pi[b]] * p_sub - p_in[st.pi[b]] * o_sub;
     if (b == a + 1) continue;
     long long dG = rev_G, dE = rev_E, dC = rev_C;
     if (a > 1) {
      dG += S_int[st.pi[a - 1]][st.pi[b]] - S_int[st.pi[a - 1]][st.pi[a]];
      dE += R_int[st.pi[a - 1]][st.pi[b]] - R_int[st.pi[a - 1]][st.pi[a]];
     }
     if (b < N) {
      dG += S_int[st.pi[a]][st.pi[b + 1]] - S_int[st.pi[b]][st.pi[b + 1]];
      dE += R_int[st.pi[a]][st.pi[b + 1]] - R_int[st.pi[b]][st.pi[b + 1]];
     }
     if (st.Cost + dC <= B) {
      double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
      if (no > best_obj + 1e-12) {
       bool ok = true;
       for (int k = a; k <= b; ++k) {
        int np = a + b - k;
        int u = st.pi[k];
        if (np < l_bnd[u] || np > r_bnd[u]) { ok = false; break; }
       }
       if (ok) {
        best_obj = no;
        best_b = b;
        best_dG = dG; best_dE = dE; best_dC = dC;
       }
      }
     }
    }
    if (best_b != -1) {
     st.apply_rev(a, best_b, best_dG, best_dE, best_dC);
     recompute_pm();
     improved = true;
    }
   }
  }

  if (!improved) break;
 }
}

struct DPNode {
 double val;
 long long G, E, C;
 int8_t prev;
};

void window_dp_pass(State &st, int W_max, int stride) {
 if (N < 2) return;
 int W = min(W_max, N);
 int full = (1 << W) - 1;
 vector<vector<int>> by_pc(W + 1);
 for (int m = 1; m <= full; ++m) {
  by_pc[__builtin_popcount(m)].push_back(m);
 }
 vector<DPNode> dp((1 << W) * W), dp_c((1 << W) * W);
 vector<long long> mask_O(1 << W, 0);
 bool tight_budget = (st.Cost > (long long)(0.85 * (double)B));

 vector<int> starts;
 for (int a = 1; a <= N - W + 1; a += stride) starts.push_back(a);
 if (!starts.empty() && starts.back() != N - W + 1) starts.push_back(N - W + 1);

 for (int a : starts) {
  int b = a + W - 1;
  int items[12] = {};
  for (int i = 0; i < W; ++i) items[i] = st.pi[a + i];

  long long G_win_orig = 0, E_win_orig = 0, C_win_orig = 0;
  if (a > 1) {
   G_win_orig += S_int[st.pi[a - 1]][items[0]];
   E_win_orig += R_int[st.pi[a - 1]][items[0]];
  }
  for (int i = 0; i < W - 1; ++i) {
   G_win_orig += S_int[items[i]][items[i + 1]];
   E_win_orig += R_int[items[i]][items[i + 1]];
  }
  if (b < N) {
   G_win_orig += S_int[items[W - 1]][st.pi[b + 1]];
   E_win_orig += R_int[items[W - 1]][st.pi[b + 1]];
  }
  long long pref_o_w = 0;
  for (int i = 0; i < W; ++i) {
   C_win_orig += pref_o_w * p_in[items[i]];
   pref_o_w += O[items[i]];
  }
  long long G_out = st.G_int - G_win_orig;
  long long E_out = st.E_int - E_win_orig;
  long long C_out = st.Cost - C_win_orig;

  int ipred[12];
  bool slot_ok[12][12];
  for (int i = 0; i < W; ++i) {
   ipred[i] = 0;
   for (int j = 0; j < W; ++j) {
    if (i != j && anc[items[i]].test(items[j])) ipred[i] |= (1 << j);
    slot_ok[i][j] = (l_bnd[items[i]] <= a + j && a + j <= r_bnd[items[i]]);
   }
  }

  mask_O[0] = 0;
  for (int m = 1; m <= full; ++m) {
   int lsb = __builtin_ctz(m);
   mask_O[m] = mask_O[m ^ (1 << lsb)] + O[items[lsb]];
  }

  const double NEG_INF = -1e18;
  for (int i = 0; i < (1 << W) * W; ++i) {
   dp[i].val = NEG_INF;
   dp_c[i].C = B + 1;
  }

  for (int i = 0; i < W; ++i) {
   if (ipred[i] == 0 && slot_ok[i][0]) {
    long long g0 = (a > 1) ? S_int[st.pi[a - 1]][items[i]] : 0;
    long long e0 = (a > 1) ? R_int[st.pi[a - 1]][items[i]] : 0;
    double v0 = st.eval_obj(G_out + g0, E_out + e0, C_out);
    int idx = (1 << i) * W + i;
    dp[idx] = {v0, g0, e0, 0, -1};
    if (tight_budget) dp_c[idx] = {v0, g0, e0, 0, -1};
   }
  }

  for (int t = 1; t < W; ++t) {
   for (int m : by_pc[t]) {
    int base = m * W;
    long long mO = mask_O[m];
    for (int last = 0; last < W; ++last) {
     if (!((m >> last) & 1)) continue;
     const DPNode &cur = dp[base + last];
     if (cur.val > NEG_INF * 0.5) {
      for (int nxt = 0; nxt < W; ++nxt) {
       if ((m >> nxt) & 1) continue;
       if (!slot_ok[nxt][t]) continue;
       if ((ipred[nxt] & m) != ipred[nxt]) continue;
       long long nC = cur.C + mO * p_in[items[nxt]];
       if (C_out + nC > B) continue;
       long long nG = cur.G + S_int[items[last]][items[nxt]];
       long long nE = cur.E + R_int[items[last]][items[nxt]];
       if (t == W - 1 && b < N) {
        nG += S_int[items[nxt]][st.pi[b + 1]];
        nE += R_int[items[nxt]][st.pi[b + 1]];
       }
       double nv = st.eval_obj(G_out + nG, E_out + nE, C_out + nC);
       int nidx = (m | (1 << nxt)) * W + nxt;
       if (nv > dp[nidx].val) dp[nidx] = {nv, nG, nE, nC, (int8_t)last};
      }
     }
     if (tight_budget) {
      const DPNode &curc = dp_c[base + last];
      if (curc.C <= B) {
       for (int nxt = 0; nxt < W; ++nxt) {
        if ((m >> nxt) & 1) continue;
        if (!slot_ok[nxt][t]) continue;
        if ((ipred[nxt] & m) != ipred[nxt]) continue;
        long long nC = curc.C + mO * p_in[items[nxt]];
        if (C_out + nC > B) continue;
        long long nG = curc.G + S_int[items[last]][items[nxt]];
        long long nE = curc.E + R_int[items[last]][items[nxt]];
        if (t == W - 1 && b < N) {
         nG += S_int[items[nxt]][st.pi[b + 1]];
         nE += R_int[items[nxt]][st.pi[b + 1]];
        }
        int nidx = (m | (1 << nxt)) * W + nxt;
        if (nC < dp_c[nidx].C) {
         double nv = st.eval_obj(G_out + nG, E_out + nE, C_out + nC);
         dp_c[nidx] = {nv, nG, nE, nC, (int8_t)last};
        }
       }
      }
     }
    }
   }
  }

  double best_exact = st.obj;
  int best_last = -1;
  bool use_c_table = false;
  for (int last = 0; last < W; ++last) {
   const DPNode &cand = dp[full * W + last];
   if (cand.val > NEG_INF * 0.5 && C_out + cand.C <= B) {
    if (cand.val > best_exact + 1e-12) {
     best_exact = cand.val;
     best_last = last;
     use_c_table = false;
    }
   }
   if (tight_budget) {
    const DPNode &candc = dp_c[full * W + last];
    if (candc.C <= B && C_out + candc.C <= B) {
     if (candc.val > best_exact + 1e-12) {
      best_exact = candc.val;
      best_last = last;
      use_c_table = true;
     }
    }
   }
  }

  if (best_last != -1) {
   int new_order[12];
   int m = full;
   int cur_l = best_last;
   for (int t = W - 1; t >= 0; --t) {
    new_order[t] = items[cur_l];
    int nxt_l = use_c_table ? dp_c[m * W + cur_l].prev : dp[m * W + cur_l].prev;
    m ^= (1 << cur_l);
    cur_l = nxt_l;
   }
   for (int i = 0; i < W; ++i) st.pi[a + i] = new_order[i];
   st.update_range(a, b);
   const DPNode &res = use_c_table ? dp_c[full * W + best_last] : dp[full * W + best_last];
   st.G_int = G_out + res.G;
   st.E_int = E_out + res.E;
   st.Cost = C_out + res.C;
   st.obj = best_exact;
  }
 }
}

struct NonAdjNode {
 double val;
 long long G, E, C;
 int8_t pick;
};

void nonadj_dp_solve_slots(State &st, const vector<int> &slots) {
 int K = (int)slots.size();
 if (K < 2) return;
 int full = (1 << K) - 1;
 int items[16] = {};
 char in_slots[MAXN] = {};
 for (int i = 0; i < K; ++i) {
  items[i] = st.pi[slots[i]];
  in_slots[slots[i]] = 1;
 }

 long long G_out = st.G_int, E_out = st.E_int;
 for (int t = 0; t < K; ++t) {
  int p = slots[t];
  int u = items[t];
  if (p > 1) {
   G_out -= S_int[st.pi[p - 1]][u];
   E_out -= R_int[st.pi[p - 1]][u];
  }
  if (p < N) {
   G_out -= S_int[u][st.pi[p + 1]];
   E_out -= R_int[u][st.pi[p + 1]];
  }
 }

 long long F_prefO[MAXN], F_suffP[MAXN];
 F_prefO[0] = 0;
 for (int k = 1; k <= N; ++k) {
  F_prefO[k] = F_prefO[k - 1] + (in_slots[k] ? 0 : O[st.pi[k]]);
 }
 F_suffP[N + 1] = 0;
 for (int k = N; k >= 1; --k) {
  F_suffP[k] = F_suffP[k + 1] + (in_slots[k] ? 0 : p_in[st.pi[k]]);
 }

 long long orig_cost_var = 0;
 long long cur_subO = 0;
 for (int t = 0; t < K; ++t) {
  int p = slots[t];
  int u = items[t];
  orig_cost_var += p_in[u] * F_prefO[p - 1] + O[u] * F_suffP[p + 1];
  orig_cost_var += cur_subO * p_in[u];
  cur_subO += O[u];
 }
 long long C_out = st.Cost - orig_cost_var;

 int ipred[16];
 bool slot_ok[16][16];
 long long slot_G[16][16], slot_E[16][16], slot_C[16][16];
 for (int i = 0; i < K; ++i) {
  int u = items[i];
  ipred[i] = 0;
  for (int j = 0; j < K; ++j) {
   if (i != j && anc[u].test(items[j])) ipred[i] |= (1 << j);
  }
  int f_lo = l_bnd[u], f_hi = r_bnd[u];
  for (int a : in_nbr[u]) {
   if (!in_slots[st.pos[a]]) f_lo = max(f_lo, st.pos[a] + 1);
  }
  for (int v : out_nbr[u]) {
   if (!in_slots[st.pos[v]]) f_hi = min(f_hi, st.pos[v] - 1);
  }
  for (int t = 0; t < K; ++t) {
   int p = slots[t];
   slot_ok[i][t] = (f_lo <= p && p <= f_hi);
   if (slot_ok[i][t]) {
    long long g = 0, e = 0;
    if (p > 1) {
     g += S_int[st.pi[p - 1]][u];
     e += R_int[st.pi[p - 1]][u];
    }
    if (p < N) {
     g += S_int[u][st.pi[p + 1]];
     e += R_int[u][st.pi[p + 1]];
    }
    slot_G[i][t] = g;
    slot_E[i][t] = e;
    slot_C[i][t] = p_in[u] * F_prefO[p - 1] + O[u] * F_suffP[p + 1];
   }
  }
 }

 static long long mask_O[1 << 14];
 static NonAdjNode dp[1 << 14], dp_c[1 << 14];
 mask_O[0] = 0;
 for (int m = 1; m <= full; ++m) {
  int lsb = __builtin_ctz(m);
  mask_O[m] = mask_O[m ^ (1 << lsb)] + O[items[lsb]];
 }

 const double NEG_INF = -1e18;
 for (int m = 0; m <= full; ++m) {
  dp[m].val = NEG_INF;
  dp_c[m].C = B + 1;
 }
 dp[0] = {st.eval_obj(G_out, E_out, C_out), 0, 0, 0, -1};
 bool tight_budget = (st.Cost > (long long)(0.85 * (double)B));
 if (tight_budget) dp_c[0] = {dp[0].val, 0, 0, 0, -1};

 for (int m = 0; m < full; ++m) {
  int t = __builtin_popcount(m);
  long long mO = mask_O[m];
  if (dp[m].val > NEG_INF * 0.5) {
   const NonAdjNode &cur = dp[m];
   for (int nxt = 0; nxt < K; ++nxt) {
    if ((m >> nxt) & 1) continue;
    if (!slot_ok[nxt][t]) continue;
    if ((ipred[nxt] & m) != ipred[nxt]) continue;
    long long nC = cur.C + slot_C[nxt][t] + mO * p_in[items[nxt]];
    if (C_out + nC > B) continue;
    long long nG = cur.G + slot_G[nxt][t];
    long long nE = cur.E + slot_E[nxt][t];
    double nv = st.eval_obj(G_out + nG, E_out + nE, C_out + nC);
    int nm = m | (1 << nxt);
    if (nv > dp[nm].val) dp[nm] = {nv, nG, nE, nC, (int8_t)nxt};
   }
  }
  if (tight_budget && dp_c[m].C <= B) {
   const NonAdjNode &curc = dp_c[m];
   for (int nxt = 0; nxt < K; ++nxt) {
    if ((m >> nxt) & 1) continue;
    if (!slot_ok[nxt][t]) continue;
    if ((ipred[nxt] & m) != ipred[nxt]) continue;
    long long nC = curc.C + slot_C[nxt][t] + mO * p_in[items[nxt]];
    if (C_out + nC > B) continue;
    long long nG = curc.G + slot_G[nxt][t];
    long long nE = curc.E + slot_E[nxt][t];
    int nm = m | (1 << nxt);
    if (nC < dp_c[nm].C) {
     double nv = st.eval_obj(G_out + nG, E_out + nE, C_out + nC);
     dp_c[nm] = {nv, nG, nE, nC, (int8_t)nxt};
    }
   }
  }
 }

 bool use_c = false;
 double best_val = st.obj;
 if (dp[full].val > best_val + 1e-12 && C_out + dp[full].C <= B) {
  best_val = dp[full].val;
  use_c = false;
 }
 if (tight_budget && dp_c[full].C <= B && C_out + dp_c[full].C <= B && dp_c[full].val > best_val + 1e-12) {
  best_val = dp_c[full].val;
  use_c = true;
 }

 if (best_val > st.obj + 1e-12) {
  int new_order[16];
  int m = full;
  for (int t = K - 1; t >= 0; --t) {
   int pk = use_c ? dp_c[m].pick : dp[m].pick;
   new_order[t] = items[pk];
   m ^= (1 << pk);
  }
  for (int t = 0; t < K; ++t) st.pi[slots[t]] = new_order[t];
  st.update_range(slots[0], slots[K - 1]);
  const NonAdjNode &res = use_c ? dp_c[full] : dp[full];
  st.G_int = G_out + res.G;
  st.E_int = E_out + res.E;
  st.Cost = C_out + res.C;
  st.obj = best_val;
 }
}

void nonadj_dp_pass(State &st, RNG &rng, int rounds) {
 if (N < 4) return;
 int K = min(13, (N + 1) / 2);
 if (K < 2) return;
 double wR = 2e-6 * (double)(Q_total_int + st.G_int);

 for (int r = 0; r < rounds; ++r) {
  vector<int> slots;
  char blocked[MAXN] = {};
  auto try_add = [&](int p) {
   if (p < 1 || p > N || blocked[p] || (int)slots.size() >= K) return;
   slots.push_back(p);
   blocked[p] = 1;
   if (p > 1) blocked[p - 1] = 1;
   if (p < N) blocked[p + 1] = 1;
  };

  int kind = r & 3;
  if (kind == 0) {
   vector<pair<double, int>> bad;
   bad.reserve(N);
   for (int p = 1; p <= N; ++p) {
    int u = st.pi[p];
    double sc = 0.0;
    int cnt = 0;
    if (p > 1) {
     sc += (double)S_int[st.pi[p - 1]][u] - wR * (double)R_int[st.pi[p - 1]][u];
     cnt++;
    }
    if (p < N) {
     sc += (double)S_int[u][st.pi[p + 1]] - wR * (double)R_int[u][st.pi[p + 1]];
     cnt++;
    }
    bad.push_back({sc / max(1, cnt) + rng.next_double() * 500.0, p});
   }
   sort(bad.begin(), bad.end());
   for (auto &pr : bad) {
    try_add(pr.second);
    if ((int)slots.size() == K) break;
   }
  } else if (kind == 1 && N >= 2 * K) {
   int start = rng.range(1, N - 2 * K + 2);
   for (int t = 0; t < K; ++t) slots.push_back(start + 2 * t);
  } else if (kind == 2) {
   int p0 = rng.range(1, N);
   int u = st.pi[p0];
   try_add(p0);
   int lim = min(8, (int)cand_next[u].size());
   for (int j = 0; j < lim; ++j) {
    int q = st.pos[cand_next[u][j]];
    if (q > 1) try_add(q - 1);
   }
   lim = min(8, (int)cand_prev[u].size());
   for (int j = 0; j < lim; ++j) {
    int q = st.pos[cand_prev[u][j]];
    if (q < N) try_add(q + 1);
   }
   for (int t = 0; t < 40 && (int)slots.size() < K; ++t) {
    try_add(rng.range(1, N));
   }
   if ((int)slots.size() < K) {
    for (int p = 1; p <= N && (int)slots.size() < K; ++p) try_add(p);
   }
  } else {
   vector<int> avail(N);
   iota(avail.begin(), avail.end(), 1);
   shuffle(avail.begin(), avail.end(), mt19937_64(rng.next()));
   for (int p : avail) {
    try_add(p);
    if ((int)slots.size() == K) break;
   }
  }
  sort(slots.begin(), slots.end());
  nonadj_dp_solve_slots(st, slots);
 }
}

void exact_small_solve(State &best_st, bool &found) {
 int indeg[15];
 char used[15];
 int cur[15];
 for (int i = 1; i <= N; ++i) {
  indeg[i] = (int)in_nbr[i].size();
  used[i] = 0;
 }
 long long nodes = 0;
 const long long MAX_NODES = 1500000;

 function<void(int, int, long long, long long, long long, long long)> dfs =
  [&](int k, int prv, long long g, long long e, long long sumO, long long cost) {
   if (++nodes > MAX_NODES) return;
   if (k > N) {
    double obj = best_st.eval_obj(g, e, cost);
    if (!found || obj > best_st.obj) {
     found = true;
     for (int i = 1; i <= N; ++i) best_st.pi[i] = cur[i];
     best_st.recompute();
    }
    return;
   }
   for (int u = 1; u <= N; ++u) {
    if (!used[u] && indeg[u] == 0 && l_bnd[u] <= k && k <= r_bnd[u]) {
     long long nc = cost + sumO * p_in[u];
     if (nc > B) continue;
     used[u] = 1;
     cur[k] = u;
     for (int v : out_nbr[u]) indeg[v]--;
     long long ng = g + (prv ? S_int[prv][u] : 0);
     long long ne = e + (prv ? R_int[prv][u] : 0);
     dfs(k + 1, u, ng, ne, sumO + O[u], nc);
     for (int v : out_nbr[u]) indeg[v]++;
     used[u] = 0;
     if (nodes > MAX_NODES) return;
    }
   }
  };
 dfs(1, 0, 0, 0, 0, C0);
}

void run_sa(State &st, State &global_best, RNG &rng, double duration_sec, double temp_scale, chrono::steady_clock::time_point start_tp, double hard_limit) {
 if (N <= 1) return;
 double sa_start = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
 double sa_end = min(hard_limit, sa_start + duration_sec);
 if (sa_end <= sa_start + 1e-4) return;

 vector<double> dfs;
 dfs.reserve(400);
 for (int t = 0; t < 400; ++t) {
  int p = rng.range(1, N);
  int q = rng.range(max(1, p - 16), min(N, p + 16));
  if (p == q) continue;
  if (p > q) swap(p, q);
  if (check_swap_valid(st, p, q)) {
   long long dG, dE, dC;
   st.delta_swap(p, q, dG, dE, dC);
   double no = st.eval_obj(st.G_int + dG, st.E_int + dE, st.Cost + dC);
   dfs.push_back(fabs(no - st.obj));
  }
 }
 double med_df = 0.005;
 if (!dfs.empty()) {
  nth_element(dfs.begin(), dfs.begin() + dfs.size() / 2, dfs.end());
  med_df = dfs[dfs.size() / 2];
 }
 double T0 = max(5e-5, min(0.08, med_df * 1.5 * temp_scale));
 double T1 = min(3e-6, T0 * 1e-3);
 double T = T0;

 auto pen_obj = [&](const State &s, long long g, long long e, long long c, double lam) -> double {
  double v = s.eval_obj(g, e, c);
  if (c > B) v -= lam * ((double)(c - B) / (double)B);
  return v;
 };

 double lam = 25.0;
 double cur_pen = pen_obj(st, st.G_int, st.E_int, st.Cost, lam);
 int rev_prob = (M == 0) ? 14 : 4;

 auto pick_skewed = [&](int sz) -> int {
  double u = rng.next_double();
  int idx = (int)(sz * u * u);
  return min(sz - 1, idx);
 };

 auto try_bs = [&](int l1, int r1, int r2) {
  if (!check_block_swap_valid(st, l1, r1, r2)) return;
  long long dG, dE, dC;
  st.delta_block_swap(l1, r1, r2, dG, dE, dC);
  double np = pen_obj(st, st.G_int + dG, st.E_int + dE, st.Cost + dC, lam);
  if (np >= cur_pen || rng.next_double() < exp((np - cur_pen) / T)) {
   st.apply_block_swap(l1, r1, r2, dG, dE, dC);
   cur_pen = np;
   if (st.Cost <= B && st.obj > global_best.obj) global_best = st;
  }
 };
 auto try_sw = [&](int a, int b) {
  if (a > b) swap(a, b);
  if (a == b || !check_swap_valid(st, a, b)) return;
  long long dG, dE, dC;
  st.delta_swap(a, b, dG, dE, dC);
  double np = pen_obj(st, st.G_int + dG, st.E_int + dE, st.Cost + dC, lam);
  if (np >= cur_pen || rng.next_double() < exp((np - cur_pen) / T)) {
   st.apply_swap(a, b, dG, dE, dC);
   cur_pen = np;
   if (st.Cost <= B && st.obj > global_best.obj) global_best = st;
  }
 };
 auto try_rv = [&](int a, int b) {
  if (!check_rev_valid(st, a, b)) return;
  long long dG, dE, dC;
  st.delta_rev(a, b, dG, dE, dC);
  double np = pen_obj(st, st.G_int + dG, st.E_int + dE, st.Cost + dC, lam);
  if (np >= cur_pen || rng.next_double() < exp((np - cur_pen) / T)) {
   st.apply_rev(a, b, dG, dE, dC);
   cur_pen = np;
   if (st.Cost <= B && st.obj > global_best.obj) global_best = st;
  }
 };

 for (long long iter = 0;; ++iter) {
  if ((iter & 511) == 0) {
   double now = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
   if (now >= sa_end) break;
   double frac = (now - sa_start) / (sa_end - sa_start);
   T = T0 * pow(T1 / T0, frac);
   lam = 20.0 + 100.0 * frac;
   cur_pen = pen_obj(st, st.G_int, st.E_int, st.Cost, lam);
  }

  int mv = rng.next_int(100);
  if (mv < 24) {
   int p = rng.range(1, N);
   int x = st.pi[p];
   int lo = l_bnd[x], hi = r_bnd[x];
   for (int u : in_nbr[x]) lo = max(lo, st.pos[u] + 1);
   for (int v : out_nbr[x]) hi = min(hi, st.pos[v] - 1);
   if (lo >= hi) continue;
   int q = rng.next_int(2) ? rng.range(max(lo, p - 20), min(hi, p + 20)) : rng.range(lo, hi);
   if (q == p) continue;
   if (q < p) try_bs(q, p - 1, p);
   else try_bs(p, p, q);
  } else if (mv < 46) {
   int p = rng.range(1, N);
   int q = rng.next_int(2) ? rng.range(max(1, p - 24), min(N, p + 24)) : rng.range(1, N);
   try_sw(p, q);
  } else if (mv < 84) {
   int p = rng.range(1, N);
   int x = st.pi[p];
   bool use_next = rng.next_int(2);
   if (use_next && !cand_next[x].empty()) {
    int y = cand_next[x][pick_skewed((int)cand_next[x].size())];
    int q = st.pos[y];
    if (q == p + 1) continue;
    int sub = rng.next_int(4);
    if (sub == 0) {
     if (q > p + 1) try_bs(p + 1, q - 1, q);
     else try_bs(q, q, p);
    } else if (sub == 1 && p < N) {
     try_sw(p + 1, q);
    } else if (sub == 2 && q > p + 1 && q - (p + 1) <= 24) {
     try_rv(p + 1, q);
    } else if (N >= 4) {
     int L = rng.range(2, min(5, N - 1));
     if (q > p + 1 && q + L - 1 <= N) try_bs(p + 1, q - 1, q + L - 1);
     else if (q + L - 1 < p) try_bs(q, q + L - 1, p);
    }
   } else if (!cand_prev[x].empty()) {
    int y = cand_prev[x][pick_skewed((int)cand_prev[x].size())];
    int q = st.pos[y];
    if (q == p - 1) continue;
    int sub = rng.next_int(4);
    if (sub == 0) {
     if (q < p - 1) try_bs(q, q, p - 1);
     else try_bs(p, q - 1, q);
    } else if (sub == 1 && p > 1) {
     try_sw(q, p - 1);
    } else if (sub == 2 && q < p - 1 && (p - 1) - q <= 24) {
     try_rv(q, p - 1);
    } else if (N >= 4) {
     int L = rng.range(2, min(5, N - 1));
     if (q < p - 1 && q - L + 1 >= 1) try_bs(q - L + 1, q, p - 1);
     else if (q - L + 1 > p) try_bs(p, q - L, q);
    }
   }
  } else if (mv < 100 - rev_prob) {
   if (N < 3) continue;
   if (N >= 4 && rng.next_int(3) == 0) {
    int L = rng.range(2, min(3, N / 2));
    int a = rng.range(1, N - 2 * L + 1);
    int b = rng.range(a + L, N - L + 1);
    if (!check_equal_block_swap_valid(st, a, b, L)) continue;
    long long dG, dE, dC;
    st.delta_equal_block_swap(a, b, L, dG, dE, dC);
    double np = pen_obj(st, st.G_int + dG, st.E_int + dE, st.Cost + dC, lam);
    if (np >= cur_pen || rng.next_double() < exp((np - cur_pen) / T)) {
     st.apply_equal_block_swap(a, b, L, dG, dE, dC);
     cur_pen = np;
     if (st.Cost <= B && st.obj > global_best.obj) global_best = st;
    }
   } else {
    int L = rng.range(2, min(10, N - 1));
    int a = rng.range(1, N - L + 1);
    int b = a + L - 1;
    if (rng.next_int(2) && a > 1) {
     int q = rng.next_int(2) ? rng.range(max(1, a - 30), a - 1) : rng.range(1, a - 1);
     try_bs(q, a - 1, b);
    } else if (b < N) {
     int r = rng.next_int(2) ? rng.range(b + 1, min(N, b + 30)) : rng.range(b + 1, N);
     try_bs(a, b, r);
    }
   }
  } else {
   if (N < 3) continue;
   int L = rng.range(2, min(20, N));
   int a = rng.range(1, N - L + 1);
   try_rv(a, a + L - 1);
  }
 }
}

void perturb(State &st, RNG &rng, int kicks) {
 if (N <= 2) return;
 for (int k = 0; k < kicks; ++k) {
  if (rng.next_int(2)) {
   int p = rng.range(1, N);
   int x = st.pi[p];
   int lo = l_bnd[x], hi = r_bnd[x];
   for (int u : in_nbr[x]) lo = max(lo, st.pos[u] + 1);
   for (int v : out_nbr[x]) hi = min(hi, st.pos[v] - 1);
   if (lo >= hi) continue;
   int q = rng.range(lo, hi);
   if (q == p) continue;
   int l1, r1, r2;
   if (q < p) { l1 = q; r1 = p - 1; r2 = p; }
   else { l1 = p; r1 = p; r2 = q; }
   if (check_block_swap_valid(st, l1, r1, r2)) {
    long long dG, dE, dC;
    st.delta_block_swap(l1, r1, r2, dG, dE, dC);
    st.apply_block_swap(l1, r1, r2, dG, dE, dC);
   }
  } else {
   int L = rng.range(2, min(8, N - 1));
   int a = rng.range(1, N - L + 1);
   int b = a + L - 1;
   int l1, r1, r2;
   if (rng.next_int(2) && a > 1) {
    int q = rng.range(1, a - 1);
    l1 = q; r1 = a - 1; r2 = b;
   } else if (b < N) {
    int r = rng.range(b + 1, N);
    l1 = a; r1 = b; r2 = r;
   } else continue;
   if (check_block_swap_valid(st, l1, r1, r2)) {
    long long dG, dE, dC;
    st.delta_block_swap(l1, r1, r2, dG, dE, dC);
    st.apply_block_swap(l1, r1, r2, dG, dE, dC);
   }
  }
 }
}

int main() {
 auto start_tp = chrono::steady_clock::now();
 FastIn in;
 N = (int)in.read_ll();
 L0 = in.read_ll();
 B = in.read_ll();

 for (int i = 1; i <= N; ++i) {
  Q_int[i] = in.read_s3();
  O[i] = in.read_ll();
  p_in[i] = in.read_ll();
  p_out[i] = in.read_ll();
  Q_total_int += Q_int[i];
  C0 += p_in[i] * L0 + p_out[i] * O[i];
 }
 for (int i = 1; i <= N; ++i) {
  for (int j = 1; j <= N; ++j) {
   S_int[i][j] = (int)in.read_s3();
  }
 }
 for (int i = 1; i <= N; ++i) {
  for (int j = 1; j <= N; ++j) {
   R_int[i][j] = (int)in.read_s3();
  }
 }
 M = (int)in.read_ll();
 for (int i = 0; i < M; ++i) {
  int u = (int)in.read_ll();
  int v = (int)in.read_ll();
  out_nbr[u].push_back(v);
  in_nbr[v].push_back(u);
 }
 for (int i = 1; i <= N; ++i) {
  l_orig[i] = (int)in.read_ll();
  r_orig[i] = (int)in.read_ll();
 }

 tighten_intervals();

 RNG rng(133742069ULL ^ (uint64_t)(N * 1000003LL + M * 9176LL + L0));
 State best_valid;
 bool has_valid = false;
 State best_int_only;
 bool has_int_only = false;

 if (N <= 9) {
  exact_small_solve(best_valid, has_valid);
  if (has_valid) {
   for (int i = 1; i <= N; ++i) {
    cout << best_valid.pi[i] << (i == N ? '\n' : ' ');
   }
   return 0;
  }
 }

 auto consider = [&](const State &cand) {
  if (!has_int_only || cand.Cost < best_int_only.Cost || (cand.Cost == best_int_only.Cost && cand.obj > best_int_only.obj)) {
   best_int_only = cand;
   has_int_only = true;
  }
  if (cand.Cost <= B) {
   if (!has_valid || cand.obj > best_valid.obj) {
    best_valid = cand;
    has_valid = true;
   }
  }
 };

 State tmp;
 if (edf_construct(0, 0.0, 0.0, rng, tmp)) consider(tmp);
 if (edf_construct(1, 0.0, 0.0, rng, tmp)) consider(tmp);

 double est_wR = 2e-6 * (double)(Q_total_int + (N > 1 ? 60000LL * (N - 1) : 0));
 double wRs[2] = {est_wR * 0.5, est_wR * 1.5};
 double wCs[2] = {0.0, 200.0};
 for (int a = 0; a < 2; ++a) {
  for (int b = 0; b < 2; ++b) {
   if (edf_construct(2, wRs[a], wCs[b], rng, tmp)) consider(tmp);
  }
 }
 for (int t = 0; t < 12; ++t) {
  if (edf_construct(3, 0.0, 0.0, rng, tmp)) consider(tmp);
 }

 if (!has_int_only) {
  if (repair_intervals_sa(tmp, rng)) {
   consider(tmp);
  }
 }

 if (!has_valid && has_int_only) {
  State fixer = best_int_only;
  minimize_cost_sa(fixer, rng, 1.8, start_tp);
  consider(fixer);
 }

 if (!has_valid) {
  if (has_int_only) best_valid = best_int_only;
  else {
   for (int i = 1; i <= N; ++i) best_valid.pi[i] = topo[i - 1];
   best_valid.recompute();
  }
 }

 build_candidates(best_valid.G_int);

 local_polish(best_valid, rng);
 if (N >= 10) {
  window_dp_pass(best_valid, 9, 3);
  nonadj_dp_pass(best_valid, rng, 12);
  local_polish(best_valid, rng);
 }

 build_candidates(best_valid.G_int);

 const double HARD_LIMIT = 4.25;
 State cur = best_valid;
 double now0 = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
 double rem0 = max(0.0, HARD_LIMIT - now0);
 if (N >= 10 && rem0 > 0.2) {
  double first_dur = (N > 100) ? rem0 * 0.60 : rem0 * 0.30;
  run_sa(cur, best_valid, rng, first_dur, 0.35, start_tp, HARD_LIMIT);
  if (cur.Cost > B) cur = best_valid;
  local_polish(cur, rng);
  if (cur.Cost <= B && cur.obj > best_valid.obj) best_valid = cur;
  window_dp_pass(best_valid, 9, 3);
  nonadj_dp_pass(best_valid, rng, 24);
  local_polish(best_valid, rng);
  build_candidates(best_valid.G_int);
 }

 int cycle = 0;
 while (true) {
  double now = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
  if (now >= HARD_LIMIT) break;
  double rem = HARD_LIMIT - now;
  double chunk = min(rem, max(0.16, 0.55 * ((double)N / 500.0)));

  cur = best_valid;
  if (cycle % 3 == 2) perturb(cur, rng, max(3, N / 25));
  else perturb(cur, rng, max(2, N / 60));

  double tscale = (cycle % 2 == 0) ? 0.12 : 0.05;
  run_sa(cur, best_valid, rng, chunk, tscale, start_tp, HARD_LIMIT);

  if (cur.Cost > B) cur = best_valid;
  local_polish(cur, rng);
  if (cur.Cost <= B && cur.obj > best_valid.obj) best_valid = cur;

  double after_polish = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
  if (after_polish + 0.06 < HARD_LIMIT && N >= 10) {
   window_dp_pass(best_valid, 9, 3);
   nonadj_dp_pass(best_valid, rng, 16);
   local_polish(best_valid, rng);
  }
  cycle++;
 }

 if (N >= 10) {
  double now = chrono::duration<double>(chrono::steady_clock::now() - start_tp).count();
  if (now < 4.55) {
   window_dp_pass(best_valid, 10, 4);
   nonadj_dp_pass(best_valid, rng, 32);
   local_polish(best_valid, rng);
  }
 }

 if (!best_valid.is_valid_hard()) {
  if (has_int_only && best_int_only.is_valid_hard()) best_valid = best_int_only;
 }

 for (int i = 1; i <= N; ++i) {
  cout << best_valid.pi[i] << (i == N ? '\n' : ' ');
 }
 return 0;
}