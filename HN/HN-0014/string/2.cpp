#include<bits/stdc++.h>
using namespace std;
const int N=60;
string s;
int n,m;
string t,ans;
void dfs(int x)
{
    if(ans.size()) return ;
    if(!x)
    {
        int sum=0;
        bool flag=0;
        for(int i=0;i<t.size();i++)
        {
            int j=0;
            while(i+j<t.size()&&j<n&&t[i+j]==s[j]) j++;
            if(j==n) sum+=n-1,flag=1;
            else if(s[j]=='1') sum+=t.size()-i;
            else sum+=j;
        }
        if(!flag) return ;
        if(sum==m) ans=t;
        return ;
    }
    t+='0',dfs(x-1);
    t.back()='1',dfs(x-1);
    t.pop_back();
}
void run()
{
    cin>>n>>m;
    cin>>s,t=ans="";
    for(int i=1;i<=20&&ans.empty();i++) dfs(i);
    if(ans.empty()) cout<<"Impossible\n";
    else cout<<ans.size()<<'\n';
}
int main()
{
    freopen("1.in","r",stdin);
    freopen("2.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) run();
    return 0;
}