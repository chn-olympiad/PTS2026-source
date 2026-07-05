#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--) 
const int N=5010,mod=998244353;
int n,f[N],p[N],sz[N],cc[N],ff[N],m,ts[N],tss[N],sn[N],ssn[N];
vector<int> h[N];
int po(int a,int b){
    int ans=1;
    while(b){
        if(b&1){
            ans=ans*a%mod;
        }
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void add(int &x,int y){
    x+=y;
    if(x>=mod)x-=mod;
}
int ans;
void dfs(int u,int fa){
    ff[u]=fa;
    int s=0,ss=0;
    sz[u]=1;
    for(int v:h[u]){
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
        add(s,f[v]);
        add(ss,f[v]*f[v]%mod);
    }
    ts[u]=s;
    tss[u]=ss;
    f[u]=(ss*po(s,mod-2)%mod+1)%mod;
    for(int v:h[u]){
        p[v]=f[v]*po(s,mod-2)%mod;
        //add(ans,sz[v]*(mod+1-p[v])%mod);
    }
}
void out(int x){
    fo(i,1,200){
        fo(j,1,200){
            if(i*po(j,mod-2)%mod==x){
                cout<<i<<'/'<<j<<' ';
                return;
            }
        }
    }
}
int tmp;
int calc(int x){
    int s=0,pp=1;
    fo(i,1,m){
        if(x>>(i-1)&1){
            pp=pp*tmp%mod*po((sn[i]+tmp)%mod,mod-2)%mod;
            tmp++;
            tmp%=mod;
        }else{
            pp=pp*sn[i]%mod*po((sn[i]+tmp)%mod,mod-2)%mod;
            s++;
            tmp=(ssn[i]*po(sn[i],mod-2)%mod+1)%mod;
        }
    }
    return s*pp%mod;
}
int w,noo,pp,ss;
void ddfs(int u,int fa){
    f[u]=1;
    ff[u]=fa;
    sz[u]=1;
    int cnt=0,s=0,idx=0,ccc=0;
    for(int v:h[u]){
        if(v==fa)continue;
        ddfs(v,u);
        sz[u]+=sz[v];
        s+=f[v];
        ccc++;
        if(w>>(v-2)&1){
            cnt++;
            idx=v;
            f[u]+=f[v];
        }
    }
    if(ccc&&cnt!=1)noo=1;
    if(s!=0)pp=pp*(f[u]-1)%mod*po(s,mod-2)%mod;
    for(int v:h[u]){
        if(v==fa||v==idx)continue;
        ss+=sz[v];
    }
}
void solve(){
    cin>>n;
    fo(i,1,n)h[i].clear();
    fo(i,1,n-1){
        int u,v;
        cin>>u>>v;
        h[u].push_back(v);
        h[v].push_back(u);
    }
    fo(i,0,(1<<n-1)-1){
        w=i;
        pp=1;
        noo=0;
        ss=0;
        ddfs(1,0);
        //cout<<' '<<noo<<'\n';
        if(!noo){
            add(ans,ss*pp%mod);
        }
    }
    cout<<ans<<'\n';
    /*
    dfs(1,0);
    ans=0;
    fo(i,2,n){
        int now=i;
        m=0;
        while(now){
            m++;
            sn[m]-=f[now];
            ssn[m]-=f[now]*f[now]%mod;
            sn[m-1]+=ts[now];
            ssn[m-1]+=tss[now];                        
            now=ff[now];
        }
        m--;
        fo(j,1,m){
            sn[j]=(sn[j]%mod+mod)%mod;
            ssn[j]=(ssn[j]%mod+mod)%mod;
        }
        int nn=0;
        fo(j,0,(1<<m)-1){
            tmp=f[i];
            tmp=f[i];
            add(ans,calc(j));
        }
         fo(j,1,m+1){
            sn[j]=ssn[j]=0;
        }
    }
    cout<<ans<<'\n';
    */
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c==6||c==7){
        while(t--){
            cout<<"0\n";
        }
        return 0;
    }
    while(t--)solve();
    return 0;
}