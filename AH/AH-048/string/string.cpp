#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back
#define inf 2e9
#define eps 1e-9
#define ppcnt __builtin_popcountll
#define _ctz __builtin_ctzll
#define lb(x) ((x) & -(x))
using namespace std;
using db=double;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=2010;
namespace all0
{
    int val[N],f[N][N],lst[N][N];
    void calc()
    {
        int n,k;
        string s;
        cin>>n>>k>>s;
        if(n==1) return puts("Impossible"),void();
        rep(i,0,k)
            rep(j,0,k) f[i][j]=inf;
        f[0][0]=0;
        rep(i,1,k)
        {
            if(i>=n-1) val[i]=(i+i-n+2)*(n-1)/2;
            else val[i]=i*(i+1)/2;
            rep(j,0,k)
                f[i][j]=f[i-1][j],lst[i][j]=0;
            rep(j,0,k-val[i])
                if(f[i][j+val[i]]>f[i][j]+i+1)
                    f[i][j+val[i]]=f[i][j]+i+1,lst[i][j+val[i]]=lst[i][j]+1;
        }
        if(f[k][k]==inf) return puts("Impossible"),void();
        vector<int> res;
        int cur=k;
        bool vis=0;
        per(i,k,1)
        {
            rep(j,1,lst[i][cur]) res.pb(i);
            if(i>=n&&lst[i][cur]) vis=1;
            cur-=val[i]*lst[i][cur];
        }
        if(!vis) return puts("Impossible"),void();
        rep(i,0,res.size()-2)
        {
            rep(j,1,res[i]) cout<<"0";
            cout<<"1";
        }
        rep(i,1,res.back()) cout<<"0";
        cout<<"\n";
    }
    void solve()
    {
        int T;
        cin>>T;
        while(T--) calc();
    }
};
namespace bl
{
    void calc()
    {
        int n,k;
        string s;
        cin>>n>>k>>s;
        rep(len,n,15)
        {
            rep(S,0,(1<<len)-1)
            {
                string x="";
                rep(i,0,len-1) x+=((S>>i)&1)+'0';
                bool vis=0;
                rep(i,0,len-n)
                    if(x.substr(i,n)==s){vis=1;break;};
                if(!vis) continue;
                int tot=0;
                rep(i,0,len-1)
                    rep(j,i,len-1) if(x.substr(i,j-i+1)<s) tot++;
                if(tot==k) return cout<<x<<"\n",void();
            }
        }
        cout<<"Impossible\n";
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
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C;
    cin>>C;
    if(C<=3) bl::solve();
    if(C>=4&&C<=6)all0::solve();
    return 0;
}

