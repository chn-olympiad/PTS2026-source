#include <bits/stdc++.h>
#define int long long
using namespace std;

const int NR = 2000, MR = 2000;
int c, n, m, ct;
struct node
{
    int num, val;
}dep[NR + 7];
int head[NR + 7], ver[MR * 2 + 7], nxt[MR * 2 + 7], tot = 0;
int f[NR + 7][NR + 7], fa[NR + 7];

struct sest
{
    vector<int> son;
    int num;
}pot[NR + 7];


int temp[NR + 7];
int pre, id;

void add(int u, int v)
{
    ver[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int father)
{
    //if(ct == 13) cout << u << "a" << father<< endl;
    //depk[u].val = depk[father].val + 1;
    fa[u] = father;
    int mx = 0;
    for(int i = head[u]; i; i = nxt[i])
    {
        int v = ver[i];
        if(v == father) continue;
        dfs(v, u);
        mx = max(mx, dep[v].val);
    }
    dep[u].val = mx + 1;
}

bool cmp(node u, node v)
{
    if(u.val != v.val) return u.val < v.val;
    return u.num < v.num;
}



bool cmp1(int u, int v)
{
    if(pot[u].son.size() == 0 && pot[v].son.size() == 0) return true;
    for(int i = 0; i < min(pot[u].son.size(), pot[v].son.size()); i++)
    {
        if(pot[u].son[i] != pot[v].son[i]) return pot[u].son[i] >= pot[v].son[i];
    }
    return pot[u].son.size() >= pot[v].son.size();
}

bool check(int u, int v)
{
    if(pot[u].son.size() == 0 && pot[v].son.size() == 0) return true;
    if(pot[u].son.size() != pot[v].son.size()) return false;
    for(int i = 0; i < pot[u].son.size(); i++)
    {
        if(pot[u].son[i] != pot[v].son[i]) return false;
    }
    return true;
}

int tes[NR + 7];
void qp(vector<int> &q, int l, int r)
{
    if(l == r) return;
    int mid = (l + r) / 2;
    qp(q, l, mid), qp(q, mid + 1, r);
    int id1 = l, id2 = mid + 1;
    for(int i = l; i <= r; i++)
    {
        if(id1 > mid || id2 > r)
        {
            while(id1 <= mid)
            {
                tes[i++] = q[id1++];
            }
            while(id2 <= r)
            {
                tes[i++] = q[id2++];
            }
        }
        if(q[id1] > q[id2]) tes[i] = q[id1], id1++;
        else tes[i] = q[id2], id2++;
    }
    for(int i = l; i <= r; i++)
        q[i] = tes[i];
}

signed main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1; i <= n; i++)
        dep[i].num = i;
    int x, y;
    for(int i = 1; i <= n - 1; i++)
    {
        scanf("%lld%lld", &x, &y);
        add(x, y), add(y, x);
    }
    cin >> m;
    int s, t, ox, oy, r;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            dep[j].num = j;
        ct = i;
        dfs(ct, 0);
        //cout << ct << endl;
        sort(dep + 1, dep + n + 1, cmp);
       /*
        for(int j = 1; j <= n; j++)
            printf("%lld %lld %lld %lld\n", i, j, dep[j].num, dep[j].val);
        */
        for(int j = 1; j <= n; j++)
        {
            pre = dep[j].val, id = 0;

            while(dep[j].val == pre && j <= n)
            {
                int u = dep[j].num;
                temp[++id] = u;
                //if(i == 13) cout << u << "a" << " ";
                pot[u].son.clear();
                for(int k = head[u]; k; k = nxt[k])
                {
                    int v = ver[k];
                    if(v != fa[u]) pot[u].son.push_back(f[ct][v]);
                }
                qp(pot[u].son, 0, pot[u].son.size());
                j++;

            }
            j--;
            sort(temp + 1, temp + id + 1, cmp1);
            for(int k = 1; k <= id; k++)
            {
                int cnt = 0;
                //if(i == 13 && j == 12 && k == 1) cout << id << "a" << check(temp[1], temp[4]) << endl;
                //cout << temp[k + 1] << " " << temp[k] << endl;
                //cout << pot[temp[k + 1]].son.size()  << " " <<  pot[temp[k]].son.size() << endl;
                while(check(temp[k + cnt], temp[k]) && k + cnt <= id)
                {
                    f[ct][temp[k + cnt]] = n - j + k;
                    //cout << temp[k + cnt] << " " << f[ct][temp[k + cnt]]<< endl;
                    cnt++;
                    if(i == 13)
                    {
                        //cout << temp[k + cnt] <<" " << temp[k] << "a";
                        //if(pot[temp[k + cnt]].son.size() != 0)cout << pot[temp[k + cnt]].son[1] <<" " << pot[temp[k]].son[1] << "b";
                    }
                    //if(i == 13) cout << check(temp[k + cnt], temp[k]) << endl;
                }
                //if(i == 13) cout << endl;
                k = k + cnt - 1;
            }
        }
    }
/*
    cout << "a" << endl;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            printf("%lld ", f[i][j]);
        cout << endl;
    }
*/
    while(m--)
    {
        scanf("%lld%lld%lld%lld%lld", &s, &t, &ox, &oy, &r);
        if(ox == 0 && oy == 0)
        {
            if(f[s][t] <= r) cout << "1" << endl;
            else cout << "0" << endl;
        }
    }
    return 0;
}
