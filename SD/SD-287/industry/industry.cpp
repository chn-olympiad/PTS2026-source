#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;

vector<int> g[N];
int n,m;
int d[N],a[N],b[N];

void s1(){
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		int u,v; scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
		d[u]++; d[v]++;
	}
	int rt;
	for(int i=1;i<=n;++i) if(d[i]==n-1) rt=i;
	scanf("%d",&m);
	while(m--){
		int x,y,ox,oy,r;
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
//		printf("%d %d %d %d %d\n",x,y,ox,oy,r);
		if(x==y){
			printf("1\n");
			continue;
		}
		int px,py;
		if(!ox) a[1]=x,px=1;
		else{
			if(x^rt){
				a[1]=x; a[2]=rt; px=2;
				if(y^rt) a[3]=y,++px;
			}
			else{
				a[1]=x; a[2]=y; px=2; 
			}
		}
		
		if(!oy) b[1]=y,py=1;
		else{
			if(y^rt){
				b[1]=y; b[2]=rt; py=2;
				if(x^rt) b[3]=x,++py;
			} 
			else{
				b[1]=y; b[2]=x; py=2;
			}
		}
		
		int ans=0;
		for(int i=1;i<=px;++i){
			for(int j=1;j<=py;++j){
				if(a[i]==b[j]) ++ans;
				else if((a[i]==rt||b[j]==rt)&&r>=2) ++ans;
				else if(a[i]!=rt&&b[i]!=rt&&r>=3) ++ans;
			}
		}
		printf("%d\n",ans);
	}
}

int dfn[N],st[N][20];
int lg[N],tot=0;

int low(int x){
	return x&(-x);
}
int get(int x,int y){
	return dfn[x]<dfn[y]?x:y;
}
void dfs(int u,int fa){
	d[u]=d[fa]+1;
	dfn[u]=++tot;
	st[dfn[u]][0]=fa;
	for(int v:g[u]) if(v^fa){
		dfs(v,u);
	}
}
int dist(int x,int y){
	if(x==y) return 0;
	if(dfn[x]>dfn[y]) swap(x,y);
	int d_=lg[dfn[y]-dfn[x]];
	int lca=get(st[dfn[x]+1][d_],st[dfn[y]-(1<<d_)+1][d_]);
	return d[x]+d[y]-2*d[lca];
}

void s2(){
	scanf("%d",&n);
	lg[1]=0;
	for(int i=1;i<n;++i){
		lg[i+1]=lg[i]+(low(i+1)==i+1?1:0);
		int u,v; scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
//		d[u]++; d[v]++;
	}
//	for(int i=1;i<=10;++i) printf("%d ",lg[i]);
//	printf("\n");
	dfs(1,0);
	for(int i=1;i<=lg[n];++i){
		for(int x=1;x+(1<<i)-1<=n;++x){
			st[x][i]=get(st[x][i-1],st[x+(1<<(i-1))][i-1]);
		}
	}
	scanf("%d",&m);
//	printf("???\n");
	while(m--){
		int x,y,ox,oy,r;
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
		if(x==y){
			printf("1\n"); continue;
		}
		if(ox&&oy) printf("%d\n",dist(x,y)+1);
		else printf("%d\n",ox|oy);
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	int c; scanf("%d",&c);
	if(c==1) s1();
	if(c==2) s2();
	
	return 0;
}
