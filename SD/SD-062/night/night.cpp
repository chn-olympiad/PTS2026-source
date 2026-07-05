#include<bits/stdc++.h>
#define fo(i,a,b) for(int i=(a);i<=(b);i++)
using namespace std;
constexpr int N = 300;

int n, m, a[N], b[N];
namespace _12 {
deque<int> Q;
int op[N], done;
void dfs(deque<int> Q, int dep) {
  if(done)  return ;
  if(Q.size() == m) {
    int res = 1;
    fo(i, 1, m)
    if(Q[i - 1] != b[i])  res = 0;
    if(res) {
      cout << "Yes\n";
      fo(i, 1, dep - 1) cout << op[i] << " ";
      cout << "\n";
      done = 1;
    }
    return ;
  }
  int sz = Q.size();
  {
    deque<int> P = Q;
    P.push_back(Q[0]^Q[1]);
    P.pop_front(), P.pop_front();
    op[dep] = 1, dfs(P, dep + 1);
  }
  if(done)  return ;
  {
    deque<int> P = Q;
    P.push_front(Q[sz - 1]^Q[sz - 2]);
    P.pop_back(), P.pop_back();
    op[dep] = 2, dfs(P, dep + 1);
  }
}
void main() {
  done = 0;
  Q.clear();
  fo(i, 1, n) Q.push_back(a[i]);
  dfs(Q, 1);
  if(done == 0)
    cout << "No\n";
}
}
namespace _3 {
void main() {
  int x = 0, y = 0;
  fo(i, 1, n) x ^= a[i];
  fo(i, 1, m) y ^= b[i];
  if(x != y)
    cout << "No\n";
  else {
    cout << "Yes\n";
    fo(i, 1, n - m) cout << "1 ";
    cout << "\n";
  }
}
}
namespace _456 {
int s[N], done, ptr;
deque<int> Q, A;
void try1() {
  deque<int> P = Q, B = A;
  vector<int> op;
  while(P.size() > m) {
    int sz = P.size() - 1;
    if(P[0] == P[1]) {
      op.push_back(1);
      P.push_back(P[0]);
      B.push_back(B[0]^B[1]);
      P.pop_front(), P.pop_front();
      B.pop_front(), B.pop_front();
    } else if(P[sz] == P[sz - 1]) {
      op.push_back(2);
      P.push_front(P[sz]);
      B.push_front(B[sz]^B[sz - 1]);
      P.pop_back(), P.pop_back();
      B.pop_back(), B.pop_back();
    } else {
      break;
    }
  }
  if(P.size() == m && B[0] == b[1] && B[1] == b[2]) {
    done = 1;
    cout << "Yes\n";
    for(int i : op)
      cout << i << " ";
    cout << "\n";
  }
}
void try2() {
  deque<int> P = Q, B = A;
  vector<int> op;
  while(P.size() > m) {
    int sz = P.size() - 1;
    if(P[sz] == P[sz - 1]) {
      op.push_back(2);
      P.push_front(P[sz]);
      B.push_front(B[sz]^B[sz - 1]);
      P.pop_back(), P.pop_back();
      B.pop_back(), B.pop_back();
    } else if(P[0] == P[1]) {
      op.push_back(1);
      P.push_back(P[0]);
      B.push_back(B[0]^B[1]);
      P.pop_front(), P.pop_front();
      B.pop_front(), B.pop_front();
    } else {
      break;
    }
  }
  if(P.size() == m && B[0] == b[1] && B[1] == b[2]) {
    done = 1;
    cout << "Yes\n";
    for(int i : op)
      cout << i << " ";
    cout << "\n";
  }
}
void main() {
  done = 0;
  A.clear();
  fo(i, 1, n) s[i] = s[i - 1] ^ a[i], A.push_back(a[i]);
  int x = 0, y = 0;
  fo(i, 1, n) x ^= a[i];
  fo(i, 1, m) y ^= b[i];
  if(x != y) {
    cout << "No\n";
    return ;
  }
  int L = -1, R = -1;
  fo(i, 1, n) fo(j, i, n) {
    int X = s[i - 1] ^ s[j], Y = s[n] ^ X;
    if(X == b[1] && Y == b[2])  L = i, R = j;
    if(X == b[2] && Y == b[1])  L = i, R = j;
  }
  assert(L != -1);
  cerr << L << " " << R << "\n";
  Q.clear();
  fo(i, 1, n) if(L <= i && i <= R)
    Q.push_back(0);
  else
    Q.push_back(1);
  try1();
  if(!done)
    try2();
  if(!done)
    cout << "No\n";
}
}
int main() {
  ios::sync_with_stdio(0);
  cin.tie(nullptr);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  int c, t;
  cin >> c >> t;
  while(t--) {
    cin >> n >> m;
    fo(i, 1, n) cin >> a[i];
    fo(i, 1, m) cin >> b[i];
    if(1 <= c && c <= 2)  _12::main();
    if(c == 3)  _3::main();
    if(4 <= c && c <= 6)  _456::main();
  }
}

