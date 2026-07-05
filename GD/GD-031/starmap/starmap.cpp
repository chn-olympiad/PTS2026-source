#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
#define popc __builtin_popcount
constexpr int N=505,mod=998244353;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
void init(int c,int t){}
int n;
pii e[N];int len,id[N][N];
bool a[N][N];vector<int> vec;
int ans;vector<int> step;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline ll get(ll l,ll r){return uniform_int_distribution<ll>(l,r)(rnd);}
inline void work(){
	vector<int> tmp;
	shuffle(vec.begin(),vec.end(),rnd);
	int t=get(0,5);
	for(int k=0;k<(int)vec.size()&&k<t;k++){
		int s=vec[k];
		for(int i=1;i<=n;i++)if(s>>(i-1)&1)
			for(int j=i+1;j<=n;j++)if(s>>(j-1)&1)
				a[i][j]^=1;
		tmp.emplace_back(s);
	}
	while(1){
		shuffle(vec.begin(),vec.end(),rnd);
		bool flag=0;
		for(const auto &s:vec){
			int cnt0=0,cnt1=0;
			for(int i=1;i<=n;i++)if(s>>(i-1)&1)
				for(int j=i+1;j<=n;j++)if(s>>(j-1)&1)
					cnt0+=!a[i][j],cnt1+=a[i][j];
			if(cnt0>cnt1){
				flag=1;
				for(int i=1;i<=n;i++)if(s>>(i-1)&1)
					for(int j=i+1;j<=n;j++)if(s>>(j-1)&1)
						a[i][j]^=1;
				tmp.emplace_back(s);
			}
		}
		if(flag)break;
	}
	int res=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			res+=a[i][j];
	if(ans<res)
		ans=res,step=tmp;
}
bool vis[1<<28];int q[1<<26],l,r,pre[1<<26],trs[N],tot;
int deg[N],del[N];
inline void work(int x,int y,int z){
	if(x>y)swap(x,y);
	if(y>z)swap(y,z);
	if(x>y)swap(x,y);
	invert(vector<int>{x,y,z});
	a[x][y]^=1,a[x][z]^=1,a[y][z]^=1;
}
void starmap(int _n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	n=_n;
	if(k==2){
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				a[i][j]=0;
		for(int i=0;i<m;i++)
			a[u[i]][v[i]]=1;
		report(n*(n-1)>>1);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!a[i][j])
					invert(vector<int>{i,j});
	}
	else if(k==3){
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				a[i][j]=0;
		for(int i=0;i<m;i++)
			a[u[i]][v[i]]=1;
		for(int i=1;i<=n;i++)deg[i]=0;
		for(int i=0;i<m;i++)++deg[u[i]],++deg[v[i]];
		for(int i=1;i<=n;i++)del[i]=(n-1-deg[i])>>1<<1;
		int ans=0;
		for(int i=1;i<=n;i++)ans+=deg[i]+del[i];
		report(ans>>=1);
		int cur=m;
		while(cur<ans){
			for(int x=1;x<=n;x++)
				for(int y=x+1;y<=n;y++)
					for(int z=y+1;z<=n;z++)
						if(a[x][y]+a[x][z]+a[y][z]<=1){
							cur-=a[x][y]+a[x][z]+a[y][z];
							work(x,y,z);
							cur+=a[x][y]+a[x][z]+a[y][z];
						}
		}
	}
	else if(n<=8){
		len=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				e[len]=make_pair(i,j),id[i][j]=len++;
		tot=0;
		for(int s=0;s<(1<<n);s++)if(popc(s)==k){
			int msk=0;
			for(int i=1;i<=n;i++)if(s>>(i-1)&1)
				for(int j=i+1;j<=n;j++)if(s>>(j-1)&1)
					msk|=1<<id[i][j];
			trs[++tot]=msk;
		}
		int msk=0;
		for(int i=0;i<m;i++)
			msk|=1<<id[u[i]][v[i]];
		q[l=r=0]=msk,vis[msk]=1;
		int ans=0,pos=0;
		while(l<=r){
			int x=q[l];
			if(ans<popc(x))
				ans=popc(x),pos=l;
			bool flag=0;
			for(int i=1,nxt;i<=tot;i++){
				nxt=x^trs[i];
				flag|=popc(nxt)>popc(x);
				if(!vis[nxt])
					vis[nxt]=1,q[++r]=nxt,pre[r]=l;
			}
			if(!flag)break;
			l++;
		}
		report(ans);
		for(;pos;pos=pre[pos]){
			int w=q[pos]^q[pre[pos]];
			vector<int> vec;
			for(int i=0;i<len;i++)
				if(w>>i&1){
					vec.emplace_back(e[i].fi);
					vec.emplace_back(e[i].se);
				}
			sort(vec.begin(),vec.end()),vec.erase(unique(vec.begin(),vec.end()),vec.end());
			invert(vec);
		}
		for(int i=0;i<=r;i++)
			vis[q[i]]=0;
	}
	else{
		vec.clear();
		for(int i=0;i<(1<<n);i++)
			if(popc(i)==k)
				vec.emplace_back(i);
		ans=0,step.clear();
		for(int t=0;t<20;t++){
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					a[i][j]=0;
			for(int i=0;i<m;i++)
				a[u[i]][v[i]]=1;
			work();
		}
		report(ans);
		sort(step.begin(),step.end()),step.erase(unique(step.begin(),step.end()),step.end());
		if((int)step.size()<=p){
			for(const auto &s:step){
				vector<int> ver;
				for(int i=1;i<=n;i++)
					if(s>>(i-1)&1)
						ver.emplace_back(i);
				invert(ver);
			}
		}
	}
}

