#include<bits/stdc++.h>
using namespace std;
struct Edge{
	int u,v,nxt;
}a[200005];
int ct,cnt,cnt1,c,n,head[100005],m,fa[100005],S;
vector<int>son[100005];
void add(int u,int v){
	a[++ct]={u,v,head[u]};
	head[u]=ct;
}
void dfs(int u,int f){
	fa[u]=f;
	for(int i=head[u];i;i=a[i].nxt){
		int v=a[i].v;
		if(v==f)continue;
		dfs(v,u);
		for(auto y:son[v])son[u].push_back(y);
		son[u].push_back(v);
	}
}
bitset<2005>g[2005],f[2005];
bool cmp(int a,int b);
bool cmp1(int a,int b){
	return cmp(b,a);
}
bool cmp(int a,int b){
//	cerr<<S<<' '<<a<<' '<<b<<'\n';
	if(a<=0||b<=0)return true;
	if(f[a][b])return g[a][b];
	//<=>a<b
	f[a][b]=true;
	int u=son[a].size(),v=son[b].size();
	if(u==0&&v==0)return g[a][b]=false;
	if(u==0)return g[a][b]=true;
	if(v==0)return g[a][b]=false;
//	cerr<<":::"<<a<<' '<<++cnt<<"__\n";
	for(auto y:son[a])
	sort(son[a].begin(),son[a].end(),cmp1);
//	cerr<<":::"<<a<<' '<<--cnt<<"_____\n";
//	cerr<<b<<' '<<++cnt1<<"__\n";
	sort(son[b].begin(),son[b].end(),cmp1);
//	cerr<<b<<' '<<--cnt1<<"_____\n";
	for(int i=0;i<min(u,v);i++){
	//	cerr<<son[a][i]<<' '<<son[b][i]<<'\n';
		if(cmp(son[a][i],son[b][i]))return g[a][b]=true;
	}
	return g[a][b]=(u<v);
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(nullptr);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;add(u,v),add(v,u);
	}cin>>m;int s,t,ox,oy,r;
//	dfs(1446,0);cmp(1682,1728);
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
	//	S=s;
		for(int i=1;i<=n;i++)son[i].clear(),f[i]=0;
		dfs(s,0);int cnt=0;
//		cerr<<s<<"____\n";
	//	for(int i=1;i<=n;i++){
	//		for(auto h:son[i])assert(h);
	//	}
		int h=0;
		for(int i=1;i<=n;i++){
			if(t==i)continue;
		//	assert(t);
			if(cmp(t,i))h+=1;
		}//if(i==1)cerr<<h+1<<' '<<r<<'\n';
		cout<<(h+1<=r)<<'\n';
	}
}/*
0
3
1 2
2 3
1
2 1 0 0 2
*/
