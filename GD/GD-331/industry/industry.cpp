#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10;
int fw,c,n,m,ans,hd[MAXN],nxt[MAXN<<1],to[MAXN<<1],son[MAXN],dep[MAXN],top[MAXN],siz[MAXN],fa[MAXN],s,t,ox,oy,r;
void add(int x,int y){
	nxt[++fw]=hd[x];
	to[fw]=y,hd[x]=fw;
}
void dfs1(int x){
	siz[x]=1,son[x]=-1;
	for(int i=hd[x];i;i=nxt[i]){
		int v=to[i];
		if(dep[v]) continue;
		dep[v]=dep[x]+1,fa[v]=x;
		dfs1(v),siz[x]+=siz[v];
		if(son[x]==-1||siz[son[x]]<siz[v]) son[x]=v;
	}
}
void dfs2(int x,int ltop){
	top[x]=ltop;
	if(son[x]==-1) return;
	dfs2(son[x],ltop);
	for(int i=hd[x];i;i=nxt[i]){
		int v=to[i];
		if(v!=fa[x]&&v!=son[x]) dfs2(v,v);
	}
}
int LCA(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return x;
}
void work(){
	dep[1]=1,dfs1(1),dfs2(1,1);
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int Ans=0;
		if(ox&&oy) Ans=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
		else if(ox||oy) Ans=1;
		printf("%d\n",Ans);
	}
}
int b[2010][2010],G[2010][2010],val[2010];
void ycl(int x){
	for(int i=1;i<=val[x];i++) b[x][i]=G[x][i]=0;
	val[x]=1;
	int Son=0; 
	for(int i=hd[x];i;i=nxt[i]){
		int v=to[i];
		if(v==fa[x]) continue;
		fa[v]=x,dep[v]=dep[x]+1,ycl(v);
		++Son,val[x]=max(val[x],val[v]+1);
		for(int w=1;w<=val[v];w++) b[x][w]+=b[v][w],b[x][w+1]+=b[v][w],G[x][w+1]+=b[v][w];
	}
	if(!Son) b[x][1]=G[x][1]=1;
}
int pd(int i,int j){
	if(val[i]!=val[j]) return val[i]>val[j];
	int n=val[i];
	while(n){
		if(G[i][n]<G[j][n]) return 0;
		if(G[i][n]>G[j][n]) return 1;
		--n;
	}
	return 0;
}
void qry(int x){
	int w=pd(x,t);
	if(!w) return;
	++ans;
	if(ans>=r) return;
	for(int i=hd[x];i;i=nxt[i]){
		int v=to[i];
		if(v==fa[x]||v==t) continue;
		qry(v);
		if(ans>=r) return;
	}
}
void js(){
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox||oy) return;
		fa[s]=0,dep[s]=1,ycl(s);
		ans=0,qry(s);
//		if(r==474) cout<<fa[t]<<endl; 
		if(ans>=r) puts("0");
		else puts("1");
	}
}
int in[MAXN];
void sol(){
	int zb=1;
	for(int i=1;i<=n;i++) if(in[i]==n-1) zb=i;
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int Ans=0;
		if(s==t){
			puts("1");
			continue;
		}
		if(ox&&oy){
			if(s==zb||t==zb){
				Ans+=(r>1)*2;
				Ans+=2;
			}else{;
				Ans+=3;
				Ans+=(r>1)*4;
				Ans+=(r>2)*2;
			}
		}else if(ox){
			if(t==zb) Ans=1+(r>1);
			else{
				if(s==zb) Ans=1+(r>1);
				else Ans=1+(r>1)+(r>2);
			}
		}else if(oy){
			if(s==zb){
				Ans=1+(r>1);
			}else{
				if(t==zb) Ans=1+(r>1);
				else Ans=1+(r>1)+(r>2);
			}
		}else{
			if(s==zb||t==zb) Ans=(r>1);
			else Ans=(r>2);
		}
		printf("%d\n",Ans);
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,x,y;i<n;i++) scanf("%d%d",&x,&y),add(x,y),add(y,x),++in[x],++in[y];
	scanf("%d",&m);
	if(c==1){
		sol();
		return 0;
	}
	if(c==2){
		work();
		return 0;
	}
	if(n<=2000){
		js();
		return 0;
	}
	return 0;
}
