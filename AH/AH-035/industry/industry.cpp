#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n,m;
int u,v;
vector<int> l[100010];
int fa[100010];
int dept[100010];
int siz[100010],son[100010],top[100010];
void dfs(int x){
	for(int i=0;i<l[x].size();i++){
		if(l[x][i]!=fa[x]){
			fa[l[x][i]]=x;
			dept[l[x][i]]=dept[x]+1;
			dfs(l[x][i]);
			siz[x]+=siz[l[x][i]];
		}
	}
	siz[x]++;
}
void dfs2(int x,int tp){
	top[x]=tp;
	int max_size=-1;
	son[x]=0;
	for(int i=0;i<l[x].size();i++){
		if(l[x][i]!=fa[x]){
			if(siz[l[x][i]]>max_size){
				max_size=siz[l[x][i]];
				son[x]=l[x][i];
			}
		}
	}
	if(son[x])
		dfs2(son[x],tp);
	for(int i=0;i<l[x].size();i++){
		if((l[x][i]!=fa[x])&&(l[x][i]!=son[x]))dfs2(l[x][i],l[x][i]);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dept[fa[top[x]]]>dept[fa[top[y]]])x=fa[top[x]];
		else y=fa[top[y]];
	}
	if(dept[x]<dept[y])return x;
	else return y;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		l[u].push_back(v);
		l[v].push_back(u);
	}
	if(c<=1){
		int b;
		for(int i=1;i<=n;i++)if(l[i].size()==n-1){b=i;break;}
		int aa,bb,cc,dd,ee;
		cin>>m;
		while(m--){
			cin>>aa>>bb>>cc>>dd>>ee;
			if(aa==bb)cout<<1;
			else if((!cc)&&(!dd)){
				if(aa==b||bb==b)cout<<(2<=ee);
				else cout<<(3<=ee);
			}else if(((!cc)&&dd)||(cc&&(!dd))){
				if(aa==b||bb==b)cout<<1+(2<=ee);
				else cout<<1+(2<=ee)+(3<=ee);
			}else{
				if(aa==b||bb==b)cout<<2+(ee>=2)+(ee>=2);
				else cout<<3+(ee>=2)*4+(ee>=3)*2;
			}
			cout<<'\n';
		}
		return 0;
	}else if(c==2){
		int aa,bb,cc,dd,ee;
		cin>>m;
		dept[1]=1;
		dfs(1);
		dfs2(1,1);
		while(m--){
			cin>>aa>>bb>>cc>>dd>>ee;
			if(cc==0&&dd==0){
				if(aa==bb)cout<<1;
				else cout<<0;
			}else if(cc==0||dd==0)cout<<1;
			else{
				int u=lca(aa,bb);
				cout<<dept[aa]+dept[bb]-dept[u]*2+1;
			}
			cout<<'\n';
		}
	}
	return 0;
}
