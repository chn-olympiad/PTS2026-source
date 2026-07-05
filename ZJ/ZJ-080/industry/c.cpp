#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,fa[N][30],dep[N];
vector<int>v[N];
int read(){
	int f=1,x=0;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void dfs(int u,int la){
	fa[u][0]=la;
	dep[u]=dep[la]+1;
	for(auto e:v[u]){
		if(e==la)continue;
		dfs(e,u);
	}
	return;
}
void ini(){
	for(int i=1;i<=20;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	return;
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[fa[x][i]]>=dep[y]){
			x=fa[x][i];
		}
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
int cc[N],rett[N],cnt,bb[N],myy[N];
signed main(){
	freopen("industry19.in","r",stdin);
	c=read();n=read();
	for(int i=1;i<n;i++){
		int u,e;u=read();e=read();
	}
	m=read();
	int tot=0,mm=m;
	while(m--){
		int s,t,ox,oy,r;
		s=read();t=read();ox=read();oy=read();r=read();
		tot++;
		if(r==1){
			cc[++cnt]=tot;
		}
	}
	freopen("industry19.ans","r",stdin);
	for(int i=1;i<=mm;i++){
		rett[i]=read();
	}
	for(int i=1;i<=cnt;i++){
		bb[i]=rett[cc[i]];
	}
	freopen("my.out","r",stdin);
	for(int i=1;i<=cnt;i++){
		myy[i]=read();
		if(myy[i]!=bb[i]){
			printf("WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWA  %d %d\n",myy[i],bb[i]);
		}
	}
	printf("YYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYES");
	return 0;
}