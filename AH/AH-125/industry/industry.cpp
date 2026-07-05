#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,x,y,m,s,t,ox,oy,r,f[N],fat[N];
struct nd{
	int w,id;
}w[N];
struct node{
	int next,to;
}e[2*N];
int head[2*N],cnt;
void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].next=head[u];head[u]=cnt;
}
void dfs(int x,int fa){
	int pf=1;
	w[x].id=x;fat[x]=fa;
	for(int i=head[x];i;i=e[i].next){
		int to=e[i].to;
		if(to==fa) continue;
		pf=0;
		dfs(to,x);
		w[x].w+=w[to].w*2;
	}
	if(pf) w[x].w=1;
}
bool cmp(nd k1,nd k2){
	return k1.w>k2.w;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		add(x,y);
		add(y,x);
	}
	cin>>m;
	w[n].id=n;
	for(int i=1;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		memset(w,0,sizeof(w));
		memset(f,0,sizeof(f));
		int ans=0;
		dfs(s,0);
		sort(w+1,w+n+1,cmp);
		for(int i=1;i<=n;i++){
			if(w[i].w==w[i-1].w) f[w[i].id]=f[w[i-1].id];
			else f[w[i].id]=f[w[i-1].id]+1;
		}
		if(c>=12&&c<=14){
			int now=t;
			while(now!=fat[s]){
				if(f[now]<=r) ans++;
				now=fat[now];
			}
			printf("%d\n",ans);
			continue;
		}
		if(f[t]<=r) puts("1");
		else puts("0");
	}
	return 0;
}
