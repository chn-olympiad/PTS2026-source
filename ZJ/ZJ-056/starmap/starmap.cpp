#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return ;
}
const int N = 510;
bool mp[N][N]; bitset<N> used[N][N];
int R(int l, int r) {
    return rand() % (r - l + 1) + l;
}
vector<vector<int> > ans;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(int i = 1; i <= n; i++) for(int j = i + 1; j <= n; j++) mp[i][j] = 0;
    for(int i = 0; i < m; i++) mp[u[i]][v[i]] = 1;
    if(k == 2) {
        report(n * (n - 1) / 2);
        for(int i = 1; i <= n; i++) {
            for(int j = i + 1; j <= n; j++) if(!mp[i][j]) {
                invert(vector<int>{i, j});
            }
        }
    }
    else if(k == 3) {
        srand(time(0));
        int sum = m;
        for(int step = 1; step <= p; step++) {
            int i = R(1, n - 2), j = R(i + 1, n - 1), k = R(j + 1, n);
            int cnt = 0;
            while(mp[i][j] + mp[j][k] + mp[i][k] > 1 || used[i][j][k]) {
                if(cnt >= 1000) break;
                cnt++;
                i = R(1, n - 2), j = R(i + 1, n - 1), k = R(j + 1, n);  
            }
            int w = mp[i][j] + mp[j][k] + mp[i][k];
            if(w > 1) continue;
            if(used[i][j][k]) continue;
            sum += 3 - 2 * w;
            used[i][j][k] = 1;
            mp[i][j] ^= 1, mp[i][k] ^= 1, mp[j][k] ^= 1;
            ans.push_back(vector<int>{i, j, k});
            if(sum == n * (n - 1) / 2) break;
        }
        report(sum);
        for(auto it: ans) invert(it);
    }
    else if(n <= 18) {
        srand(time(0));
        int sum = m; vector<int> a; a.resize(k); int tot = k * (k - 1) / 2;
        for(int step = 1; step <= p; step++) {
            int lst = 1; int cnt = tot;
            int st = 0;
            while(cnt * 2 > tot) {
                st++;
                if(st >= 2000) break; lst = 1;
                for(int i = 0; i < k; i++) {
                    a[i] = R(lst, n - k + i + 1);
                    lst = a[i] + 1;
                }
                cnt = 0;
                for(int i = 0; i < k; i++) {
                    for(int j = i + 1; j < k; j++) if(mp[a[i]][a[j]]) cnt++;
                }
            }
            if(cnt * 2 > tot) continue;
            sum += tot - 2 * cnt;
            for(int i = 0; i < k; i++) {
                for(int j = i + 1; j < k; j++) mp[a[i]][a[j]] ^= 1;
            }
            ans.push_back(a);
            if(sum == n * (n - 1) / 2) break;
        }
        report(sum);
        for(auto it: ans) invert(it);
    }
    else {
        report(n * (n - 1) / 2);
    }
}