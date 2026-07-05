#include <bits/stdc++.h>
using namespace std;
const int N = 2e2 + 5;
string s,nw;
int n,k,sz,fnd;
bool check()
{
    int t = 0;
    for(int i = 0;i<=sz-n;i++)
    {
        int t2 = 1;
        for(int j = 0;j<n;j++)
            if(s[j] != nw[i+j])
            {
                t2 = 0;
                break;
            }
        if(t2)
        {
            t = 1;
            break;
        }
    }
    if(!t)  return 0;
    int ts = 0;
    for(int i = 0;i<sz;i++)
    {
        int t2 = 1;
        for(int j = 0;j<n && i+j < sz;j++)
            if(s[j] != nw[i+j])
            {
                if(s[j] < nw[i+j])   ts += j;
                else    ts += (sz-i);
                t2 = 0;
                break;
            }
        if(t2)  ts += min(n-1,sz-i);
    }
    // cout << s <<" ";
    // for(int i = 0;i<sz;i++) cout << nw[i];
    // cout <<" " << ts <<"\n";
    return ts == k;
}
void dfs(int u)
{
    if(u == sz)
    {
        if(!check())  return ;
        fnd = 1;
        // cout <<"aaaaaaaaaaaa\n";
        for(int i = 0;i<sz;i++) cout << nw[i];
        cout <<"\n";
        return ;
    }
    nw[u] = '0';
    dfs(u+1);
    if(fnd) return ;
    nw[u] = '1';
    dfs(u+1);
    if(fnd) return ;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int id,t;
    cin >> id >> t;
    while(t--)
    {
        cin >> n >> k;
        cin >> s;
        fnd = 0;
        for(int i = n;i<=15;i++)
        {
            sz = i;
            dfs(0);
            if(fnd) break;
        }
        if(!fnd)    cout <<"Impossible\n";
    }
    return 0;
}