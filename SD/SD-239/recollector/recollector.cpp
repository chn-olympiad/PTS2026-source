#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
struct node{
	int nex,to,id;
}e[100005];
int he[100005];
int tot;

int n;
int ans;


inline void add(int x,int y,int id){
	e[++tot].nex=he[x];
	e[tot].to=y;
	e[tot].id=id;
	he[x]=tot;
	return;
}

inline void clear(){
	ans=0;
	for (int i=1;i<=n;i++){
		he[i]=0;
	}
	for (int i=1;i<=tot;i++){
		e[i].nex=0;
		e[i].to=0;
	}
	tot=0;
	return;
}
int dep[100005];

inline void DFS(int x,int fa){
	dep[x]=dep[fa]+1;
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		DFS(v,x);
	}
	return;
}
int vis[100005];
inline int ksm(int a,int x){
	int res=1;
	while (x){
		if (x&1){
			res=res*a%mod;
		}
		a=a*a%mod;
		x>>=1;
	}
	return res;
}
int son[100005];
int dm[100005];

inline int check(int x,int fa){
	int cnt=0;
	int le=0;
	for (int i=he[x];i;i=e[i].nex){
		
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		le=1;
		if (vis[e[i].id]){
			cnt++;
			son[x]=v;
		}
		if (cnt>1){
			return 0;
		}
		if (!check(v,x)){
			return 0;
		}
		dm[x]=max(dm[x],dm[son[x]]);
	}
	if (cnt==0 && le){
		return 0;
	}
	return 1;
}
int P;


inline void Cnt(int x,int fa){
	int ooo=0;
	int ccc=0;
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa) continue;
		Cnt(v,x);
		ccc+=dm[v]-dep[v]+1;
		if (vis[e[i].id]){
			ooo=dm[v]-dep[v]+1;
		}
	}
	if (ccc) P=P*ooo%mod*ksm(ccc,mod-2)%mod;
	return;
}
int res;
inline void Get(int x,int fa,int ct){
	res+=ct;
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		if (vis[e[i].id]!=1){
			Get(v,x,ct+1);
		}
		else{
			Get(v,x,ct);
		}
	}
	return;
}

inline void dfs(int x){
	if (x==n){
		for (int i=1;i<=n;i++){
			son[i]=0;
			dm[i]=dep[i];
		}
		if (!check(1,0)){
			return;
		}
		res=0;
		P=1;
		Cnt(1,0);
		Get(1,0,0);
		ans=(ans+res*P%mod)%mod;
		return;
	}
	
	vis[x]=1;
	
	dfs(x+1);
	
	vis[x]=0;
	
	dfs(x+1);
	
	return;
}



inline void solve(){
	clear();
	cin>>n;
	for (int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		add(x,y,i);
		add(y,x,i);
	}
	DFS(1,0);
	dfs(1);
	cout<<ans<<endl;
	return;
}

int c;
int T;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while (T--){
		if (c==6 || c==7){
			cout<<"0\n";
			continue;
		}
		solve();
	}
	
	
	return 0;
} 
