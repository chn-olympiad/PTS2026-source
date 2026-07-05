#include<bits/stdc++.h>
#define ing long long
using namespace std;
int c, t;
const long long MOD = 998244353;
long long inv[600];
long long poww(long long base,int x){
	long long ans=1;
	while(x){
		if(x%2){
			ans=ans*base%MOD;
		}
		base=base*base%MOD, x/=2;
	}
	return ans;
}
int Step[200][200];
int stepnum[200];
struct Node{
	int to, nxt;long long w, num;
}s[32];
int cnt=0, h[32], Num[32];
int vis[30][30];
void add(int u, int v){
	s[++cnt] = {v,h[u],0ll,0ll};
	h[u] = cnt;
}
int n;
void DFS1(int u){
	for(int i=h[u]; i; i=s[i].nxt){
		DFS1(s[i].to);
		Num[u]+=Num[s[i].to];
	}
	return;
}
void DFS2(int u){
	for(int i=h[u]; i; i=s[i].nxt){
		s[i].w = Num[s[i].to]*inv[Num[u]]%MOD;
		s[i].num = (Num[u]-Num[s[i].to])*inv[Num[u]]%MOD;
		DFS2(s[i].to);
	}
	return;
}
void DFS3(int u){
	for(int i=h[u]; i; i=s[i].nxt){
//			step[s[i].to] = step[u];
		if(u!=1)for(int O=1; O<=stepnum[u]; O++) Step[s[i].to][++stepnum[s[i].to]]=Step[u][O];
		int v = s[i].to;
		int o = i;
		Step[v][++stepnum[v]]=i;
		DFS3(v);
	}
}
long long ans=0;
void DFS4(int tag, int sum,int num, int Up, long long w){
	if(num==Up){
		ans=(ans+w*sum%MOD)%MOD;
		return;
	}
	for(int i=0; i<=1; i++){
		int oo=0;
		w*(i?(s[Step[tag][num+1]].num):(s[Step[tag][num+1]].w))%MOD;
		DFS4(tag,sum+i-oo,num+1,Up,w*(i?(s[Step[tag][num+1]].num):(s[Step[tag][num+1]].w)));
	}
}
void solve(){
	cnt=0;
	for(int i=0; i<=30; i++) h[i]=0,Num[i]=0, s[i]={0,0,0,0};
	for(int i=0; i<=100; i++){
		stepnum[i]=0;
		for(int j=0; j<=100; j++) Step[i][j]=0;
	}
	cin>>n;
	for(int i=1; i<n; i++){
		int u,v;cin>>u>>v;
		add(u,v);
//		add(v,u);
	}
	for(int i=1; i<=n; i++){
		if(h[i]==0) Num[i]=1;
	}
	DFS1(1);
	DFS2(1);
	DFS3(1);
	for(int i=2; i<=n; i++){
		DFS4(i,0,0,stepnum[i],1);
	}
	cout<<ans<<'\n';
	ans=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1; i<=512; i++){
		inv[i] = poww(i,MOD-2);
	}
	cin>>c>>t;
//	if(c==0||c==1||c==2){
		while(t--){
			solve();
		}
//	}
	return 0;
}

//0 2
//5
//1 2
//1 3
//2 42
//2 5
//0 1
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8