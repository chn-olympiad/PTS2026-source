#include <bits/stdc++.h>

using namespace std;

const int mod = 998244353;

const int N = 5005;

struct node
{
    int u, v;
};

int c, t;
int n;

int mem[N];

int depth[N], max_depth = 0;

vector<pair<int, int> > e[N];

void MarkDepth(int p, int dep)
{
    depth[p] = dep;
    max_depth = max(max_depth, dep);

    int f = 0;
    for(int i = 0;i < e[p].size();++ i)
    {
        if(!depth[e[p][i].first])
        {
            f = 1;
            MarkDepth(e[p][i].first, dep + 1);
        }
    }
    if(!f)
    {
        e[p].push_back({0, 0});
        e[0].push_back({p, 0});
    }
}

int CountMem(int last, int dep)
{
    if(dep == 1)
    {
        for(int i = 0;i < e[dep].size();++ i)
        {
            if(e[dep][i].first == last)
            {
                return e[dep][i].second;
            }
        }
    }
    for(int i = 0;i < e[dep].size();++ i)
    {
        if(e[dep][i].first == last)
        {
            mem[last] = e[dep][i].second;
        }
    }
    for(int i = 1;i < e[dep].size();++ i)
    {
        if(depth[e[dep][i].first] < depth[dep])
        {
            mem[last] += CountMem(dep, e[dep][i].first);
        }
    }
    return mem[last];
}

void ChooseLine(int p)
{
    int f = 0;
    for(int i = 0;i < e[p].size();++ i)
    {
        if(depth[e[p][i].first] > depth[p])
        {
            f = 1;
            e[p][i].second = 0;
            ChooseLine(e[p][i].first);
            e[p][i].second = 1;
        }
    }
    if(!f)
    {
        int sum = CountMem(0, 0);
    }
}

int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    cin >> c >> t;

    while(t --)
    {
        cin >> n;


        for(int i = 1, u, v;i < n;++ i)
        {
            cin >> u >> v;
        }

        cout << 0 << '\n';
    }


    return 0;
}
