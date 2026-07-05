#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ul unsigned 
#define ull unsigned ll
#define db double
#define ldb longd db
#define fi first
#define se second
#define mp make_pair
#define pii pair<int,int>
#define pbI push_back
#define lowbit(x) ((x)&(-x))
#define ppc __builtin_popcount
#define mdI int mid=(l+r)>>1
#define rep(a,b,c) for(signed a=b;a<=c;a++)
#define vep(a,b,c) for(signed a=b;a>=c;a--)
#define inf 1000000000
#define MAXN 100010
#define MOD 998244353
#define gc getchar
//int FL;
//void zini(){FL=clock();}
//void zeit(){cerr<<(clock()-FL)*1.0/CLOCKS_PER_SEC<<endl;}
int qread(){
    char o=gc();int f=1,x=0;
    for(;!isdigit(o);o=gc())if(o=='-')f=-1;
    for(;isdigit(o);o=gc())x=x*10+o-'0';
    return f*x;
}
void chmi(int&x,int y){x=min(x,y);}
void chmx(int&x,int y){x=max(x,y);}
void chmd(int&x,int y){x+=y;if(x>=MOD)x-=MOD;}
void chmd(ll&x,ll y){x+=y;if(x>=MOD)x-=MOD;}
bool FLA;
int c,n,m;
vector<int>vec[MAXN];
int sz[MAXN],son[MAXN],top[MAXN],F[MAXN],dep[MAXN];
void dfs(int u,int fa){
    sz[u]=1;F[u]=fa;dep[u]=dep[fa]+1;
    for(auto v:vec[u]){
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]])son[u]=v;
    }
}
void dfs1(int u,int tp){
    top[u]=tp;if(son[u])dfs1(son[u],tp);
    for(auto v:vec[u]){
        if(v==F[u]||v==son[u])continue;
        dfs1(v,v);
    }
}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        x=F[top[x]];
    }
    return dep[x]<dep[y]?x:y;
}
int f[2010][2010];
vector<ll>s[2010];
bool cmp(int u,int v){
    int n=min(s[u].size(),s[v].size());
    if(s[u][0]!=s[v][0])return s[u][0]>s[v][0];
    int l=0,r=n-1,ans=0;
    while(l<=r){
        mdI;
        if(s[u][mid]==s[v][mid]){
            l=mid+1;ans=mid;
        }
        else{
            r=mid-1;
        }
    }
    if(ans<n-1)return s[u][ans+1]>s[v][ans+1];
    return s[u].size()>s[v].size();
}
void Dfs(int u,int fa){
    s[u].clear();
    if(fa)vec[u].erase(find(vec[u].begin(),vec[u].end(),fa));
    s[u].pbI(!vec[u].empty());
    for(auto v:vec[u]){
        if(v==fa)continue;
        Dfs(v,u);
    }
    sort(vec[u].begin(),vec[u].end(),cmp);
    ll hs=s[u][0];
    for(auto v:vec[u]){
        for(auto it:s[v]){hs=hs*2%MOD;
            s[u].pbI((hs+it)%MOD);
        }
        hs=(hs+s[v].back())%MOD;
    }
    if(fa)vec[u].pbI(fa);
}
int p[MAXN];
bool FLB;
signed main(){
    cerr<<((&FLB)-(&FLA))/1024.0/1024<<endl;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    rep(i,1,n-1){
        int u=qread(),v=qread();
        vec[u].pbI(v);vec[v].pbI(u);
    }
    dfs(1,0);dfs1(1,1);
    if(n<=2000){
        rep(i,1,n)p[i]=i;
        rep(i,1,n){
            Dfs(i,0);
            sort(p+1,p+1+n,cmp);
            int lst=1;
            rep(j,1,n){
                int le=s[p[j]].size();
                if(s[p[j]].size()==s[p[j-1]].size()&&s[p[j]][le]==s[p[j-1]][le]){
                    f[i][p[j]]=lst;
                }
                else{f[i][p[j]]=lst=j;}
            }
        }
    }
    cerr<<f[754][1674];
    cin>>m;
    rep(i,1,m){
        int s=qread(),t=qread(),o1=qread(),o2=qread(),r=qread();
        if(r==1){
            if(o1&&o2){
                printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
            }
            else if(!o1&&!o2){
                printf("%d\n",s==t);
            }
            else{
                printf("1\n");
            }
        }
        else{
            printf("%d\n",f[s][t]<=r);
        }
    }
}
