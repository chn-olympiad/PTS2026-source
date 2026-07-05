#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
#define fastIO ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
const int N=5003;
const int mod=998244353;
const int INF=2e9;
int cid,T,n,sz[N],f[N][N];
int Mn[N],Mx[N];
int g[2][N],ans;
vector<int> v[N];
int Power(int x,int y){ int ret=1;
    while(y){ if(y&1) ret=(ret*x)%mod;
        y>>=1; x=x*x%mod;
    }
    return ret;
}
void dfs(int x,int Fa){ sz[x]=Mx[x]=1; Mn[x]=INF;
    if(x!=1&&v[x].size()==1){
        f[x][1]=1; Mn[x]=1; return;
    } bool Upd=0; int I=0,tmp,num,TMP,NUM;
    for(int y:v[x]){ if(y==Fa) continue;
        dfs(y,x); sz[x]+=sz[y];
        Mn[x]=min(Mn[x],Mn[y]+1); Mx[x]=max(Mx[x],Mx[y]+1);
    }
    int sumMn=0,sumMx=0;
    for(int y:v[x]){ if(y==Fa) continue;
        Upd=I=0; rep(i,0,sz[x]) g[0][i]=g[1][i]=0; g[0][0]=1; I=1;
        for(int z:v[x]){ if(z==y||z==Fa) continue;
            if(!Upd){ g[0][0]=0;
                rep(j,Mn[z],Mx[z]) g[0][j]=f[z][j];
                sumMn=Mn[z],sumMx=Mx[z];
                Upd=1;
            }
            else{
            	sumMn+=Mn[z],sumMx+=Mx[z];
                rep(i,sumMn,sumMx){
                    g[I][i]=0;
                    rep(j,max(Mn[z],i-sumMx+Mx[z]),min(i-sumMn+Mn[z],Mx[z])){
                    	g[I][i]=(g[I][i]+g[I^1][i-j]*f[z][j]%mod)%mod;
					} 
                }
                I^=1;
            }
        } I^=1;
        rep(i,Mn[y],Mx[y]){ tmp=TMP=0;
            rep(j,sumMn,sumMx){
                num=Power(j+i,mod-2)*i%mod;
                NUM=(mod+1-num)%mod;
                tmp=(tmp+num*f[y][i]%mod*g[I][j]%mod)%mod;
                TMP=(TMP+NUM*f[y][i]%mod*g[I][j]%mod)%mod;
            }
            ans=(ans+TMP*sz[y]%mod)%mod;
            f[x][i+1]=(f[x][i+1]+tmp)%mod;
        }
    }
}
void Main(){ cin>>n; int x,y; ans=0;
    rep(i,1,n){
        v[i].clear();
        rep(j,0,n) f[i][j]=0;
    }
    rep(i,1,n-1){ cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}
signed main(){ 
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>cid>>T;
    while(T--) Main();
    return 0;
}
