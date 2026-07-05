#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> e[100];
string dt[100];
vector<int> c[100];
vector<int> P; int id[100];
void dfs(int u, int fa){
    dt[u] += "{";
    for (int v : e[u])if (v ^ fa)dfs(v, u), dt[u] += dt[v], c[u].emplace_back(v), c[u].insert(c[u].end(), c[v].begin(), c[v].end());
    dt[u] += "}";
    P.emplace_back(u);
    id[u] = P.size();
}
enum class order {
    less = -1,
    equal = 0,
    greater = 1
};
order operator - (order a){
    return (order)(-(int)a);
}
order o[100][100];
int main(){
    cin >> n >> n;
    for (int i = 1, u, v; i < n; ++i){
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    dfs(1, 0);
    auto cmp = [](int u, int v){
        return o[u][v] == order::greater;
    };
    for (int u : P){
        sort(c[u].begin(), c[u].end(), cmp);
        for (int v : P)if (id[u] >= id[v]){
            if (u == v)o[u][v] = order::equal;
            else {
                o[u][v] = [&]{
                    int p = c[u].size(), q = c[v].size();
                    int t = min(p, q);
                    for (int i = 0; i < t; ++i){
                        if (o[c[u][i]][c[v][i]] == order::less)return order::less;
                        if (o[c[u][i]][c[v][i]] == order::greater)return order::greater;
                    }
                    return p == q? order::equal : p < q? order::less : order::greater;
                }();
                o[v][u] = -o[u][v];
            }
        }
    }
    vector<pair<int, int> > V;
    for (int y = 1; y <= n; ++y){
        int s = 1;
        for (int z = 1; z <= n; ++z)s += o[z][y] == order::greater;
        V.emplace_back(s, y);
    }
    sort(V.begin(), V.end());
    for (auto [a, b] : V)clog << b << ":" << a << ":" << dt[b] << endl;
    return 0;
}

/*


{
    {
        {
            {
                {}
                {
                    {
                        {
                            {
                                {
                                    {}
                                }
                                {
                                    {}
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    {
        {
            {
                {
                    {
                        {}
                    }
                    {}
                    {
                        {}
                    }
                }
            }
        }
        {}
    }
}

*/