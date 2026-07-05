#include <bits/stdc++.h>
#include "starmap.h"
#define int long long
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    vector<vector<int> > b(n + 55, vector<int>(n + 55, 1));
    for (int i = 1;i <= n;i++)
        for (int j = 1;j <= n;j++) b[i][j] = 1;
    for (int i = 0;i < m;i++)
        b[u[i]][v[i]] = b[v[i]][u[i]] = 0;
    vector<vector<int> > ans;
    for (int i = 1;i <= n;i++) {
        for (int j = i + 1;j <= n;j++) {
            for (int t = j + 1;t <= n;t++) {
                if (ans.size() < p && b[i][j] && b[j][t] && b[i][t]) {
                    b[i][j] ^= 1, b[j][t] ^= 1, b[i][t] ^= 1;
                    ans.push_back(vector<int>{i, j, t});
                }
            }
        }
    }
    for (int i = 1;i <= n;i++) {
        for (int j = i + 1;j <= n;j++) {
            for (int t = j + 1;t <= n;t++) {
                if (ans.size() < p && b[i][j] + b[j][t] + b[i][t] == 2) {
                    b[i][j] ^= 1, b[j][t] ^= 1, b[i][t] ^= 1;
                    ans.push_back(vector<int>{i, j, t});
                }
            }
        }
    }
    int sum = 0;
    for (int i = 1;i <= n;i++)
        for (int j = i + 1;j <= n;j++)
            sum += (1 - b[i][j]);
    report(sum);
    for (auto uu : ans) invert(uu);
}
/*
[0, 8] + [0, 10] + [0, 12] + [0, 100] + 0 + [0, 4] = [0, 134]
你猜猜我为什么要把这段话放在 starmap 里啊。
星图？行图！你说的对但是制图之体有六，后面忘了。
省选 = NOIp + 6。
退役快乐！
去学有趣的 whk 力！
md 我在说些什么。
有无好心人士送我上迷惑行为大赏。
*/
