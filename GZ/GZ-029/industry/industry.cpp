//GZ-029 贵阳市南明区李端棻同学 向一坤 
#include<bits/stdc++.h>
using namespace std;
const int MX=1e5+7;
int C;
int n,m,root;
int s,t,ox,oy,r;
vector<int> tree[MX];
//c1
void c1(){
	int cnt=0;
	if(ox==0){
		if(s==root){
			if((t==s||oy==1)&&r>=n) cnt++;
			if(t!=s&&r>=1) cnt++;
		}
		else{
			if((t==s||oy==1)&&r>=n) cnt++;
			if( (t==root||(t!=root&&t!=s&&oy==1) &&r>=n-1)) cnt++;
			if((t!=root&&t!=s)&&r>=1) cnt++;
		}
	}
	else{
		if(s==root){
			if(t==s&&r>=n) cnt++;
			else if(r>=n) cnt+=2;
		}
		else{
			if(t==s&&r>=n) cnt++;
			else if(t==root&&r>=n) cnt+=2;
			else{
				if(r>=n) cnt+=2;
				if(r>=1) cnt++;
				if(oy==1&&r>=n) cnt++;
			}
		}
	}
	printf("%d\n",cnt);return ;
}
//c1

//c2
bool leaf[MX];int fa[MX],dep[MX],lff=0,dest=-1;
void dfs(int x,int f){
	fa[x]=f,dep[x]=dep[f]+1;dest=max(dep[x],dest);
	for(int i=0;i<tree[x].size();i++) if(tree[x][i]!=f) dfs(tree[x][i],x);
	if(tree[x].size()==1&&tree[x][0]==f) leaf[x]=1,lff++;
	return ;
}
vector<int> rd;
void road(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	while(dep[u]<dep[v]) rd.push_back(u),u=fa[u];
	while(u!=v) rd.push_back(u),rd.push_back(v),u=fa[u],v=fa[v];
	rd.push_back(u);
	return ;
}
void c2(){
	int cnt=0;
	memset(leaf,0,sizeof(leaf));memset(fa,0,sizeof(fa));memset(dep,0,sizeof(dep));
	dfs(s,0);
	if(ox==0) if(leaf[t]) cnt++;
	else{
		road(s,t);
		for(int i=0;i<rd.size();i++){
			memset(leaf,0,sizeof(leaf));memset(fa,0,sizeof(fa));memset(dep,0,sizeof(dep));
			dfs(rd[i],0);
			if(leaf[t]) cnt++;
		}
	}
	printf("%d\n",cnt);return ;
}
//c2

//c3
void c3(){
	int cnt=0;
	memset(leaf,0,sizeof(leaf));memset(fa,0,sizeof(fa));memset(dep,0,sizeof(dep));lff=0,dest=-1;
	dfs(s,0);
	if(ox==0) if(leaf[t]||(lff<=2&&dep[t]+1==dest)) cnt++;
	else{
		road(s,t);
		for(int i=0;i<rd.size();i++){
			memset(leaf,0,sizeof(leaf));memset(fa,0,sizeof(fa));memset(dep,0,sizeof(dep));lff=0,dest=-1;
			dfs(rd[i],0);
			if(leaf[t]||(lff<=2&&dep[t]+1==dest)) cnt++;
		}
	}
	printf("%d\n",cnt);return ;
}
//c3

//c5
int sonn[2009][2009];
void c5(){
	int cnt=1;
	memset(leaf,0,sizeof(leaf));memset(fa,0,sizeof(fa));memset(dep,0,sizeof(dep));memset(sonn,0,sizeof(sonn));
	dfs(s,0);
	for(int i=1;i<=n;i++){
		if(leaf[i]){
			int k=i,cnt=0,f=0;
			while(k!=s){
				++cnt;
				f=fa[k];
				int i=1;
				for(;sonn[k][i]!=0;i++) sonn[f][i]+=sonn[k][i]+1;
				sonn[f][i]+=1;
			}
		}
		
	}
	for(int i=1;i<=n;i++){
		if(i==t) continue;
		for(int j=n+1;j>0;j--){
			if(sonn[t][j]<sonn[i][j]){
				cnt++;
				break;
			}
		}
	}
	printf("%d\n",cnt);return ;
}
//c5
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1;i<n;i++){
		int u,v;scanf("%d%d",&u,&v);
		tree[u].push_back(v);tree[v].push_back(u);
	}
	if(C==1){for(int i=1;i<n;i++){if(tree[i].size()==n-1){root=i;break;}}}
	scanf("%d",&m);
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(C==1) c1();
		else if(r==1) c2();
		else if(r==2) c3();
		else if(C>=5&&C<=8) c5();
		else printf("0\n");
	}
	return 0;
}
