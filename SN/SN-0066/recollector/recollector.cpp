//咋每次我旁边的人都会被换走啊 
//T1 概期，有点死 
//28pts，竞选最不会概期奖 
#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace kong{bool st;}
namespace zhu{
int Rhowsen,T,n,head[5050],tot,vis[5050],len[5050],siz[5050];
const int mod=998244353;
int qpow(int x,int y){
	int ans=1;
	while(y){
		if(y&1) ans=ans*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return ans;
}
struct{
	int to,nxt;
}e[10100];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
int dfs1(int x,int fa){
	int son=0,fl=0,alen=0,sum=1;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		fl=1;
		if(vis[v]){
			if(!son) son=v;
			else     return 0;
		}
		sum=sum*dfs1(v,x)%mod;
		alen+=len[v];
	}
	if(!son){
		if(fl) return 0;
		len[x]=1;
		return 1;
	}
	len[x]=len[son]+1;
	return sum*len[son]%mod*qpow(alen,mod-2)%mod;
}
int dfs2(int x,int fa){
	siz[x]=1;
	int res=0;
	for(int i=head[x];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		res+=dfs2(v,x);
		siz[x]+=siz[v];
	}
	if(x!=1&&!vis[x]) res+=siz[x];
//	cout<<x<<" dfs2 "<<res<<'\n';
	return res;
}
string main(){
//	for(int i=1;i<10;i++){
//		for(int j=1;j<10;j++){
//			cout<<i<<"/"<<j<<"="<<setw(9)<<i*qpow(j,mod-2)%mod<<" ";
//		}
//		cout<<'\n';
//	}
//	system("fc recollector3.ans my.out");
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>Rhowsen>>T;
	while(T--){
		tot=0;
		for(int i=1;i<=n;i++) head[i]=0;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		if(n>20){
			cout<<"0\n";
			continue;
		}
		int ans=0;
		for(int i=1;i<(1<<(n-1));i++){
			for(int j=2;j<=n;j++){
				vis[j]=(i>>(j-2))&1;
//				cout<<vis[j];
			}
//			cout<<"\n";
			int t1=dfs1(1,0),t2=dfs2(1,0);
//			cout<<t1<<" "<<t2<<"\n";
			ans=(ans+t1*t2)%mod;
		}
		cout<<ans<<'\n';
	}
	return "老年选手大战 3 题场";
}
}
namespace kong{bool ed;double MB(){return (&st-&ed)/1048576.0;}}
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(0);
	cerr<<zhu::main()<<'\n'<<kong::MB();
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
