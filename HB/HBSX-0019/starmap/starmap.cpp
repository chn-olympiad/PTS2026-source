#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;

gp_hash_table <int, int> mp;

int main() {
    mp[1] = INT_MIN, mp[INT_MAX] = 1;
    mp[5] = 3, mp[9] = 4;

    cout << 3 << '\n';

    return 0;
}