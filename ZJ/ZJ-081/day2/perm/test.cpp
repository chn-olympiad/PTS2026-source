#include <bits/stdc++.h>
using namespace std;

const int N=105;
int n;
vector<vector<int>> s;
vector<int> a;
bool vis[N];
void dfs(int x)
{
    if(x==n)
    {
        s.push_back(a);
        return;
    }
    for(int i=0;i<n;i++)
    {
        if(vis[i])continue;
        a.push_back(i);
        vis[i]=1;
        dfs(x+1);
        a.pop_back();
        vis[i]=0;
    }
}
int ask(vector<int> w) {
    vector<int> s(n);
    for (int x: w) s[x] = 1;
    for (int i = 0; i < n; i++)
        if (!s[i])
            return i;
    return n;
}
bool check(vector<int> p,vector<int> q)
{
    int n=p.size();
    for (int l = 0; l < n; l++)
    {
        for (int r = l + 1; r < n; r++) {
            int resp = ask(vector<int>(p.begin() + l, p.begin() + r + 1));
            int resq = ask(vector<int>(q.begin() + l, q.begin() + r + 1));
            if (resp != resq)return 0;
        }
    }
    return 1;
}
int main()
{
    cin>>n;
    dfs(0);
    for(auto a:s)
    {
        if(a[0]!=0)continue;
        cout<<">>> ";
        for(auto x:a)cout<<x<<' ';cout<<'\n';
        for(auto b:s)
        {
            if(a==b)continue;
            if(!check(a,b))continue;
            for(auto x:b)cout<<x<<' ';cout<<'\n';
        }
    }
    return 0;
}