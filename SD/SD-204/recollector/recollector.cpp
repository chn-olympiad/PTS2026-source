// 9:22 小样例验算了一遍，希望出题人别坑我 
// 10:44 为什么，我考前就只有 NTT 没来得及学完，然后这道题就能用 NTT 做  
// 出题人你认为这样好吗？？？  
// 嗯？？？    
// 11:00 不是哥们，我加了个剪枝就过了 100% 的大样例？？！！！ 
#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(auto i=(a);i<=(b);i++)
#define REP(i,a,b) for(auto i=(a);i>=(b);i--)
#define FORK(i,a,b,k) for(auto i=(a);i<=(b);i+=(k))
#define REPK(i,a,b,k) for(auto i=(a);i>=(b);i-=(k))
typedef long long ll;
typedef pair<int,int> pii;
typedef vector<int> vi;
#define mkpr make_pair
#define mktp make_tuple
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define pc putchar
#define gc getchar()
#define pln pc(10);
template<class T>
T gcd(T a,T b){
	return !b?a:gcd(b,a%b);
}
template<class T>
T lcm(T a,T b){
	return a/gcd(a,b)*b;
}
template<class T>
void ckmx(T& a,T b){
	a=max(a,b);
}
template<class T>
void ckmn(T& a,T b){
	a=min(a,b);
}
template<class T>
void read(T& x){
	x=0;
	int f=1;
	char ch=gc;
	while(!isdigit(ch)){
		if(ch=='-')f=-1;
		ch=gc;
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=gc;
	}
	x*=f;
}
void io(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
}
const ll mod=998244353;
ll qpow(ll a,ll b){
	ll ret=1;
	for(;b;a=a*a%mod,b>>=1){
		if(b&1){
			ret=ret*a%mod;
		}
	}
	return ret;
}
ll inv(ll a){
	return qpow(a,mod-2);
}
const int maxn=5005;
ll iv[maxn*2];
vi g[maxn];
int n;
ll ans;
ll f1[maxn][maxn];
ll f2[maxn][maxn],f3[maxn][maxn];
int siz[maxn];
int psiz[maxn],ssiz[maxn];
int dep[maxn];
int lst[maxn],nxt[maxn];
void dfs(int u,int _fa){
	siz[u]=1;
	for(int& v:g[u]){
		if(v==_fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
		ckmx(dep[u],dep[v]+1);
	}
	if(siz[u]==1){
		f1[u][1]=1;
		dep[u]=1;
		return;
	}
	{
		for(int& _v:g[u]){
			if(_v==_fa)continue;
			FOR(j,0,siz[_v])f2[_v][j]=f1[_v][j];
			psiz[_v]=dep[_v];
			int lstv=_v;
			for(int& v:g[u]){
				if(v==_fa||v==_v)continue;
				FOR(curlen,0,psiz[lstv]){
					FOR(nxtlen,0,dep[v]){
						(f2[v][curlen+nxtlen]+=f2[lstv][curlen]*f1[v][nxtlen]%mod)%=mod;
					}
				}
				psiz[v]=psiz[lstv]+dep[v];
				lst[v]=lstv;
				lstv=v;
			}
			break;
		}
		reverse(g[u].begin(),g[u].end());
		for(int& _v:g[u]){
			if(_v==_fa)continue;
			FOR(j,0,siz[_v])f3[_v][j]=f1[_v][j];
			/*if(u==2){
				printf("_v = %d\n",_v);
				FOR(j,0,siz[_v]){
					printf("len %d prob %lld\n",j,f3[_v][j]);
				}
			}*/
			int lstv=_v;
			ssiz[_v]=dep[_v];
			for(int& v:g[u]){
				if(v==_fa||v==_v)continue;
				FOR(curlen,0,ssiz[lstv]){
					FOR(nxtlen,0,dep[v]){
						(f3[v][curlen+nxtlen]+=f3[lstv][curlen]*f1[v][nxtlen]%mod)%=mod;
					}
				}
				/*if(u==2){
					printf("v %d\n",v);
					FOR(j,0,totsiz+siz[v]){
						printf("len %d f %lld\n",j,f3[v][j]);
					}
				}*/
				ssiz[v]=ssiz[lstv]+dep[v];
				nxt[v]=lstv;
				lstv=v;
			}
			break;
		}
		reverse(g[u].begin(),g[u].end());
	}
	{
		for(int& v:g[u]){
			if(v==_fa)continue;
			ll rem[siz[u]+1];
			FOR(i,0,siz[u])rem[i]=0;
		//	printf("u %d v %d\n",u,v);
			if(!lst[v]&&!nxt[v]){
			//	printf("v %lld\n",v);
				FOR(j,0,siz[v]){
					f1[u][j+1]=f1[v][j];
				}
				continue;
			}else if(!lst[v]){
			//	if(u==2)printf("special v %d\n",v);
				FOR(rg,0,ssiz[nxt[v]]){
					rem[rg]=f3[nxt[v]][rg];
				}
			}else if(!nxt[v]){
				FOR(lf,0,psiz[lst[v]]){
					rem[lf]=f2[lst[v]][lf];
				}
			}else{
				FOR(lf,0,psiz[lst[v]]){
					FOR(rg,0,ssiz[nxt[v]]){
						(rem[lf+rg]+=f2[lst[v]][lf]*f3[nxt[v]][rg]%mod)%=mod;
					}		
				}
			}
			ll tot_prob_choose=0;
			FOR(len1,0,psiz[lst[v]]+ssiz[nxt[v]]){
				/*if(u==2&&v==4){
					printf("rem[%d] = %lld nxtv %d\n",len1,rem[len1],nxt[4]);
				}*/
				FOR(curlen,0,dep[v]){
					ll prob_choose=rem[len1]*f1[v][curlen]%mod*curlen%mod*iv[len1+curlen]%mod;
					(f1[u][curlen+1]+=prob_choose)%=mod;
					(tot_prob_choose+=prob_choose)%=mod;
				}
			}
			(ans+=(1ll-tot_prob_choose)*siz[v]%mod)%=mod;
		}
	}
	/*FOR(i,0,siz[u]){
		printf("f1[%d][%d] = %lld\n",u,i,f1[u][i]);
	}*/
}
void clear(){
	FOR(i,1,n)g[i].clear(),dep[i]=0;
	ans=0;
	memset(f1,0,sizeof f1);
	memset(f2,0,sizeof f2);
	memset(f3,0,sizeof f3);
	memset(siz,0,sizeof siz);
	memset(lst,0,sizeof lst);
	memset(nxt,0,sizeof nxt);
}
void solve(int testid){
	read(n);
	FOR(i,1,n-1){
		int u,v;
		read(u);
		read(v);
		g[u].eb(v);
		g[v].eb(u);
	}
	dfs(1,0);
	printf("%lld\n",(ans%mod+mod)%mod);
	clear();
}
int main(){
	io();
	FOR(i,1,maxn*2-1)iv[i]=inv(i);
	int c;
	int T;
	read(c);
	read(T);
	FOR(_,1,T){
		solve(c);
	}
	return 0;
}

