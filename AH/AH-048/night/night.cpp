#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back
#define inf 1e18
#define eps 1e-9
#define ppcnt __builtin_popcountll
#define _ctz __builtin_ctzll
#define lb(x) ((x) & -(x))
using namespace std;
using db=double;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=310;
int n,m,a[N],b[N];
namespace bl
{
    vector<int> ans;
    deque<int> cur;
    bool is;
    void dfs()
    {
        if(cur.size()==m)
        {
            bool flag=0;
            rep(i,1,m) flag|=(cur[i-1]!=b[i]);
            if(flag) return;
            cout<<"Yes\n";
            for(auto x:ans) cout<<x<<" ";
            cout<<"\n";
            return is=1,void();
        }
        int x=cur[0],y=cur[1];
        cur.pop_front(),cur.pop_front();
        cur.push_back(x^y);
        ans.pb(1);
        dfs();
        ans.pop_back(),cur.pop_back();
        cur.push_front(y),cur.push_front(x);
        if(is==1) return;
        x=cur.back(),cur.pop_back();
        y=cur.back(),cur.pop_back();
        cur.push_front(x^y),ans.pb(2);
        dfs();
        ans.pop_back(),cur.pop_front();
        cur.push_back(y),cur.push_back(x);
    }
    void calc()
    {
        is=0;ans.clear(),cur.clear();
        cin>>n>>m;
        rep(i,1,n) cin>>a[i],cur.push_back(a[i]);
        rep(i,1,m) cin>>b[i];
        dfs();
        if(!is) cout<<"No\n";
    }
    void solve()
    {
        int T;
        cin>>T;
        while(T--) calc();
    }
};
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C;
    cin>>C;
    if(C<=2) bl::solve();
    else if(C==3)
    {
        int T;
        cin>>T;
        while(T--)
        {
            int sum=0;
            cin>>n>>m;
            rep(i,1,n) cin>>a[i],sum^=a[i];
            rep(i,1,m) cin>>b[i];
            if(sum==b[1])
            {
                cout<<"Yes\n";
                rep(i,1,n-m) cout<<"1 ";
                cout<<"\n";
            }
            else cout<<"No\n";
        }
    }
    else if(C>=7&&C<=11)
    {
        int T;
        cin>>T;
        while(T--)
        {
            int suma=0,sumb=0;
            cin>>n>>m;
            rep(i,1,n) cin>>a[i];
            rep(i,1,m) cin>>b[i];
            int st=1;
            while(st<=m&&a[st]==b[st]) st++;
            if(st==m+1)
            {
                cout<<"Yes\n\n";
                continue;
            }
            int cst=m-st+1;
            vector<vii> f(n+1,vii(cst+1,0)),lst(n+1,vii(cst+1,0));
            f[st-1][0]=1;
            rep(i,st+3,n)
                rep(j,1,cst)
                {
                    int sum=0;
                    per(k,i-1,st-1)
                    {
                        sum^=a[k+1];
                        if((i-k)%3==1&&sum==b[j+st-1]) f[i][j]|=f[k][j-1],lst[i][j]=k;
                    }
                }
            if(!f[n][cst])
            {
                cout<<"No\n";
                continue;
            }
            else cout<<"Yes\n";
            vii res;
            int cur=n,tot=0;
            per(i,cst,1)
            {
                tot++;
                int len=cur-lst[cur][i];
                for(int i=4;i<=len;i+=3)
                    res.pb(2),res.pb(2),res.pb(1);
                res.pop_back();
                cur=lst[cur][i];
            }
            for(auto x:res) cout<<x<<" ";
            rep(i,1,tot) cout<<1<<" ";
            cout<<"\n";
        }
    }
    return 0;
}
