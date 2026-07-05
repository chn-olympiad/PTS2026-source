#include<bits/stdc++.h>
#define ll long long
#define rg register
using namespace std;
namespace yl
{
    const int N=200,K=3e3;
    int n,k;char s[N+5],ans[K<<9];

    bool fans;

    void dfs1(const int x,const int len)
    {
        if(fans) return ;
        if(x<1)
        {
            bool f=false;
            for(rg int i=1;i+n-1<=len;++i)
            {
                bool flag=true;
                for(rg int j=1;j<=n;++j)
                    if(s[j]^ans[i+j-1]) flag=false;
                f|=flag;
            }if(!f) return ;
            int cnt=0;
            for(rg int l=1;l<=len;++l)
                for(rg int r=l;r<=len;++r)
                {
                    int res=0;//相等0，s大1，[l,r]大是-1
                    for(rg int i=1;i<=n&&l+i-1<=r;++i)
                        if(s[i]>ans[l+i-1]){res=1;break;}
                        else if(s[i]<ans[l+i-1]){res=-1;break;}
                    if((!res)&&n>r-l+1) res=1;
                    if(res==1) ++cnt;
                }
            if(cnt==k)
                fans=true,
                ans[len+1]=0,
                cout<<(ans+1)<<'\n';
            return ;
        }
        ans[x]='1',dfs1(x-1,len);
        ans[x]='0',dfs1(x-1,len);
    }

    inline void solve(const int C)
    {
        cin>>n>>k>>(s+1);
        if(C<=3)
        {
            fans=false;
            for(rg int i=1;i<=15;++i)
                dfs1(i,i);
            if(!fans) cout<<"Impossible\n";
        }else if(C<=6)
        {
            for(rg int i=1;i<=n;++i)
                ans[i]=s[i];
            k-=n*(n-1)/2;int len=n,cnt=n;
            if(k<0) return cout<<"Impossible\n",void();
            while(k)
                if(k<min(n-1,len+1)) ans[++cnt]='1',len=0;
                else k-=min(n-1,len+1),ans[++cnt]='0';
            ans[++cnt]=0,cout<<(ans+1)<<'\n';
        }else if(C<=9)
        {
            for(rg int i=1;i<=n;++i)
                ans[i]=s[i];
            k-=n*(n-1)/2;int len=n,cnt=n;
            if(k<0) return cout<<"Impossible\n",void();
            while(k>0)
                if(k>=cnt) k-=cnt,ans[++cnt]='0',len=0;
                else k-=max(0,len-n+1),ans[++cnt]='1',++len;
            if(k<0) return cout<<"Impossible\n",void();
            while(cnt) cout<<ans[cnt--];cout<<'\n';
        }else cout<<"Impossible\n";
    }
}

signed main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;cin>>C>>T;while(T--) yl::solve(C);
    return 0;
}