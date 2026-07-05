//SN-0011 liuyuhe fengdong B1-40
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,fa[N][20],dep[N];
vector<int>g[N],a,b;
inline void dfs(int x,int ft){
	dep[x]=dep[fa[x][0]=ft]+1;
	for(int i=0;i<19;i++) fa[x][i+1]=fa[fa[x][i]][i];
	for(int y:g[x]) if(y!=ft) dfs(y,x);
}
inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=19;~i;i--) if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	if(x==y) return x;
	for(int i=19;~i;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
inline int dis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
int fc[15][15],tp;
string s[15][15],t[15];
inline bool cmp(string x,string y){
	for(int i=0;x[i]&&y[i];i++) if(x[i]!=y[i]){
		if(x[i]=='0'&&y[i]=='{') return 1;
		if(x[i]=='{'&&y[i]=='0') return 0;
		if(x[i]=='}'&&y[i]==',') return 1;
		if(x[i]==','&&y[i]=='}') return 0;
	}
	return x.size()<y.size();
}
inline bool cmpd(string x,string y){
	return cmp(y,x);
}
inline void dfsc(int x,int ft,int rt){
	t[++tp]=s[rt][x];
	for(int y:g[x]) if(y!=ft) dfsc(y,x,rt);
}
inline void dfsd(int x,int ft,int rt){
	int fl=0;
	for(int y:g[x]) if(y!=ft) dfsd(y,x,rt),fl++;
	if(!fl){
		s[rt][x]="0";
		return;
	}
	tp=0;
	for(int y:g[x]) if(y!=ft) dfsc(y,x,rt);
	sort(t+1,t+tp+1,cmpd);
	s[rt][x]="{";
	for(int i=1;i<=tp;i++){
		s[rt][x]+=t[i];
		if(i!=tp) s[rt][x]+=",";
		else s[rt][x]+="}";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	if(c==1){
		int rt=0;
		for(int i=1;i<=n;i++)
			if(g[i].size()==n-1) rt=i;
		while(m--){
			int s,t,ox,oy,r,re=0;
			cin>>s>>t>>ox>>oy>>r;
			a.clear(),b.clear();
			if(ox==0) a.push_back(s);
			else{
				if(s==t) a.push_back(s);
				else if(s==rt||t==rt) a.push_back(s),a.push_back(t);
				else a.push_back(s),a.push_back(rt),a.push_back(t);
			}
			if(oy==0) b.push_back(t);
			else{
				if(s==t) b.push_back(s);
				else if(s==rt||t==rt) b.push_back(s),b.push_back(t);
				else b.push_back(s),b.push_back(rt),b.push_back(t);
			}
			for(int x:a) for(int y:b){
				if(x==y) re+=(r>=1);
				else if(x==rt) re+=(r>=2);
				else if(y==rt) re+=(r>=2);
				else re+=(r>=3);
			}
			cout<<re<<"\n";
		}
		return 0;
	}
	if(c==2){
		dfs(1,0);
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy) cout<<(s==t)<<"\n";
			else if(ox+oy==1) cout<<"1\n";
			else cout<<dis(s,t)<<"\n";
		}
		return 0;
	}
	for(int i=1;i<=n;i++){
		dfsd(i,0,i);
		for(int j=1;j<=n;j++) for(int k=1;k<=n;k++)
			fc[i][j]+=cmp(s[i][j],s[i][k]);
	}
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(fc[s][t]<r)<<"\n";
	}
	return 0;
} 
