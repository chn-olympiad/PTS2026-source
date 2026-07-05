#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

#define Cout cout <<
#define Endl << '\n'
#define W << ' ' <<

void init(int c, int t) {
  return;
}
void solve(int n, int m, int k, int p, vector<vector<bool>>&e) {
  static const int N = 5e3 + 5;
  static int tmp[N], top = 0;
  int ful = n * (n - 1) / 2;
  auto filp = [](vector<vector<bool>>&e, int&m, int i, int j) {
    m += 1 - 2 * e[i][j], e[i][j] = e[j][i] = !e[i][j];
  };
  vector<vector<int>> opts, ans;
  auto ins_opt = [&](vector<int>&&s) {
    opts.emplace_back(s);
  };
  auto filp_ring = [&filp, &ins_opt](vector<vector<bool>>&e, int&m, int i, int j, int k) {
    filp(e, m, i, j), filp(e, m, j, k), filp(e, m, k, i), ins_opt({i, j, k});
  };
  auto filp_line = [&filp, &ins_opt](vector<vector<bool>>&e, int&m, int i, int j) {
    filp(e, m, i, j), ins_opt({i, j});
  };
  auto ins_ans = [&](vector<int>&&s) {
    if(s.size() != k) return;
    if(ans.size() + 1 <= p)
      ans.emplace_back(s);
  };
  auto print_ans = [&]() {
    for(auto& opt : ans) {
      for(auto&x : opt) ++x;
      invert(opt);
    }
  };
  auto gen_set = [&](vector<int>&&tmp, int i, int j) {
    assert(tmp.size() == k - 1);
    vector<int> s1, s2;
    for(int l = 0; l < k - 1; l++)
      s1.push_back(tmp[l]),
      s2.push_back(tmp[l]),
      filp(e, m, tmp[l], i),
      filp(e, m, tmp[l], j);
    s1.push_back(i), s2.push_back(j);
    ins_ans(move(s1)), ins_ans(move(s2));
  };
  if(k >= 4) {
    for(int i = 0; i < n; i++) {
      for(int j = 0; j < n; j++) {
        if(i == j) continue;
        top = 0;
        for(int l = 0; l < n; l++)
          if(i != l && j != l)
            if(!e[i][l] && !e[j][l])
              tmp[++top] = l;
        while(top >= k - 1) {
          vector<int> s(tmp + top - k + 2, tmp + top + 1);
          top -= k - 1, gen_set(move(s), i, j);
        }
        if(top >= 2) {
          int p = (top + 1) >> 1;
          vector<int> s1(tmp + 1 + p, tmp + top + 1);
          vector<int> s2(tmp + 1, tmp + top + 1 - p);
          p += k - 1 - top; int l = 0;
          while(p--) {
            while((l == i || l == j || (!e[i][l] && !e[j][l])) && l < n) ++l;
            if(l == n) goto row76;
            s1.push_back(l), s2.push_back(l), ++l;
          }
          gen_set(move(s1), i, j), gen_set(move(s2), i, j);
        }
        row76:;
      }
    }
  }
  if(k & 1) {
    int cnt = 0;
    for(int i = 0; i < n; i++) {
      top = 0;
      for(int j = 0; j < n; j++)
        if(i != j && !e[i][j])
          tmp[++top] = j;
      while(top >= 2)
        filp_ring(e, m, i, tmp[top], tmp[top - 1]), top -= 2, ++cnt;
    }
    if((cnt & 1) && !(k & 2)) {
      for(int i = 0; i < n; i++)
        for(int j = i + 1; j < n; j++)
          if(!e[i][j])
            {filp_ring(e, m, i, j, i != 0 ? 0 : j != i + 1 ? i + 1 : i + 2); goto row39;}
      filp_ring(e, m, 0, 1, 2);
      row39:;
    }
    report(m);
    if(k == 3) {ans = move(opts); return print_ans();}
  } else {
    bool flg = ((ful - m) & 1) && !(k & 2);
    report(ful - flg);
    for(int i = 0; i < n; i++)
      for(int j = i + 1; j < n; j++)
        if(!e[i][j])
          filp_line(e, m, i, j);
    if(flg) filp_line(e, m, 0, 1);
    if(k == 2) {ans = move(opts); return print_ans();}
  }
  
  
  return;


  sort(opts.begin(), opts.end());
  opts.erase(unique(opts.begin(), opts.end()), opts.end());
  // cerr << opts.size() * 1.00 / (n * (n - 1) / 2) Endl;
  assert(n > 5);
  auto gen_4ring = [&](int a, int b, int c, int d) {
    assert(!(a == b || b == c || c == d || a == c || b == d || a == d));
    vector<int> s1; s1.reserve(k - 1); int l = 0;
    for(int i = 0; i < k - 2; i++) {
      while(l == a || l == b || l == c || l == d) ++l;
      s1.push_back(l++);
    }
    vector<int> s2(s1);
    s1.push_back(c), s2.push_back(d);
    gen_set(move(s1), a, b), gen_set(move(s2), a, b);
  };
  auto gen_double_tar = [&](int a, int b, int c, int d, int e) {
    gen_4ring(a, b, d, c), gen_4ring(e, d, b, c);
  };
  auto gen_two_tar = [&](int a, int b, int c, int d, int e, int f) {
    gen_double_tar(a, b, c, d, e), gen_4ring(c, d, f, e);
  };
  auto gen_double_line = [&](int a, int b, int c) {
    if(a > b) swap(a, b);
    if(b > c) swap(b, c);
    if(a > c) swap(a, c);
    auto trans = [&](int x) {
      if(x >= a) ++x;
      if(x >= b) ++x;
      if(x >= c) ++x;
      return x;
    };
    vector<int> s(k - 2);
    iota(s.begin(), s.end(), 0);
    transform(s.begin(), s.end(), s.begin(), trans);
    for(int i = 0; i + 1 < k - 2; i += 2)
      gen_4ring(s[i], s[i + 1], a, c);
    s.push_back(b); gen_set(move(s), a, c);
  };
  auto gen_two_line = [&](int a, int b, int c, int d) {
    gen_double_line(a, b, c), gen_double_line(b, c, d);
  };
  auto gen_tar = [&](int a, int b, int c) {
    if(a > b) swap(a, b);
    if(b > c) swap(b, c);
    if(a > c) swap(a, c);
    auto trans = [&](int x) {
      if(x >= a) ++x;
      if(x >= b) ++x;
      if(x >= c) ++x;
      return x;
    };
    vector<int> s(k - 2);
    iota(s.begin(), s.end(), 0);
    transform(s.begin(), s.end(), s.begin(), trans);
    s.push_back(a), s.push_back(b);
    ins_ans(move(s));
    s.resize(k - 2);
    iota(s.begin(), s.end(), 0);
    transform(s.begin(), s.end(), s.begin(), trans);
    s.push_back(a), s.push_back(b);
    vector<array<int, 2>> es;
    for(int i = 0; i < k; i++) {
      for(int j = i + 1; j < k; j++) {
        vector<int> tmp; tmp.push_back(c);
        for(int l = 0; l < k; l++) {
          if(l == i || l == j) continue;
          tmp.push_back(s[l]);
        }
        gen_set(move(tmp), s[i], s[j]);
        es.push_back({s[i], s[j]});
      }
    }
    int mm = es.size();
    for(int i = 0; i + 1 < mm; i += 2)
      gen_double_tar(es[i][0], es[i][1], c, es[i + 1][0], es[i + 1][1]);
  };
  auto gen_line = [&](int a, int b) {
    int c = 0;
    if(c == a || c == b) c = min(a, b) + 1;
    if(c == a || c == b) c = max(a, b) + 1;
    gen_tar(a, b, c), gen_double_line(a, c, b);
  };
  int qn = opts.size();
  if(k & 1) {
    for(int i = 0; i + 1 < qn; i += 2)
      gen_two_tar(opts[i][0], opts[i][1], opts[i][2], opts[i + 1][0], opts[i + 1][1], opts[i + 1][2]);
    if(qn & 1)
      gen_tar(opts.back()[0], opts.back()[1], opts.back()[2]);
  } else {
    for(int i = 0; i + 1 < qn; i += 2)
      gen_two_line(opts[i][0], opts[i][1], opts[i + 1][0], opts[i + 1][1]);
    if(qn & 1)
      gen_line(opts.back()[0], opts.back()[1]);
  }
  print_ans();
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  vector<vector<bool>> e(n, vector<bool>(n, 0));
  transform(u.begin(), u.end(), v.begin(), v.begin(), [&](int x, int y) {
    e[x - 1][y - 1] = e[y - 1][x - 1] = 1; return y;
  });
  solve(n, m, k, p, e);
}
