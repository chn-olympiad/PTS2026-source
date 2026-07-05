#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

#define cfor(i, a, b) for (int i = a; i <= b; i++)
#define ofor(i, a, b) for (int i = a; i < b; i++)
#define bfor(i, a, b) for (int i = a; i >= b; i--)
#define mset(a, x) memset(a, x, sizeof(a))
#define lowbit(x) (x & (-x))
const int X = 200 + 5;
const int inf = 0x3f3f3f3f;

int C, T, n, K;
bool a[X], b[X];
int cnt;

bool check(int len) {
  vector<string> s;
  cfor (i, 1, len) {
    string tmp = "";
    cfor (j, i, len) {
      tmp += (b[j] ? '1' : '0');
      s.push_back(tmp);
    }
  }
  string A = "";
  cfor (i, 1, n) A += (a[i] ? '1' : '0');
  sort(s.begin(), s.end());
  if (s[K] == A and s[K - 1] != A) return true;
  else return false;
}

void spec_123() {
  cfor (len, n, min(15, 2 * n + 2)) {
    if (len * (len + 1) / 2 <= K) continue;
    cfor (l, 0, len - n) {
      int r = len - n - l;
      ofor (I, 0, (1 << l)) {
        ofor (J, 0, (1 << r)) {
          cnt = 0;
          cfor (i, 1, l) b[++cnt] = ((I >> (i - 1)) & 1);
          cfor (i, 1, n) b[++cnt] = a[i];
          cfor (i, 1, r) b[++cnt] = ((J >> (i - 1)) & 1);
          if (check(len)) {
            cfor (i, 1, len) cout << b[i];
            cout << "\n";
            return;
          }
        }
      }
    }
  }
  cout << "Impossible\n";
  return;
}

int f[3005][3005], g[3005][3005];

int calc(int x) {
  if (x < n) return x * (x + 1) / 2;
  else return n * (n - 1) / 2 + (x - n + 1) * (n - 1);
}
void spec_456() {
  if (n * (n - 1) / 2 > K or n == 1) {
    cout << "Impossible\n";
    return;
  }
  cfor (i, 0, K + 1) {
    cfor (j, 0, K) {
      f[i][j] = inf;
      g[i][j] = -1;
    }
  }
  f[0][0] = 0;
  cfor (i, 1, K + 1) {
    int siz = calc(i);
    cfor (j, 0, K) {
      f[i][j] = f[i - 1][j];
      g[i][j] = g[i - 1][j];
    }
    cfor (j, siz, K) {
      if (f[i][j - siz] + i + 1 < f[i][j]) {
        f[i][j] = f[i][j - siz] + i + 1;
        g[i][j] = i;
      }
    }
  }
  int V = K, now = K + 1;
  while (V) {
    int len = g[now][V];
    if (now != K + 1) cout << 1;
    cfor (i, 1, len) cout << 0;
    now = len;
    V -= calc(len);
  }
  cout << "\n";
  return;
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false); cin.tie(nullptr);
  cin >> C >> T;
  while (T--) {
    cin >> n >> K;
    cfor (i, 1, n) {
      char c;
      cin >> c;
      if (c == '0') a[i] = false;
      else a[i] = true;
    }
    if (C <= 3) spec_123();
    else if (C <= 6) spec_456();
  }
  return 0;
}