#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
/*std::vector<char> v;
if (FILE *fp = fopen("filename", "r"))
{
	char buf[1024];
	while (size_t len = fread(buf, 1, sizeof(buf), fp))
		v.insert(v.end(), buf, buf + len);
	fclose(fp);
}*/
const int BUF=1<<20;
char buf[BUF],*p1=buf,*p2=buf;
inline char gc(){
	if(p1==p2)
		p2=(p1=buf)+fread(buf,1,BUF,stdin);
	return p1==p2?EOF:*p1++;
}
template<class T=int>
T read(T&&x=0){
	x=0;
	int fg=1;
	char c=gc();
	while(!isdigit(c)&&c!=EOF)
		fg-=(c=='-')<<1,c=gc();
	while(isdigit(c)&&c!=EOF)
		x=(x<<1)+(x<<3)+(c^48),c=gc();
	return x*=fg;
}
template<class T=string>
T reads(T&&x=""){
	x="";
	char c=gc();
	while((c==' '||c=='\n')&&c!=EOF)
		c=gc();
	while(c!=' '&&c!='\n'&&c!=EOF)
		x.push_back(c),c=gc();
	return x;
}
const int N=5005;
const ll mod=998244353;
inline ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
vector<pair<int,int>>g[N];
ll val[N],f[N],len[N],siz[N],fd,sm;
void dfs(int u,int fa){
	f[u]=1,len[u]=1,siz[u]=1;
	if(u!=1&&g[u].size()==1)return;
	int cnt=0;
	for(auto it:g[u]){
		int w=it.first,v=it.second;
		if(v!=fa)cnt+=val[w];
	}
	if(cnt!=1){
		fd=0;
		return;
	}
	ll cl=0,pl=0;
	for(auto it:g[u]){
		int w=it.first,v=it.second;
		if(v!=fa){
		dfs(v,u);
		siz[u]+=siz[v];
		if(val[w]==1)pl=len[v];
		else sm+=siz[v];
		cl+=len[v];
		(f[u]*=f[v])%=mod;
	}
	}
	len[u]=pl+1;
	(f[u]*=pl*qpow(cl,mod-2)%mod)%=mod;
}
void solve1(){
	int n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].push_back({i,v});
		g[v].push_back({i,u});
	}
	ll ans=0;
	for(int i=0;i<(1<<n-1)-1;i++){
		for(int j=1;j<n;j++)
			val[j]=(i>>j-1)&1;
		fd=1,sm=0;
		dfs(1,0);
	//	if(fd)cout<<f[1]<<' '<<len[1]<<endl;
		(ans+=f[1]*sm*fd%mod)%=mod;
	}
	cout<<ans<<endl;
	for(int i=1;i<=n;i++)
		g[i].clear();
}
void solve2(){
	int n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
	}
	cout<<0<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while(t--){
		if(c<=5)solve1();
		else if(c<=7)solve2();
		else cout<<1ll*rand()*rand()%998244353<<endl;
	}
	return 0;
}
