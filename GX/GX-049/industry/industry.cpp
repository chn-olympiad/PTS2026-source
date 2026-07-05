#include<bits/stdc++.h>
using namespace std;
int c,n,m,k,head[100005],du[100005],maxx,dep[100005],fa[100005][30];
struct line{
	int to,pre;
}b[200005];
void add(int u,int v){
	k++;
	b[k].to=v;
	b[k].pre=head[u];
	head[u]=k;
}
void dfs(int u,int f){
	dep[u]=dep[f]+1;
	fa[u][0]=f;
	for(int i=1;i<=20;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int i=head[u];i;i=b[i].pre){
		if(b[i].to==f)continue;
		dfs(b[i].to,u);
	}
	return;
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
	if(x==y)return x;
	for(int i=20;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v);
		add(v,u);
		du[u]++;
		du[v]++;
		if(du[u]>du[maxx])maxx=u;
		if(du[v]>du[maxx])maxx=v;
	}
	cin>>m;
	if(c==1){
		for(int i=1;i<=m;i++){
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			if(s==maxx&&t==maxx)cout<<"1\n";
			else if((s==maxx&&t!=maxx)||(s!=maxx&&t==maxx)){
				if(o1&&o2){
					if(r==1)cout<<"2\n";
					else cout<<"4\n";
				}else if(o1+o2==1){
					if(r==1)cout<<"1\n";
					else cout<<"2\n";
				}else{
					if(r==1)cout<<"0\n";
					else cout<<"1\n";
				}
			}else{
				if(o1&&o2){
					if(r==1)cout<<"3\n";
					else if(r==2)cout<<"7\n";
					else cout<<"9\n";
				}else if(o1+o2==1){
					if(r==1)cout<<"1\n";
					else if(r==2)cout<<"2\n";
					else cout<<"3\n";
				}else{
					if(r>=3)cout<<"1\n";
					else cout<<"0\n";
				}
			}
		}
	}else{
		dfs(1,0);
		for(int i=1;i<=m;i++){
			int s,t,o1,o2,r,lc;
			cin>>s>>t>>o1>>o2>>r;
			if(o1&&o2){
				lc=lca(s,t);
				cout<<dep[s]+dep[t]-dep[lc]-dep[fa[lc][0]]<<"\n";
			}else if(!o1&&!o2){
				if(s==t)cout<<"1\n";
				else cout<<"0\n";
			}else cout<<"1\n";
		}
	}
	return 0;
}
