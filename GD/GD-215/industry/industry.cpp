#include<bits/stdc++.h>
#define int long long
using namespace std;
void file(string x){
	freopen((x+".in").data(),"r",stdin);
	freopen((x+".out").data(),"w",stdout);
} 
int n,c;
const int maxn=1e5+10;
vector<int>g[maxn];
int fa[maxn][30],dep[maxn];
void dfs1(int x,int f,int d){
	fa[x][0]=f;
	dep[x]=d;
	for(auto&i:g[x])if(i!=f)dfs1(i,x,d+1);
}
int lca(int x,int y){
	if(x==y)return x;
	if(dep[x]<dep[y])swap(x,y);
	for(int i=25;i>=0;--i)
		if(dep[fa[x][i]]>dep[y])x=fa[x][i];
	if(dep[x]!=dep[y])x=fa[x][0];
	if(x==y)return x;
	for(int i=25;i>=0;--i)
		if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
struct node;
struct cmp{
	bool operator()(const int&,const int&)const;
};
node&gns(int);
struct node{
	vector<int>s;
	int r;
	bool operator==(const node&o)const{
		if(s.size()!=o.s.size())return 0;
		for(int i=0;i<s.size();++i)
			if(!(gns(s[i])==gns(o.s[i])))return 0;
		return 1;
	}
	bool operator>(const node&o)const{
		int p=s.size(),q=o.s.size();
		for(int i=0;i<p&&i<q;++i){
			if(gns(s[i])==gns(o.s[i]))continue;
			else{
				if(gns(s[i])>gns(o.s[i]))return 1;
				else return 0;
			}
		}
		return p>q;
	}
}ns[maxn];
node&gns(int i){return ns[i];}
bool cmp::operator()(const int&l,const int&r)const{
	return ns[l]>ns[r];
}
void dfs2(int x,int f){
	for(auto&i:g[x])if(i!=f){
		dfs2(i,x);
		for(auto&p:ns[i].s)ns[x].s.push_back(p);
		ns[x].s.push_back(i);
	}
	sort(ns[x].s.begin(),ns[x].s.end(),cmp());
}
int f(int x,int y){
	for(int i=1;i<=n;++i)ns[i].s.clear();
	dfs2(x,0);
	int ans=1;
	for(int z=1;z<=n;++z)ans+=ns[z]>ns[y];
	return ans;
}
signed main(){
	file("industry");
	cin>>c>>n;
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs1(1,1,1);
	for(int i=1;i<=25;++i){
		for(int j=1;j<=n;++j)
			fa[i][j]=fa[fa[i][j-1]][j-1];
	}
	int m;cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int>X,Y;
		if(ox==0)X.push_back(s);
		else{
			int tp=lca(s,t);
			int ps=s,pt=t;
			while(ps!=tp)X.push_back(ps),ps=fa[ps][0];
			X.push_back(tp);
			while(pt!=tp)X.push_back(pt),pt=fa[pt][0];
		}
		if(oy==0)Y.push_back(t);
		else{
			int tp=lca(s,t);
			int ps=s,pt=t;
			while(ps!=tp)Y.push_back(ps),ps=fa[ps][0];
			Y.push_back(tp);
			while(pt!=tp)Y.push_back(pt),pt=fa[pt][0];
		}
		int ans=0;
		for(auto&i:X)
		for(auto&j:Y)ans+=f(i,j)<=r;
		cout<<ans<<endl;
	}
	return 0;
}
