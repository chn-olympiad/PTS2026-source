#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5005,P=998244353,g=3,gi=332748118;
int f[maxn][maxn*2],n,invv[maxn*2],maxlen[maxn],top,pre[maxn][maxn*2],siz[maxn],limit,rev[maxn*2],ppre[maxn][maxn*2],premaxlen[maxn],edmaxlen[maxn],l=0,ed[maxn][maxn*2],eed[maxn][maxn*2],linshi[maxn*2],linshi1[maxn*2],ans,b[maxn*2],c[maxn*2],d[maxn*2],e[maxn*2];
vector<int>vt[maxn];
int qpow(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1)
            ans=ans*a%P;
        a=a*a%P;
        b>>=1;
    }
    return ans;
}
void ntt(int *a,int op)
{
    for(int i=0;i<limit;i++)
        if(i<rev[i])
            swap(a[i],a[rev[i]]);
    for(int mid=1;mid<limit;mid<<=1)
    {
        int wn=qpow(op==1?g:gi,(P-1)/(mid<<1));
        // cout<<wn<<"\n";
        for(int i=0;i<limit;i+=(mid<<1))
        {
            int w=1;
            for(int j=0;j<mid;j++,w=w*wn%P)
            {
                int x=a[i+j],y=a[i+j+mid]*w%P;
                a[i+j]=(x+y)%P;
                a[i+j+mid]=(x-y+P)%P;
            }
        }
    }
}

void dfs(int x,int fa)
{
    maxlen[x]=siz[x]=1;

    int u=0;
    vector<int>st;
    st.push_back(0);
    for(int v:vt[x])
        if(v!=fa)
        {
            dfs(v,x);maxlen[x]=max(maxlen[x],maxlen[v]+1);st.push_back(v);siz[x]+=siz[v];
        }
    top=st.size()-1;
    int maxi=0;
    for(int i=0;i<=siz[x]*2;i++)
        pre[x][i]=0;
    for(int i=0;i<=maxlen[x]*2;i++)
        f[x][i]=0;
    if(top==1)
    {
        int v=st[1];
        for(int i=1;i<=maxlen[x];i++)
        {
            f[x][i]=f[v][i-1];
        }
    //     cout<<x<<"\n";
    // for(int i=0;i<=maxlen[x];i++)
    //     cout<<f[x][i]<<" ";
    // cout<<"\n";
        return;
    }
    // cout<<x<<"\n";
    if(top)
    {
        int v=st[1];
        maxi=maxlen[v];
        for(int i=0;i<=maxi;i++)
            pre[x][i]=f[v][i];
        for(int i=0;i<=maxi;i++)
            ppre[1][i]=pre[x][i];
        premaxlen[1]=maxi;
    }
    for(int oo=2;oo<=top;oo++)
    {
        int v=st[oo];
        // cout<<v<<"\n";
        l=0;
        limit=1;
        int n=maxi,m=maxlen[v];
        // cout<<n<<" "<<m<<"\n";
        while(limit<=n+m)
        {
            limit<<=1;
            l++;
        }
        for(int i=0;i<limit;i++)
            linshi[i]=0;
        for(int i=0;i<=m;i++)
            linshi[i]=f[v][i];
        for(int i=0;i<limit;i++)
        rev[i]=(rev[i>>1]>>1)|((i&1)<<(l-1));
        // for(int i=0;i<limit;i++)
        //     cout<<pre[x][i]<<" ";
        ntt(pre[x],1);
        ntt(linshi,1);
        // for(int i=0;i<limit;i++)
        //     cout<<pre[x][i]<<" ";
        // cout<<"\n";
        for(int i=0;i<limit;i++)
            pre[x][i]=pre[x][i]*linshi[i]%P;
        ntt(pre[x],-1);
        int inv=qpow(limit,P-2);
        for(int i=0;i<=n+m;i++)
            pre[x][i]=pre[x][i]*inv%P;
        maxi=n+m;
        for(int i=0;i<=maxi;i++)
            ppre[oo][i]=pre[x][i];
        premaxlen[oo]=maxi;
    }
    if(top)
    {
        int v=st[top];
        maxi=maxlen[v];
        for(int i=0;i<=maxi;i++)
            ed[x][i]=f[v][i];
        for(int i=0;i<limit;i++)
            eed[top][i]=ed[x][i];
        edmaxlen[top]=maxi;
    }
    // cout<<x<<"\n";
      for(int oo=top-1;oo>=1;oo--)
    {
        int v=st[oo];
        // cout<<v<<"\n";
        l=0;
        limit=1;
        int n=maxi,m=maxlen[v];
        // cout<<n<<" "<<m<<"\n";
        while(limit<=n+m)
        {
            limit<<=1;
            l++;
        }
        for(int i=0;i<limit;i++)
            linshi[i]=0;
        for(int i=0;i<=m;i++)
            linshi[i]=f[v][i];
        for(int i=0;i<limit;i++)
        rev[i]=(rev[i>>1]>>1)|((i&1)<<(l-1));
        // for(int i=0;i<limit;i++)
        //     cout<<ed[x][i]<<" ";
        ntt(ed[x],1);
        ntt(linshi,1);
        // for(int i=0;i<limit;i++)
        //     cout<<ed[x][i]<<" ";
        // cout<<"\n";
        for(int i=0;i<limit;i++)
            ed[x][i]=ed[x][i]*linshi[i]%P;
        ntt(ed[x],-1);
        int inv=qpow(limit,P-2);
        for(int i=0;i<=n+m;i++)
            ed[x][i]=ed[x][i]*inv%P;
        maxi=n+m;
        for(int i=0;i<limit;i++)
            eed[oo][i]=ed[x][i];
         edmaxlen[oo]=maxi;
        //  if(oo==2)
        //  {
        //      cout<<edmaxlen[oo]<<" 114514\n";
        //  }
    }
    // cout<<x<<"\n";
    for(int oo=1;oo<=top;oo++)
    {
        // cout<<x<<" "<<oo<<" "<<top<<"\n";
        int v=st[oo];
        if(oo!=1&&oo!=top)
        {
            int n=premaxlen[oo-1],m=edmaxlen[oo+1];
            // cout<<n<<" "<<m<<"\n";
            limit=1;
            l=0;
            while(limit<=n+m)
            {
                limit<<=1;
                l++;
            }
              for(int i=0;i<limit;i++)
            linshi[i]=0;
                    for(int i=0;i<=n;i++)
                    {
                        linshi[i]=ppre[oo-1][i];
                        // cout<<linshi[i]<<"\n";
                    }
                    for(int i=0;i<limit;i++)
                        linshi1[i]=0;
                    for(int i=0;i<=m;i++)
                        linshi1[i]=eed[oo+1][i];  
                for(int i=0;i<limit;i++)
                        rev[i]=(rev[i>>1]>>1)|((i&1)<<(l-1));
                ntt(linshi,1);
                ntt(linshi1,1);
                for(int i=0;i<limit;i++)
                    linshi1[i]=linshi1[i]*linshi[i]%P;
                ntt(linshi1,-1);
              int inv=qpow(limit,P-2);
                    for(int i=0;i<=n+m;i++)
                    {
                        linshi1[i]=linshi1[i]*inv%P;
                        // cout<<linshi1[i]<<" ";
                        if(linshi1[i]!=0)
                        {
                            for(int j=0;j<=maxlen[v];j++)
                            {
                                f[x][j+1]=(f[x][j+1]+linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P)%P;
                                ans+=(siz[x]-siz[v]-1)*linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P;
                                ans%=P;
                            }
                        }
                    }
                    }else
        {
            if(oo==1)
            {
                for(int i=0;i<=edmaxlen[oo+1];i++)
                        linshi1[i]=0;
                    for(int i=0;i<=edmaxlen[oo+1];i++)
                        linshi1[i]=eed[oo+1][i];
                    for(int i=0;i<=edmaxlen[oo+1];i++)
                    {
                        // cout<<linshi1[i]<<" ";
                        if(linshi1[i]!=0)
                        {
                            for(int j=0;j<=maxlen[v];j++)
                            {
                                f[x][j+1]=(f[x][j+1]+linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P)%P;
                                ans+=(siz[x]-siz[v]-1)*linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P;
                                ans%=P;
                            }
                        }
                    }
            }else
            {
                for(int i=0;i<=premaxlen[oo-1];i++)
                        linshi1[i]=0;
                    for(int i=0;i<=premaxlen[oo-1];i++)
                        linshi1[i]=ppre[oo-1][i];
                    for(int i=0;i<=premaxlen[oo-1];i++)
                    {
                        // cout<<linshi1[i]<<" ";
                        if(linshi1[i]!=0)
                        {
                            for(int j=0;j<=maxlen[v];j++)
                            {
                                f[x][j+1]=(f[x][j+1]+linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P)%P;
                                ans+=(siz[x]-siz[v]-1)*linshi1[i]*f[v][j]%P*invv[i+j]%P*j%P;
                                ans%=P;
                            }
                        }
                    }
            }
           
        } 
        // cout<<"\n";
    }
    if(top==0)
    {
        f[x][1]=1;
    }
    // cout<<x<<" "<<ans<<"\n";
    // for(int i=0;i<=maxlen[x];i++)
    //     cout<<f[x][i]<<" ";
    // cout<<" \n298139012\n";
}
void solve()
{
    memset(pre,0,sizeof(pre));
    memset(ed,0,sizeof(ed));
    memset(siz,0,sizeof(siz));
    memset(ppre,0,sizeof(ppre));
    memset(eed,0,sizeof(eed));
    memset(premaxlen,0,sizeof(premaxlen));
    memset(edmaxlen,0,sizeof(edmaxlen));
     memset(linssh ,0,sizeof(pre));
    ans=0;
    cin>>n;
    invv[1]=1;
    for(int i=2;i<=2*n;i++)
    {
        invv[i]=P-P/i*invv[P%i]%P;
        // cout<<i<<" "<<invv[i]<<"\n";
    }
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        vt[u].push_back(v);
        vt[v].push_back(u);
    }
    dfs(1,0);
    cout<<ans<<"\n";
    // cout<<7*qpow(10,P-2)%P<<"\n";
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        solve();
    }
}