#include<bits/stdc++.h>
using namespace std;
int c,n,q;
vector<int>to[100001];
vector<int>son[100001];//ÅÅÐòºÃµÄ¶ù×Ó 
int fa[100001],len[100001],dep[100001];
int cmp(int x,int y){//x>y=1,x==y=0,x<y=-1
	int t=min(son[x].size(),son[y].size());
	for(int i=0;i<t;i++){
		int res=cmp(son[x][i],son[y][i]);
		if(res!=0)
			return res;
	}
	if(son[x].size()>son[y].size())
		return 1;
	else if(son[x].size()==son[y].size())
		return 0;
	else
		return -1;
}
bool cmpp(int x,int y){
	return cmp(x,y)==1;
}
void dfs(int x,int f,bool t){
	fa[x]=f,dep[x]=dep[f]+1;
	for(int i:to[x]){
		if(i==f)
			continue;
		dfs(i,x,t);
		son[x].push_back(i);
		len[x]=max(len[x],len[i]);
	}
	len[x]++;
	if(t)
		sort(son[x].begin(),son[x].end(),cmpp);
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		to[u].push_back(v),to[v].push_back(u);
	}
	cin>>q;
	for(int i=1;i<=q;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		dfs(s,0,1);
		int rnk=1;
		for(int j=1;j<=n;j++){
			if(len[j]!=len[t])
				rnk+=(len[j]>len[t]);
			else
				rnk+=cmpp(j,t);
		}
		cout<<(rnk<=r)<<'\n';
		for(int j=1;j<=n;j++){
			fa[j]=dep[j]=len[j]=0;
			son[j].clear();
		}
	}
	return 0;
}
