#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

#define cfor(i, a, b) for (int i = a; i <= b; i++)
#define ofor(i, a, b) for (int i = a; i < b; i++)
#define bfor(i, a, b) for (int i = a; i >= b; i--)
#define mset(a, x) memset(a, x, sizeof(a))
#define lowbit(x) (x & (-x))
const int X = 250 + 5;
const int inf = 0x3f3f3f3f;

int C, T;
int n, m;
int a[X], b[X];

void spec_12() {
  ofor (S, 0, (1 << (n - m))) {
    deque<int> q;
    cfor (i, 1, n) q.push_back(a[i]);
    cfor (i, 1, n - m) {
      if ((S >> (i - 1)) & 1) {
        int x = q.back(); q.pop_back();
        int y = q.back(); q.pop_back();
        q.push_front(x ^ y);
      }
      else {
        int x = q.front(); q.pop_front();
        int y = q.front(); q.pop_front();
        q.push_back(x ^ y);
      }
    }
    bool flag = true;
    cfor (i, 1, m) {
      if (q.front() != b[i]) {
        flag = false;
        break;
      }
      q.pop_front();
    }
    if (flag) {
      cout << "Yes\n";
      cfor (i, 1, n - m)
        cout << ((S >> (i - 1)) & 1) + 1 << " ";
      cout << "\n";
      return;
    }
  }
  cout << "No\n";
  return;
}

void spec_3() {
  cout << "Yes\n";
  cfor (i, 1, n - m) cout << "1 ";
  return;
}

deque<pair<int, int>> q;
vector<int> ans;
bool test1() {
  auto x = q.front(); q.pop_front();
  auto y = q.front(); q.pop_front();
  if (x.second == y.second) {
    q.push_back({x.first ^ y.first, x.second});
    ans.push_back(1);
    return true;
  }
  q.push_front(y);
  q.push_front(x);
  return false;
}

bool test2() {
  auto x = q.back(); q.pop_back();
  auto y = q.back(); q.pop_back();
  if (x.second == y.second) {
    q.push_front({x.first ^ y.first, x.second});
    ans.push_back(2);
    return true;
  }
  q.push_back(y);
  q.push_back(x);
  return false;
}

int sum[X];
void spec_456() {
  cfor (i, 1, n) sum[i] = sum[i - 1] ^ a[i];
  cfor (i, 1, n) {
    cfor (j, i, n) {
      if (sum[j] ^ sum[i - 1] == b[1] or sum[j] ^ sum[i - 1] == b[2]) {
        q.clear();
        ans.clear();
        cfor (k, 1, n) {
          if (k >= i and k <= j) q.push_back({a[k], 1});
          else q.push_back({a[k], 2});
        }
        cfor (k, 1, n - m) {
          if (test1()) continue;
          if (test2()) continue;
          break;
        }
        auto x = q.front(); q.pop_front();
        auto y = q.front(); q.pop_front();
        if (x.first == b[1] and y.first == b[2]) {
          cout << "Yes\n";
          for (int tmp: ans) cout << tmp << " ";
          cout << "\n";
          return;
        }
      }
    }
  }
  cout << "No\n";
  return;
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(false); cin.tie(nullptr);
  cin >> C >> T;
  while (T--) {
    cin >> n >> m;
    cfor (i, 1, n) cin >> a[i];
    cfor (i, 1, m) cin >> b[i];
    int suma = 0, sumb = 0;
    cfor (i, 1, n) suma ^= a[i];
    cfor (i, 1, m) sumb ^= b[i];
    if (suma != sumb) {
      cout << "No\n";
      continue;
    }
    if (C <= 2) spec_12();
    else if (C == 3) spec_3();
    else if (C <= 6) spec_456();
  }
  return 0;
}