#include <bits/stdc++.h>
using namespace std;

int dp[30030];

int main() {
  for(int i = 2; i <= 30000; i++) {
    int mid = (i + 1) >> 1;
    dp[i] = max(dp[mid], dp[i - mid]) + 1;
  }
  cout << *max_element(dp + 1, dp + 100 + 1) << ' ' << *max_element(dp + 1, dp + 30000 + 1) << '\n';
  return 0;
}
