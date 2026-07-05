#include <bits/stdc++.h>
#include "perm.h"

namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

#include "perm.h"

namespace collide {
  int ans[30030], typ;
}

void init(int c, int t) {collide::typ = (c == 9 || c == 10);}
std::vector<int> perm(int n) {
  if(collide::typ) {
    collide::ans[0] = 0;
    int pre = 1, j = 1;
    for(int i = 1; i < n; i++) {
      int tmp = query(0, i);
      if(tmp != pre) {
        // fan3 shou3 ju3 bao4 pre
        collide::ans[i] = pre;
        for(int c = pre + 1; j < i && c < tmp; j++) if(!collide::ans[j]) collide::ans[j] = c++;
        pre = tmp;
      }
    }
  }else {
    for(int i = 0; i < n; i++) collide::ans[i] = 0;
    int l = 0, r = n - 1;
    for(; l < r; ) {
      int mid = (l + r) >> 1;
      int tmp = query(l, mid);
      if(tmp) r = mid;
      else l = mid + 1;
    }
    if(query(0, l) > 1) {
      int pre = 1, j = l - 1;
      for(int i = l - 1; i >= 0; i--) {
        int tmp = query(i, l);
        if(tmp != pre) {
          collide::ans[i] = pre;
          for(int c = pre + 1; j > i && c < tmp; j--) if(j != l && !collide::ans[j]) collide::ans[j] = c++;
          pre = tmp;
        }
      }
      j = 0;
      for(int i = l + 1; i < n; i++) {
        int tmp = query(0, i);
        if(tmp != pre) {
          collide::ans[i] = pre;
          for(int c = pre + 1; j < i && c < tmp; j++) if(j != l && !collide::ans[j]) collide::ans[j] = c++;
          pre = tmp;
        }
      }
    }else {
      int pre = 1, j = l + 1;
      for(int i = l + 1; i < n; i++) {
        int tmp = query(l, i);
        if(tmp != pre) {
          collide::ans[i] = pre;
          for(int c = pre + 1; j < i && c < tmp; j++) if(j != l && !collide::ans[j]) collide::ans[j] = c++;
          pre = tmp;
        }
      }
      j = n - 1;
      for(int i = l - 1; i >= 0; i--) {
        int tmp = query(i, n - 1);
        if(tmp != pre) {
          collide::ans[i] = pre;
          for(int c = pre + 1; j > i && c < tmp; j--) if(j != l && !collide::ans[j]) collide::ans[j] = c++;
          pre = tmp;
        }
      }
    }
  }
  std::vector<int> res;
  for(int i = 0; i < n; i++) res.push_back(collide::ans[i]);
  for(auto i : res) std::cout << i << ' ';
  std::cout << '\n';
  return res;
}

signed main() {
  //freopen("perm2.in", "r", stdin);
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    std::cout << i << ' ' << l << ' ' << r << ' ' << resp << ' ' << resq << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
