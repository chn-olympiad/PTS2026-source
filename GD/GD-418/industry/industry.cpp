#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 100005
int ID;
int n,m,a,b,k,ans;
int s,t,ops,opt,r,root;
int rd[N],h[N],f[N][25],dep[N];
struct AB{
	int a,b,c,n;
}d[2*N];
void cun(int a,int b){
	d[++k].a=a,d[k].b=b;
	d[k].n=h[a],h[a]=k;
}
void dfs(int x,int fa){
	f[x][0]=fa;
	dep[x]=dep[fa]+1;
	for(int i=h[x];i;i=d[i].n){
		int nx=d[i].b;
		if(nx==fa) continue;
		dfs(nx,x);
	}
}
int getlca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	int need=dep[x]-dep[y];
	for(int i=20;i>=0;i--){
		if(need>=(1<<i)){
			need-=(1<<i);
			x=f[x][i];
		}
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--){
		if(f[x][i]^f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
int getlen(int x,int y){return dep[x]+dep[y]-2*dep[getlca(x,y)]+1;}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&ID);
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&a,&b);
		cun(a,b);
		cun(b,a);
		rd[a]++;
		rd[b]++;
	}
	scanf("%d",&m);
	if(ID==1){
		for(int i=1;i<=n;i++) if(rd[i]==n-1) root=i;
		for(int i=1;i<=m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ops,&opt,&r);
			if(s==t){printf("1\n");continue;}
			if(ops==0&&opt==0){
				if(s==root) ans=(r>=2);
				if(s!=root){
					if(t==root) ans=(r>=2);
					if(t!=root) ans=(r>=3);
				}
			}
			if(ops==0&&opt==1){
				if(s==root) ans=1+(r>=2);
				if(s!=root){
					if(t==root) ans=1+(r>=2);
					if(t!=root) ans=1+(r>=2)+(r>=3);
				}
			}
			if(ops==1&&opt==0){
				if(t==root) ans=1+(r>=2);
				if(t!=root){
					if(s==root) ans=1+(r>=2);
					if(s!=root) ans=1+(r>=2)+(r>=3);
				}
			}
			if(ops==1&&opt==1){
				if(s==root||t==root) ans=2+2*(r>=2);
				if(s!=root&&t!=root) ans=3+4*(r>=2)+2*(r>=3);
			}
			printf("%d\n",ans);
		}
	}
	else if(ID==2){
		dfs(1,0);
		for(int j=1;j<=20;j++){
			for(int i=1;i<=n;i++){
				f[i][j]=f[f[i][j-1]][j-1];
			}
		}
		for(int i=1;i<=m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ops,&opt,&r);
			if(ops==0&&opt==0) ans=(s==t);
			if(ops==0&&opt==1) ans=1;
			if(ops==1&&opt==0) ans=1;
			if(ops==1&&opt==1) ans=getlen(s,t);
			printf("%d\n",ans);
		}
	}
	else{
		dfs(1,0);
		for(int j=1;j<=20;j++){
			for(int i=1;i<=n;i++){
				f[i][j]=f[f[i][j-1]][j-1];
			}
		}
		for(int i=1;i<=m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ops,&opt,&r);
			if(getlen(s,t)>r) printf("0\n");
			else printf("1\n");
		}
	}
	return 0;
}
