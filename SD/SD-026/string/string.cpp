#include<bits/stdc++.h>
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)1.1e18)
#define ll long long
template<class T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<class T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;} 
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}
int C;

int n,k;
string s;

namespace Checker{
    void check(string Ans){
        debl(1);
        bool f=0;
        for(int i=0;i<SZ(Ans);i++){
            f|=Ans.substr(i,n)==s;
        }
        assert(f);
        int cnt=0;
        for(int i=0;i<SZ(Ans);i++){
            auto t=Ans.substr(i,1e9);
            int p=0;
            while(p<min(SZ(s),SZ(t))&&s[p]==t[p])++p;
            if(p==SZ(s)){
                cnt+=p-1;
            }else if(p==SZ(t)){
                cnt+=p;
            }else{
                if(s[p]<t[p])cnt+=p;
                else cnt+=SZ(t);
            }
        }
        assert(cnt==k);
    }
}
const int N=13010,K=2010,L=2300;
int tot,tr[N][2],rgt[N];
string str[N];
int END;
void Ins(int p){
    int u=0;
    for(int i=p;i<SZ(s);i++){
        int c=s[i]-'0';
        if(!tr[u][c])tr[u][c]=++tot,str[tr[u][c]]=str[u],str[tr[u][c]].pb(s[i]),rgt[tr[u][c]]=i;
        u=tr[u][c];
    }
    if(!p)END=u;
}
int Find(string s){
    int u=0;
    for(auto ch:s){
        int c=ch-'0';
        if(!tr[u][c])return u;
        u=tr[u][c];
    }
    return u;
}
int nex[N][2];
int val[N];

bitset<K> dp[2][N],ndp[2][N];

void Copy(bitset<K> cp[2][N],bitset<K> dp[2][N]){
    for(int f=0;f<2;f++){
        for(int u=0;u<=tot;u++){
            cp[f][u]=dp[f][u];
        }
    }
}
void Clear(bitset<K> dp[2][N]){
    for(int f=0;f<2;f++){
        for(int u=0;u<=tot;u++){
            dp[f][u].reset();
        }
    }
}

string Ans;
void output(){
    cout<<Ans<<'\n';
    // Checker::check(Ans);
}
const int B=100;
bitset<K> mem[L/B+5][2][N],dp3[B+5][2][N],ddp[2][N];//,dp4[B+5][2][N];
void construct(int T,int s){
    // Clear(dp);
    // dp[1][s][k]=1;

    Ans="";
    array<int,3> now={1,s,k};
    for(int l=T/B*B;l>=0;l-=B){
        int r=min(l+B,T);
        for(int i=0;i<B;i++)Clear(dp3[i]);//,Clear(dp4[i]);
        // (l,l+B-1]
        // dp3: zheng dp4: fan
        Copy(dp3[0],mem[l/B]);
        for(int t=l+1;t<=r;t++){
            for(int f=0;f<2;f++){
                for(int u=0;u<=tot;u++){
                    for(int c=0;c<2;c++){
                        int v=nex[u][c];
                        int k2=val[v]==-1?t:val[v];
                        int f2=f||v==END;
                        dp3[t-l][f2][v]|=dp3[t-l-1][f][u]<<k2;
                    }
                }
            }
        }
        // Copy(dp4[r-l],dp);
        for(int t=r;t>l;t--){
            bool Fd=0;
            for(int f=0;f<2;f++){
                for(int u=0;u<=tot;u++){
                    for(int c=0;c<2;c++){
                        int v=nex[u][c];
                        int k2=val[v]==-1?t:val[v];
                        int f2=f||v==END;
                        // dp4[t-l-1][f][u]|=dp4[t-l][f2][v]>>k2;
                        if(!Fd&&now[0]==f2&&now[1]==v&&now[2]>=k2&&dp3[t-l-1][f][u][now[2]-k2]){
                            Fd=1;
                            now[0]=f;
                            now[1]=u;
                            now[2]-=k2;
                            Ans.pb(c+'0');
                        }
                    }
                }
            }
            assert(Fd);
        }
        // Copy(dp,dp4[0]);
    }
    output();
}


void work(){
    cin>>n>>k>>s;
    if(s=="0"){
        cout<<"Impossible\n";
        return;
    }
    if(s=="00"){
        if(k==1){
            cout<<"Impossible\n";
        }else{
            for(int i=1;i<=k;i++)cout<<"0";
            cout<<'\n';
        }
        return;
    }
    memset(tr,0,sizeof tr);
    tot=0;
    rgt[0]=-1;
    for(int l=0;l<n;l++){
        Ins(l);
    }
    for(int u=0;u<=tot;u++){
        auto t=str[u];
        for(int c=0;c<2;c++){
            auto t2=to_string(c)+t;
            nex[u][c]=Find(t2);
        }
        val[u]=0;
        int l=0;
        if(rgt[u]<n-1)t.pb(s[rgt[u]+1]^1);
        while(l<SZ(t)&&s[l]==t[l])++l;
        if(l<n&&t[l]<s[l])val[u]=-1;
        else val[u]=min(n-1,l);
    }
    Clear(dp);
    dp[0][0][0]=1;
    Copy(mem[0],dp);
    Clear(ddp);
    for(int ans=1;ans<=L;ans++){
        Clear(ndp);
        for(int f=0;f<2;f++){
            for(int u=0;u<=tot;u++){
                for(int c=0;c<2;c++){
                    int v=nex[u][c];
                    int k2=val[v]==-1?ans:val[v];
                    int f2=f||v==END;
                    ndp[f2][v]|=dp[f][u]<<k2;
                }
            }
        }
        bool flag=0;
        for(int f=0;f<2;f++){
            for(int u=0;u<=tot;u++){
                auto pre=ddp[f][u];
                ddp[f][u]|=ndp[f][u];
                flag|=ddp[f][u]!=pre;
            }
        }
        if(!flag)break;
        Copy(dp,ndp);
        if(ans%B==0){
            Copy(mem[ans/B],dp);
        }
        for(int u=0;u<=tot;u++){
            if(dp[1][u][k]){
                return construct(ans,u);
            }
        }
    }
    cout<<"Impossible\n";

}
bool MED;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;cin>>C>>T;while(T--)work();
    // cerr<<"memory: "<<abs(&MBG-&MED)/1048576.0<<" MB;\n";
}
