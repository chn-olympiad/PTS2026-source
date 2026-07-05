#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define fir first
#define sec second
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define lowbit(x) ((x)&(-x))
const int mod=1e9+7;
const int hs_base=331;
int n,k,Ok;
int Tid,T;
string s;
string a[15*14];
void dfs(int n,string ss)
{
    if(Ok==1) return;
    if(ss.size()>=s.size())
    {
        bool ok=0;
        for(int i=0;i<=ss.size()-s.size();i++)
        {
            if(ss.substr(i,s.size())==s)
            {
                ok=1;
            }
        }
        if(ok)
        {
            string sss;
            int len=ss.size(),tot=0;
            for(int l=0;l<len;l++)
            {
                sss.clear();
                for(int r=l;r<len;r++)
                {
                    sss=sss+ss[r];
                    a[++tot]=sss;
                }
            }
            sort(a+1,a+1+tot);
            if(k+1<=tot&&a[k+1]==s&&a[k]!=s)
            {
                Ok=1;
                cout<<ss<<"\n";
                return;
            }
        }
    }
    if(n==15)return ;
    dfs(n+1,ss+'0');
    dfs(n+1,ss+'1');
}
void solve1()
{
    cin>>n>>k>>s;
    string ss;
    Ok=0;
    dfs(0,ss);
    if(!Ok)cout<<"Impossible\n";
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>Tid>>T;
    while(T--)
    {
        solve1();
    }
}
