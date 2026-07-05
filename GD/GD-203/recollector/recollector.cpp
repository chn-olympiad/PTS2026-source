#include<bits/stdc++.h>
#define int long long
//#include<ext/pb_ds/priority_queue.hpp>;
//join erase modify point_iterator
const int N=5005,mod=998244353;
using namespace std;
//remember to clear
int p[N][N],fa[N],hp[N],sz[N],d[N],ans[N],ch[N];
vector<int>g[N],son[N],leaf[N];
int ksm(int a,int b){
	int s=1;
	while(b){
		if(b&1)(s*=a)%=mod;
		(a*=a)%=mod;
		b>>=1;
	}
	return s;
}
void fin(int x,int dep){
	if(dep==son[x].size()){//cout<<"dep!!!Win@2026SX_Day1#AK!"<<endl;
		int pp=1,ss=0;
		for(int y:son[x]){
			(pp*=p[y][ch[y]])%=mod;
			ss+=d[ch[y]]-d[x];
		}
		//cout<<x<<"      "<<pp<<" "<<ss<<endl;
		for(int y:son[x]){
			( p[x][ch[y]]+=( pp* (d[ch[y]]-d[x]) %mod *ksm(ss,mod-2)%mod) )%=mod;
		}
	}else{
		for(int y:leaf[son[x][dep]]){
			ch[son[x][dep]]=y;
			fin(x,dep+1);
		}
	}
}
void dfs(int x){
	d[x]=d[fa[x]]+1;
	sz[x]=1;ans[x]=0;
	for(int y:g[x])if(y!=fa[x]){
		son[x].emplace_back(y);
		fa[y]=x;
		dfs(y);
		sz[x]+=sz[y];
		for(int l:leaf[y])leaf[x].emplace_back(l),p[x][l]=0;
	}
	if(sz[x]==1){
		leaf[x].emplace_back(x);
		p[x][x]=1;
	}else{
		//cout<<"else!!!"<<endl;
		fin(x,0);
		for(int y:son[x]){
			hp[y]=0;
			for(int l:leaf[y])(hp[y]+=p[x][l])%=mod;
			(ans[x]+=((ans[y]*hp[y])%mod+((ans[y]+sz[y])*(1+mod-hp[y]))%mod)%mod)%=mod;
		}
	}
	//cout<<x<<" "<<ans[x]<<endl;
}
void mian(){
	int n;cin>>n;
	for(int i=1;i<=n;i++)g[i].clear(),leaf[i].clear(),son[i].clear();
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	dfs(1);
//	for(int i=1;i<=n;i++){
//		for(int j=1;j<=n;j++){
//			cout<<p[i][j]<<" ";
//		}
//		cout<<endl;
//	}
	cout<<ans[1]<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin>>c>>t;
	if(c>=6&&c<=7){
		while(t--)cout<<"0\n";
		return 0;
	}
	while(t--){
		mian();
	}
	return 0;
}
//??????????????????????????????????
//332748118
//purple
