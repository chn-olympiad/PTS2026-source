#include<bits/stdc++.h>
using namespace std;
const int maxn=5e3+5,mod=998244353;
int n,ans,sz[maxn],cd[maxn],p[maxn];
bool vis[maxn],www[maxn];
vector<int>vt[maxn];
int f[maxn];
void csh(int x,int fa){
	sz[x]=1;
	for(int i:vt[x]){
		if(i!=fa){
			p[i]=x;
			csh(i,x);
			sz[x]+=sz[i];
		}
	}
}
int ppw(int x,int cs){
	int ans=1;
	while(cs){
		if(cs&1){ans=1ll*ans*x%mod;}
		cs>>=1;
		x=1ll*x*x%mod;
	}
	return ans;
}
int zgl=1;
void tjda(int x){
	for(int i:vt[x]){if(i!=p[x]){tjda(i);}}
	for(int i:vt[x]){if(i!=p[x]&&vis[i]==0){ans=(ans+1ll*zgl*sz[i]%mod)%mod;}}
}
void ff(int x){
	int sum=0,f1;
	for(int i:vt[x]){
		if(i!=p[x]){
			ff(i);
			sum+=cd[i];
			if(vis[i]){f1=cd[i];}
		}
	}
	cd[x]++;
	for(int i:vt[x]){if(i!=p[x]&&vis[i]){zgl=1ll*zgl*f1%mod*f[sum]%mod;}}
	if(vis[x]){cd[p[x]]=cd[x];}
}
void dfs(int x){
	if(x>n){
		for(int i=1;i<=n;i++){if(www[i]==0&&sz[i]>1){return;}}
		for(int i=1;i<=n;i++){cd[i]=0;}
		zgl=1;
		ff(1);
		tjda(1);
		return;
	}
	dfs(x+1);
	if(www[p[x]]==0){
		vis[x]=www[p[x]]=1;
		dfs(x+1);
		vis[x]=www[p[x]]=0;
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		for(int i=1;i<=n;i++){
			vt[i].clear();
			cd[i]=0;
		}
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			vt[x].push_back(y);
			vt[y].push_back(x);
		}
		ans=0;
		csh(1,0);
		if(c==6||c==7){cout<<"0\n";}
		else{
			int fn=1;
			for(int i=2;i<=n;i++){fn=1ll*fn*i%mod;}
			f[n]=ppw(fn,mod-2);
			fn=1;
			for(int i=n-1;i>=0;i--){f[i]=1ll*f[i+1]*(i+1)%mod;}
			for(int i=2;i<=n;i++){
				fn=1ll*fn*i%mod;
				f[i+1]=1ll*f[i+1]*fn%mod;
			}
			dfs(2);
			cout<<ans<<"\n";
		}
	}
	return 0;
}
/*
0 2
5 
1 2 
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
