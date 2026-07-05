#include<bits/stdc++.h> //24pts
using namespace std;
const int N=1e5+5;
vector<int>b[N];
string s[N];
int vi[N],ds[N];
vector<string>S;
void dfs(int x){
	vi[x]=1;
	for(auto i:b[x]){
		if(vi[i]) continue;
		dfs(i);
	}
	S.clear();
	for(auto i:b[x]){
		if(vi[i]) continue;
		S.push_back(s[i]);
	}
	sort(S.begin(),S.end());
	s[x]="(";
	for(auto i:S){
		s[x]+=i;
	}
	s[x]+=")";
	vi[x]=0;
	return;
}
int dep[N],fa[N],sz[N],hson[N],tp[N];
void dfs1(int x,int dis){
	vi[x]=1;
	dep[x]=dis;
	sz[x]=1;
	hson[x]=0;
	for(auto i:b[x]){
		if(vi[i]) continue;
		dfs1(i,dis+1);
		fa[i]=x;
		sz[x]+=sz[i];
		if(sz[i]>sz[hson[x]]) hson[x]=i;
	}
	vi[x]=0;
	return;
}
void dfs2(int x,int rt){
	vi[x]=1;
	tp[x]=rt;
	if(hson[x]!=0){
		dfs2(hson[x],rt);
	}
	for(auto i:b[x]){
		if(vi[i]||i==hson[x]) continue;
		dfs2(i,i);
	}
	vi[x]=0;
	return;
}
int lca(int x,int y){
	while(tp[x]!=tp[y]){
		if(dep[tp[x]]<dep[tp[y]]) swap(x,y);
		x=tp[x];
		x=fa[x];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
int getdis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int cid;
	cin>>cid;
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		b[u].push_back(v);
		b[v].push_back(u);
		ds[u]++;
		ds[v]++;
	}
	int rt=0;
	for(int i=1;i<=n;i++){
		if(ds[i]==n-1){
			rt=i;
		}
	}
	dfs1(1,0);
	dfs2(1,1);
	int m;
	cin>>m;
	for(int i=1;i<=m;i++){
		int a,b,c,d,e;
		cin>>a>>b>>c>>d>>e;
		if(cid==1){
			if(a==b){
				cout<<1<<'\n';
				continue;
			}
			if(a==rt||b==rt){
				if(c==0&&d==0) cout<<(int)(e>=2)<<'\n';
				if(c==0&&d==1) cout<<(int)(e>=2)+1<<'\n';
				if(c==1&&d==0) cout<<(int)(e>=2)+1<<'\n';
				if(c==1&&d==1) cout<<(int)(e>=2)*2+2<<'\n';
				continue;
			}
			if(c==0&&d==0) cout<<(int)(e>=3)<<'\n';
			if(c==0&&d==1) cout<<(int)(e>=2)+1+(int)(e>=3)<<'\n';
			if(c==1&&d==0) cout<<(int)(e>=2)+1+(int)(e>=3)<<'\n';
			if(c==1&&d==1) cout<<(int)(e>=2)*4+3+(int)(e>=3)*2<<'\n';
			continue;
		}
		if(cid==2){
			if(c==1&&d==1) cout<<getdis(a,b)<<'\n';
			if(c==0&&d==0) cout<<(int)(a==b)<<'\n';
			if(c==0&&d==1) cout<<1<<'\n';
			if(c==1&&d==0) cout<<1<<'\n';
			continue;
		}
		dfs(a);
		int rk=1;
		for(int j=1;j<=n;j++){
			if(s[j]<s[b]){
				rk++;
			}
		}
		if(rk<=e){
			cout<<1<<'\n';
		}
		else{
			cout<<0<<'\n';
		}
	}
}
