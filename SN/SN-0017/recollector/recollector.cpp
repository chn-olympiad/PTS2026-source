#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mod=998244353;
int power(int a,int b){
	int ret=1;a%=mod;while(b){if(b&1)ret=ret*a%mod;b>>=1;a=a*a%mod;}return ret;
}
int iv[N*10];
int n,kkksc03,T;
vector<int>e[N];
void out(int x,string s){
	x=(x%mod+mod)%mod;
	for(int q=1;q<=30;q++)for(int p=4*-q;p<=q*4;p++)if(p*power(q,mod-2)%mod==x){
		cout<<p<<"/"<<q<<s;return ;
	}
}
struct node{
	vector<int>f;
	int size(){return f.size();}
	void resize(int x){f.resize(x);}
	void resize(int x,int k){f.resize(x);for(int i=0;i<x;i++)f[i]=k;}
	node operator+(node g){
		node ret;
		ret.resize(f.size()+g.size()-1);
		for(int i=0;i<f.size();i++)for(int j=0;j<g.size();j++)ret.f[i+j]=(ret.f[i+j]+f[i]*g.f[j])%mod;
		return ret;
	}
	node operator-(node g){
		int fir=0;
		while(g.f[fir]==0)fir++;
		node ret;
		ret.resize(f.size()-g.size()+1);
		for(int i=0;i<ret.size();i++){
			ret.f[i]=f[i+fir];
			for(int j=max((int)0,i+fir-(int)g.size()+1);j<i;j++){
				if(i+fir-j<g.size())ret.f[i]=(ret.f[i]-ret.f[j]*g.f[i+fir-j])%mod;
			}
			ret.f[i]=(ret.f[i]+mod)*power(g.f[fir],mod-2)%mod;
		}
		return ret;
	}
}f[N];
int h[N],siz[N],dep[N];
int ans[N];
void dfs(int x,int fa){
	h[x]=siz[x]=1;
	for(int y:e[x]){
		if(y==fa)continue;
		dep[y]=dep[x]+1;
		dfs(y,x);
		siz[x]+=siz[y];h[x]=max(h[x],h[y]+1);
	}
	f[x].resize(h[x]+1);
	if(h[x]==1){f[x].f[1]=1;return ;}
	node p;
	p.resize(1);p.f[0]=1;
	for(int y:e[x]){
		if(y==fa)continue;
		p=p+f[y];
	}
	for(int y:e[x]){
		if(y==fa)continue;
		p=p-f[y];
		for(int i=0;i<f[y].size();i++)for(int j=0;j<p.size();j++){
			int val=p.f[j]*f[y].f[i]%mod*i%mod*iv[i+j]%mod;
			f[x].f[i+1]=(f[x].f[i+1]+val)%mod;
			ans[y]+=mod-val;
//			cout<<"("<<x<<","<<y<<")-->["<<i<<",";out(val,"]\n");
		}
		p=p+f[y];
	}
}
void dfs_ans(int x,int fa){
	for(int y:e[x]){
		if(y==fa)continue;
		ans[y]=(ans[y]+ans[x])%mod;
		dfs_ans(y,x);
	}ans[x]+=dep[x];
}
signed main(){
	for(int i=1;i<=N*10-10;i++)iv[i]=power(i,mod-2);
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>kkksc03>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;e[u].push_back(v);e[v].push_back(u);
		}
		for(int i=1;i<=n;i++)dep[i]=ans[i]=0;
		dfs(1,0);
		dfs_ans(1,0);
//		for(int i=1;i<=n;i++)out(ans[i]," ");cout<<"\n";
//		cout<<"f:\n";
//		for(int x=1;x<=n;x++){
//			for(int i=0;i<f[x].size();i++){
//				out(f[x].f[i]," ");
//			}cout<<"\n";
//		}
//		for(int i=1;i<=n;i++)cout<<dep[i]<<" ";cout<<"\n";
		int answer=0;
		for(int i=1;i<=n;i++)answer=(answer+ans[i])%mod;
		cout<<answer<<"\n";
		for(int i=0;i<=n+1;i++)f[i].resize(0);
	}
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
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
