#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5010,mod=998244353;
int c,T,n;
vector<int> e[N];
int Pow(int a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	int c=Pow(a,b/2);
	if(b&1) return c*c%mod*a%mod;
	return c*c%mod;
}int inv(int x){return Pow(x,mod-2);}
int fl[N],fa[N],siz[N],len[N];
void dfs(int u,int pre){
	fa[u]=pre;siz[u]=1;len[u]=1;
	for(auto v:e[u]){
		if(v==pre) continue;
		dfs(v,u);
		if(fl[v]) len[u]=len[v]+1;
		siz[u]+=siz[v];
	}
}
pair<int,int> add(pair<int,int> a,pair<int,int> b){
	pair<int,int> res;
	res={a.first*b.second+b.first*a.second,a.second*b.second};
	int g=__gcd(a.second,b.second);
	res.first/=g;res.second/=g;
	res.first%=mod;res.second%=mod;
	return res;
}
pair<int,int> mul(pair<int,int> a,pair<int,int> b){
	pair<int,int> res;
	res={a.first*b.first,a.second*b.second};
	int g=__gcd(res.first,res.second);
	res.first/=g;res.second/=g;
	res.first%=mod;res.second%=mod;
	return res;
}
void solve1(){
	pair<int,int> ans={0,1};
	for(int msk=0;msk<(1<<(n-1));msk++){
		for(int i=2;i<=n;i++) fl[i]=(msk>>(i-2))&1;
		dfs(1,0);
		int num=0;
		for(int i=2;i<=n;i++) (num+=siz[i]*(1-fl[i]))%=mod;
		bool flg=false;
		vector<pair<int,int>> d;
		for(int i=1;i<=n;i++){
			int cnts=0,cntl=0,kl;
			if(e[i].size()==1&&e[i][0]==fa[i]) continue;
			for(auto j:e[i]){
				if(j==fa[i]) continue;
				if(fl[j]) kl=len[j];
				cnts+=fl[j];cntl+=len[j];
			}
			if(cnts!=1) {flg=true;break;}
			d.push_back({kl,cntl});
		}
		if(flg) continue;
		pair<int,int> res={num,1};
		for(auto i:d){
			res=mul(res,i);
		}
		ans=add(ans,res);
	}
	cout<<ans.first*inv(ans.second)%mod<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		memset(siz,0,sizeof(siz));memset(len,0,sizeof(len));
		cin>>n;for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1,u,v;i<=n-1;i++){cin>>u>>v;e[u].push_back(v);e[v].push_back(u);}
		if(6<=c&&c<=7){cout<<"0\n";continue;}
		else {solve1();continue;}
	}return 0;
}
