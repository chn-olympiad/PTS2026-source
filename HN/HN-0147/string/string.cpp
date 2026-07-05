#include <fstream>
#include <string>

using namespace std;

const int kMaxN = 1005;

ifstream cin("string.in");
ofstream cout("string.out");

int c, t, n, k, sum, len;
string ori, ans;
char s[kMaxN];

int left(int l, int r) {
  int cnt = 0;
  string t;
  for (int i = l; i <= r; i++) {
    t += s[i];
    cnt += t < ori;
  }
  return cnt;
}

string substr(int l, int r) {
  string res;
  for (int i = l; i <= r; i++) {
    res += s[i];
  }
  return res;
}

int right(int l, int r) {
  int cnt = 0;
  for (int i = l; i <= r; i++) {
    cnt += substr(i, r) < ori;
  }
  return cnt;
}

void dfsRight(int l, int r) {
  if (sum > k || r - l + 1 >= len) {
    return;
  }
  if (sum == k) {
    len = r - l + 1;
    ans = substr(l, r);
    return;
  }
  s[r + 1] = '0';
  int d = right(l, r + 1);
  sum += d;
  dfsRight(l, r + 1);
  sum -= d;

  s[r + 1] = '1';
  d = right(l, r + 1);
  sum += d;
  dfsRight(l, r + 1);
  sum -= d;
}

void dfsLeft(int l, int r) {
  if (sum > k || r - l + 1 >= len) {
    return;
  }
  dfsRight(l, r);

  s[l - 1] = '0';
  int d = left(l - 1, r);
  sum += d;
  dfsLeft(l - 1, r);
  sum -= d;

  s[l - 1] = '1';
  d = left(l - 1, r);
  sum += d;
  dfsLeft(l - 1, r);
  sum -= d;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n >> k >> ori;
    for (int i = 1; i <= n; i++) {
      s[i + n] = ori[i - 1];
    }
    len = 16;
    sum = 0;
    for (int i = 0; i < ori.size(); i++) {
      string t;
      for (int j = i; j < ori.size(); j++){
        t += ori[j];
        sum += t < ori;
      }
    }
    dfsLeft(n + 1, 2 * n);
    if (len != 16) {
      cout << ans << '\n';
    } else {
      cout << "Impossible\n";
    }
  }
  return 0;
}