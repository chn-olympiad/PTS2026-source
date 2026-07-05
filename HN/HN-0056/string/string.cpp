#include <iostream>
#include <vector>
using namespace std;
int C, T;
int n, k;
string s;

namespace case1 {
bool check (string t) {
  int sum = 0;
  // cerr << t.size () << endl;
  bool flag = false;
  vector <string> p; 
  for (int i = 0; i < t.size (); i++) {
    string tmp;
    for (int j = i; j < t.size (); j++) {
      tmp.push_back (t[j]);
      if (tmp == s) flag = true;
      if (tmp < s) sum++;
    }
  }
  cerr << sum << endl;
  return sum == k && flag;
}
void solve1 () {
  bool flag = false;
  string ans;
  for (int len = n; !flag && len <= 15; len++) {
    for (int v = 0; v < (1 << len) && !flag; v++) {
      string t = "";
      int x = v; 
      while (x)
        t.push_back ((x & 1) + '0'), x >>= 1;
      while (t.size () < len) t.push_back ('0');
      if (check (t)) {
        flag = true;
        ans = t;
      }
    }
  }
  if (flag) {
    cout << ans << '\n';
  } else {
    cout << "Impossible\n";
  }
}
}

namespace case2 {
int len;
void output (int x) {
  len += x;
  while (x--) cout << '0';
}

void solve () {
  len = 0;
  int sum = (n - 1) * n / 2;
  int m = n;
  while (sum + n <= k) {
    m++; sum += n - 1;
  }
  if (sum > k) {
    cout << "Impossible\n";
    return;

  }
  output (m);
  while (sum < k) {
    cout << '1';
    len++;
    int x = 1;
    while ((x + 1) * (x + 2) / 2 + sum <= k) x++;
    sum += (x + 1) * x / 2;
    output (x);
  }
  cout << '\n';
  cerr << len << endl;
}

}
int main () {
  freopen ("string.in", "r", stdin);
  freopen ("string.out", "w", stdout);
  cin.tie (0)->sync_with_stdio (false);
  cin >> C >> T;
  while (T--) {
    cin >> n >> k;
    cin >> s;
    if (C <= 3) {
      case1::solve1();
    } else if (C <= 6) {
      case2::solve ();
    }
  }
  return 0;
}

/*
g++ -std=gnu++14 -o2 string.cpp -o string && ./string
*/