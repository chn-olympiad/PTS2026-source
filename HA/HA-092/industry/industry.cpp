#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,de[N],st[N][20],deg[N];
vector<int>X,Y;
void work1(){
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d %d",&u,&v);
		deg[u]++,deg[v]++;
	}
	int rt=0;
	for(int i=1;i<=n;i++){
		if(deg[i]==n-1){
			rt=i;
			break;
		}
	}
	int q,ox,oy,s,t,r,l1,l2;
	scanf("%d",&q);
	while(q--){
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		X.clear(),Y.clear();
		if(!ox)X.push_back(s);
		else{
			X.push_back(s);
			if(s!=t)X.push_back(t);
			if(s!=rt&&t!=rt)X.push_back(rt);
		}
		if(!oy)Y.push_back(t);
		else{
			Y.push_back(s); 
			if(s!=t)Y.push_back(t);
			if(s!=rt&&t!=rt)Y.push_back(rt);
		}
		int ans=0;
		for(auto u:X){
			for(auto v:Y){
				int rk;
				if(u==rt){
					if(v==rt)rk=1;
					else rk=2;
				}else{
					if(v==u)rk=1;
					else if(v==rt)rk=2;
					else rk=3;
				} 
				if(rk<=r)ans++;
			}
		}
		printf("%d\n",ans);
	}
	return;
}
vector<int>G[N];
int p[N];
void add(int x,int y){
	G[x].push_back(y);
} 
void dfs(int x,int fa){
	de[x]=de[fa]+1,p[x]=fa;
	for(auto y:G[x]){
		if(y==fa)continue;
		dfs(y,x);
	}
	return;
}
int path(int a,int b){
	int len=0;
	while(a!=b){
		if(de[a]<de[b])swap(a,b);
		len++,a=p[a];
	}
	return len+1;
}
void work2(){
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d %d",&u,&v);
		add(u,v),add(v,u);
	}
	dfs(1,0);
	int q,ox,oy,s,t,r,l1,l2;
	scanf("%d",&q);
	while(q--){
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		if(ox&&oy)printf("%d\n",path(s,t));
		else if(ox+oy==1)printf("1\n");
		else if(s==t)printf("1\n");
		else printf("0\n");
	}
	return;
}
int siz[N],dep[N],t[N][6];
void dfs2(int x,int fa){
	siz[x]=1,dep[x]=1;
	for(auto y:G[x]){
		if(y==fa)continue;
		dfs2(y,x);
		siz[x]+=siz[y];
		dep[x]=max(dep[x],dep[y]+1);
	}
	return;
}
bool cmp(int a,int b){
	if(dep[a]==dep[b]){
		return siz[a]>siz[b];
	}else{
		return dep[a]>dep[b];
	}
}
int f[5005][5005];
void work3(){
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d %d",&u,&v);
		add(u,v),add(v,u);
	}
	for(int i=1;i<=n;i++){
		dfs2(i,0);
		for(int j=1;j<=n;j++)p[j]=j;
		sort(p+1,p+1+n,cmp);
		for(int j=1;j<=n;j++){
			if(dep[p[j]]==dep[p[j-1]]&&siz[p[j]]==siz[p[j-1]])f[i][p[j]]=f[i][p[j-1]];
			else f[i][p[j]]=j;
		}
	}
	int q,ox,oy,s,t,r,l1,l2;
	scanf("%d",&q);
	while(q--){
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		printf("%d\n",(f[s][t]<=r));
	}
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	if(c==1)work1();
	else if(c==2)work2();
	else if(c==3)work3(); 
	return 0;
} 
