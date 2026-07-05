#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 110000
#define M 2010
#define pb push_back
int c,n,u[N],v[N],m,s[N],t[N],ox[N],oy[N],r[N],ans[N],vis[N],fa[N][25],dep[N];
vector<int> g[N],id[N];
multiset<int> pp[N];
inline void dfs(int x,int from){
	for(auto v:g[x]){
		if(v!=from){
			dfs(v,x);
			for(auto now:pp[v]){
				pp[x].insert(now+1);
			}
		}
	}
	pp[x].insert(1);
	return ;
}
inline void sub1(){
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
		for(int j=1;j<=n;j++){
			pp[j].clear();
		}
		dfs(s[i],0);
		int now=0;
		for(int j=1;j<=n;j++){
			multiset<int> s1=pp[j],s2=pp[t[i]];
			int ans=-1;
			while(!s1.empty()&&!s2.empty()){
				if(*s1.rbegin()!=*s2.rbegin()){
					ans=(*s1.rbegin()>*s2.rbegin());
					break;
				}
				s1.erase(s1.find(*s1.rbegin()));
				s2.erase(s2.find(*s2.rbegin()));
			}
			if(ans==-1){
				ans=(s1.size()>=1);
			}
			now+=ans;
		}
		now++;
		cout<<(now<=r[i])<<'\n';
	}
	return ;
}
inline int check(int x,int y,int rt){
	if(x==rt){
		if(y==rt){
			return 0;
		}
		return 1;
	}
	else{
		if(y==x){
			return 0;
		}
		if(y==rt){
			return 1;
		}
		return 2;
	}
}
inline void sub2(){
	int rt=0;
	for(int i=1;i<=n-1;i++){
		if(g[i].size()==n-1){
			rt=i;
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
		set<int> s1,s2;
		if(ox[i]){
			s1.insert(s[i]);
			s1.insert(t[i]);
			if(s1.size()!=1){
				s1.insert(rt);
			}
		}
		else{
			s1.insert(s[i]);
		}
		if(oy[i]){
			s2.insert(s[i]);
			s2.insert(t[i]);
			if(s2.size()!=1){
				s2.insert(rt);
			}
		}
		else{
			s2.insert(t[i]);
		}
		int ans=0;
		for(auto x:s1){
			for(auto y:s2){
				ans+=(check(x,y,rt)+1<=r[i]);
			}
		}
		cout<<ans<<'\n';
	}
	return ;
}
inline void exdfs(int x,int from){
	dep[x]=dep[from]+1;
	fa[x][0]=from;
	for(auto v:g[x]){
		if(v!=from){
			exdfs(v,x);
		}
	}
	return ;
}
inline int lca(int x,int y){
	if(dep[x]>dep[y]){
		swap(x,y);
	}
	int temp=dep[y]-dep[x];
	for(int i=10;i>=0;i--){
		if(temp&(1LL<<i)){
			y=fa[y][i];
		}
	}
	if(x==y){
		return x;
	}
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
inline void sub3(){
	exdfs(1,0);
	for(int i=1;i<=20;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
		if(ox[i]+oy[i]==0){
			cout<<(s[i]==t[i])<<'\n';
		}
		else if(ox[i]+oy[i]==1){
			cout<<1<<'\n';
		}
		else{
			cout<<dep[s[i]]+dep[t[i]]-2*dep[lca(s[i],t[i])]+1<<'\n';
		}
	}
	return ;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>c>>n;
	for(int i=1;i<=n-1;i++){
		cin>>u[i]>>v[i];
		g[u[i]].pb(v[i]);
		g[v[i]].pb(u[i]);
	}
	if(c==1){
		sub2();
	}
	if(c==2){
		sub3();
	}
	if(c>=5&&c<=6){
		sub1();
	}
	return 0;
}