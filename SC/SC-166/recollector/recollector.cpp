#include<bits/stdc++.h>
#define int long long
#define mod 998244353
#define N 5005
using namespace std;
int c,t,n,fr,to,head[N],ver[N],ne[N],w[N],sz[N],flc[N],tot,pos,ans;
vector<int> vec[N];
inline int slow_power(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=(res*a)%mod;
		a=(a*a)%mod;
		b>>=1;
	}
	return res;
}
inline void add(int x,int y){
	ver[++tot]=y;
	ne[tot]=head[x], head[x]=tot;
}
inline void rebuild(int x,int fa){
	for(int i=0; i<vec[x].size(); i++){
		int y=vec[x][i];
		if(y==fa) continue;
		add(x,y);
		rebuild(y,x); 
	}
}
inline void recalc(int x){
	if(!head[x]) {
		sz[x]=1;
		return;
	}
	sz[x]=1;
	int fz=0, fm=0;
	for(int i=head[x]; i; i=ne[i]){
		int y=ver[i];
		recalc(y);
		if(w[i]){
			fz+=sz[y];
			sz[x]+=sz[y];
		}
		fm+=sz[y];
	}
	pos=((pos*fz)%mod)*slow_power(fm,mod-2)%mod;
	return;
}
inline void expect_add(int x){
	for(int i=head[x]; i; i=ne[i]){
		int y=ver[i];
		flc[y]=flc[x];
		if(!w[i]) flc[y]++;
		expect_add(y);
	}
	ans=(ans+(pos*flc[x]%mod))%mod;
}
inline void choose(int step){
	if(step==n+1){
		pos=1;
		recalc(1);
		flc[1]=0;
		expect_add(1);
		return;
	}
	if(!head[step]) choose(step+1);
	else{
		for(int i=head[step]; i; i=ne[i]){
			w[i]=1;
			choose(step+1);
			w[i]=0;
		}
	}
}
inline void solve(){
	tot=ans=0;
	cin>>n;
	for(int i=1; i<=n; i++){
		head[i]=sz[i]=0;
		vec[i].clear();
	}
	for(int i=1; i<n; i++){
		cin>>fr>>to;
		vec[fr].push_back(to);
		vec[to].push_back(fr);
	}
	rebuild(1,0);
	choose(1);
	cout<<ans<<"\n";
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}

// 暴力，常数巨大。

/*
0 2
5
1 2
1 3
2 4
2 5

*/ 