#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

const int kN = 1e5 + 5;
int cid;
int n, q;
vector<int> g[kN];
struct Qry {
  int s, t, ox, oy, r;
} qry[kN];
vector<int> vec[kN];
int ans[kN];

namespace SubTask1 {

int rt;

vector<int> Path(int x, int y) {
  if(x == y) return vector<int> {x};
  if(x == rt) return vector<int> {rt, y};
  if(y == rt) return vector<int> {x, rt};
  return vector<int> {x, y, rt};
}

int Query(int x, int y, int r) {
  if(x == y) return 1;
  if(x == rt) return r >= 2;
  if(y == rt) return r >= 2;
  return r >= 3;
}

void Solve() {
  for(rt = 1; g[rt].size() != n - 1; ) rt++;
  for(int i = 1; i <= q; i++) {
    int s = qry[i].s;
    int t = qry[i].t;
    vector<int> p1, p2;
    if(!qry[i].ox) p1 = vector<int> {s};
    else p1 = Path(s, t);
    if(!qry[i].oy) p2 = vector<int> {t};
    else p2 = Path(s, t);
    int ans = 0;
    for(int x : p1) for(int y : p2) ans += Query(x, y, qry[i].r);
    cout << ans << "\n";
  }
}

}

namespace SubTask2 {
ull h[kN];
vector<int> son[kN];

// ull tim = 0;

bool Cmp(int x, int y) {
  // tim++;
  if(h[x] == h[y]) return 0;
  for(int i = 0; i < min(son[x].size(), son[y].size()); i++) {
    int tx = son[x][i];
    int ty = son[y][i];
    if(h[tx] != h[ty]) return Cmp(tx, ty);
  }
  return son[x].size() > son[y].size();
}
bool Cmp2(int x, int y) {
  return (h[x] != h[y]) ? Cmp(x, y) : (x > y);
}

struct FHQ {
  int tot, root;
  int key[kN];
  int ch[kN][2];
  int siz[kN];
  void Up(int x) {
    siz[x] = 1 + siz[ch[x][0]] + siz[ch[x][1]];
  }
  int Merge(int x, int y) {
    if(!x || !y) return x + y;
    if(key[x] < key[y])  {
      ch[x][1] = Merge(ch[x][1], y);
      return Up(x), x;
    } else {
      ch[y][0] = Merge(x, ch[y][0]);
      return Up(y), y;
    }
  }
  void Split(int x, int k, int &r1, int &r2) {
    if(!x) return void(r1 = r2 = 0);
    if(!Cmp2(k, x)) {
      Split(ch[x][1], k, ch[r1 = x][1], r2);
    } else {
      Split(ch[x][0], k, r1, ch[r2 = x][0]);
    }
    Up(x);
  }
  int Kth(int x, int k) {
    while(x) {
      int ls = siz[ch[x][0]];
      if(k <= ls) x = ch[x][0];
      else if(k == ls + 1) return x;
      else {
        k -= ls + 1;
        x = ch[x][1];
      }
    }
    assert(0);
  }
  void Init() {
    for(int i = 1; i <= n; i++) {
      key[i] = rand();
      siz[i] = 1;
    }
  }
  void Insert(int &x, int k) {
    if(!x) return void(x = k);
    if(key[k] < key[x]) {
      int a, b;
      Split(x, k, a, b);
      x = k;
      ch[k][0] = a;
      ch[k][1] = b;
      return Up(k);
    }
    if(Cmp2(x, k)) Insert(ch[x][1], k);
    else Insert(ch[x][0], k);
    Up(x);
  }
  void Erase(int &x, int k) {
    if(x == k) {
      int t = Merge(ch[x][0], ch[x][1]);
      ch[x][0] = ch[x][1] = 0;
      siz[x] = 1;
      x = t;
      return ;
    }
    if(Cmp2(x, k)) Erase(ch[x][1], k);
    else Erase(ch[x][0], k);
    Up(x);
  }
  void Print(int x) {
    if(!x) return ;
    Print(ch[x][0]);
    cout << x << " ";
    Print(ch[x][1]);
  }
} fhq;

ull H(ull v) {
  return v * v * 20260308 + (v ^ 202607) + v;
}

ull Get(int x) {
  sort(son[x].begin(), son[x].end(), Cmp);
  h[x] = 1;
  for(int to : son[x]) h[x] += H(h[to]);
  return h[x];
}

void DFS1(int x, int fa) {
  son[x] = g[x];
  if(fa) son[x].erase(find(son[x].begin(), son[x].end(), fa));
  for(int to : g[x]) {
    if(to != fa) DFS1(to, x);
  }
  Get(x);
}

void DFS2(int x, int fa) {
  // cout << "ord " << x << ": ";
  // fhq.Print(fhq.root), cout << endl;
  for(int id : vec[x]) ans[id] = !Cmp(fhq.Kth(fhq.root, qry[id].r), qry[id].t);
  // cerr << "ok, solve qry " << x << endl;
  auto tx = son[x];
  for(int to : g[x]) {
    if(to == fa) continue;
    fhq.Erase(fhq.root, x);
    fhq.Erase(fhq.root, to);
    
    son[x].erase(find(son[x].begin(), son[x].end(), to));
    son[to].push_back(x);
    Get(x), Get(to);

    fhq.Insert(fhq.root, x);
    fhq.Insert(fhq.root, to);

    DFS2(to, x);

    fhq.Erase(fhq.root, x);
    fhq.Erase(fhq.root, to);

    son[x] = g[x];
    son[to].erase(find(son[to].begin(), son[to].end(), x));
    Get(x), Get(to);

    fhq.Insert(fhq.root, x);
    fhq.Insert(fhq.root, to);
  }
}

void Solve() {
  DFS1(1, 0);
  fhq.Init();
  for(int i = 1; i <= n; i++) {
    fhq.Insert(fhq.root, i);
    // fhq.Print(fhq.root), cout << "\n";
  }
  DFS2(1, 0);
  for(int i = 1; i <= q; i++) {
    cout << ans[i] << "\n";
  }
  // cerr << "tim = " << tim << endl;

}

}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  cin >> cid;
  cin >> n;
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  cin >> q;
  for(int i = 1; i <= q; i++) {
    cin >> qry[i].s >> qry[i].t >> qry[i].ox >> qry[i].oy >> qry[i].r;
    vec[qry[i].s].push_back(i);
  }
  if(cid == 1) {
    return SubTask1::Solve(), 0;
  }
  if((cid >= 3) && (cid <= 11)) {
    return SubTask2::Solve(), 0;
  }
  return 0;
}