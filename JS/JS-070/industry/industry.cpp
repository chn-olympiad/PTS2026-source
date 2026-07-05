#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); i ++ )
#define DF(i, a, b) for (int i = (a); i >= (b); i -- )
inline void chkmax(int& a, int b) { if (a < b) a = b; }
inline void chkmin(int& a, int b) { if (a > b) a = b; }

const int N = 2010, M = 2 * N;

int c, rk[N][N], n, node[N];
int h[N], e[M], ne[M], idx;
int dep[N];
int cmp[N][N];
vector<int> son[N];

inline void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx ++ ;
}

inline void dfs(int u, int father)
{
    //cout<<"visited "<<u<<" "<<father<<"\n";
    dep[u] = 1;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dfs(j, u);
        //cout<<j<<" is a son of
        son[u].push_back(j);
        chkmax(dep[u], dep[j] + 1);
    }
    //cout<<"dep["<<u<<"] = "<<dep[u]<<"\n";
}

inline bool cmp1(const int& _1, const int &_2){
    return dep[_1] < dep[_2];
}

inline bool cmp2(const int& _1, const int& _2) {
    return cmp[_1][_2] == 1;
}

inline void init(int rt)
{
    F(i, 1, n) son[i].clear(), dep[i] = 0;
    memset(cmp, -1, sizeof cmp);
    dfs(rt, -1);
    F(i, 1, n) node[i] = i;
    sort(node + 1, node + n + 1, cmp1);
    //cout<<"node: ";F(i,1,n)cout<<node[i]<<" ";cout<<"\n";
    //cout<<"dep: ";F(i,1,n)cout<<dep[i]<<" ";cout<<"\n";
    F(i, 1, n) {
        int cmpi = node[i];
        sort(son[cmpi].begin(), son[cmpi].end(), cmp2);
        F(j, 1, i) {
            int cmpj = node[j];
            if (cmpi == cmpj) { cmp[cmpi][cmpj] = 2; continue; }
            int flag = 0, win = 0;
            int sz = min(son[cmpi].size(), son[cmpj].size());
            F(k, 0, sz - 1){
                int tar = cmp[son[cmpi][k]][son[cmpj][k]];
                if (tar != 2) {
                    flag = 1;
                    win = tar;
                    break;
                }
            }
            if (!flag) win = son[cmpi].size() == son[cmpj].size() ? 2 : son[cmpi].size() > son[cmpj].size();
            cmp[cmpi][cmpj] = win, rk[rt][cmpi] += win == 0;
            if (win == 2) cmp[cmpj][cmpi] = 2;
            else cmp[cmpj][cmpi] = win ^ 1;
            rk[rt][cmpj] += cmp[cmpj][cmpi] == 0;
        }
    }
    /*
    cout<<"after comparing "<<rt<<", here is cmp: \n";
    F(i,1,n) {
        F(j,1,n)cout<<cmp[i][j]<<" ";
        cout<<"\n";
    }*/
    //cerr<<"finish performing "<<rt<<endl;
}

signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> c >> n;
    memset(h, -1, sizeof h);
    F(i, 1, n - 1)
    {
        int a, b;
        cin >> a >> b;
        add(a, b), add(b, a);
    }
    F(i, 1, n) init(i);
    int m;
    cin >> m;
    while (m -- )
    {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        cout << (rk[s][t] + 1 <= r) << "\n";
    }
    return 0;
}
