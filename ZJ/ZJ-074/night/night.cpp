#include<bits/stdc++.h>
#define ll long long
#define rg register
using namespace std;
mt19937 gen(random_device{}());
namespace yl
{
    const int N=250;

    int n,m,a[N+5],b[N+5];

    int q[N<<2],ans[N+5],cnt;bool fans;
    void dfs(const int l,const int r)
    {
        if(fans) return ;
        if(r-l+1<=m)
        {
            for(rg int i=1;i<=m;++i)
                if(q[l+i-1]^b[i]) return ;
            cout<<"Yes\n";
            for(rg int i=1;i<=cnt;++i)
                cout<<ans[i]<<' ';
            cout<<'\n';
            return fans=true,void();
        }
        ++cnt;
        int tmp;
        ans[cnt]=1,tmp=q[r+1],q[r+1]=q[l]^q[l+1],dfs(l+2,r+1),q[r+1]=tmp;
        ans[cnt]=2,tmp=q[l-1],q[l-1]=q[r]^q[r-1],dfs(l-1,r-2),q[l-1]=tmp;
        --cnt;
    }

    inline void solve(const int C)
    {
        cin>>n>>m;
        for(rg int i=1;i<=n;++i) cin>>a[i];
        for(rg int i=1;i<=m;++i) cin>>b[i];
        
        if(n-m<=25)
        {
            for(rg int i=1;i<=n;++i)
                q[n+i]=a[i];
            cnt=fans=false,dfs(n+1,n<<1);
            if(!fans) cout<<"No\n";
        }else
        {
            int res1=0,res2=0;
            for(rg int i=1;i<=n;++i) res1^=a[i];
            for(rg int i=1;i<=m;++i) res2^=b[i];
            if(res1^res2) cout<<"No\n";
            else
            {
                cout<<"Yes\n";
                for(rg int i=1;i+m<=n;++i)
                    cout<<(gen()&1)+1<<' ';
                cout<<'\n';
            }
        }
    }
}

signed main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;cin>>C>>T;while(T--) yl::solve(C);
    return 0;
}