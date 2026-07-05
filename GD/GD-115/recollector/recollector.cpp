#include<bits/stdc++.h>
using namespace std;
const int sz=5000;
int c,t,n,et,u,v,hd[sz+5],to[sz*2+5],nxt[sz*2+5];
void adde(int u,int v){
	to[++et]=v;
	nxt[et]=hd[u];
	hd[u]=et;
}
int mxd[sz+5],f[sz+5][sz+5],g[sz+5][sz+5],h[sz+5][sz+5],ans[sz+5];
void clr(){
	et=0;
	memset(f,0,sizeof f);
	memset(g,0,sizeof g);
	memset(h,0,sizeof h);
	memset(hd,0,sizeof hd);
	memset(ans,0,sizeof ans);
}
#define ll long long
#define il inline
const int mod=998244353;
il int mul(int x,int y){
	return (ll)x*y%mod;
}
il int add(int x,int y){
	return x+y<mod?x+y:x+y-mod; 
}
il int sub(int x,int y){
	return x<y?x-y+mod:x-y;
}
int inv[sz+5];
void init(){
	inv[1]=1;
	for(int i=2;i<=sz;i++) inv[i]=mul(inv[mod%i],mod-mod/i);
}
il int qpow(int x,int y=mod-2){
	int res=1;
	while(y){
		if(y&1) res=mul(res,x);
		y>>=1;x=mul(x,x); 
	}
	return res;
}
int tmp[sz+5];
void dfs(int x,int fa){
	mxd[x]=1;
	int sum=0,son=0;
	g[x][0]=1;
	for(int i=hd[x];i;i=nxt[i]){
		if(to[i]==fa) continue;
		dfs(to[i],x);
		if(mxd[to[i]]+1>mxd[x]) mxd[x]=mxd[to[i]]+1,son=to[i];
	}
	if(!son){
		f[x][1]=1;
		return;
	}
	for(int i=hd[x];i;i=nxt[i]){
		if(to[i]==fa||to[i]==son) continue;
		for(int j=sum+mxd[to[i]];~j;j--){
			g[x][j]=0;
			for(int k=max(1,j-sum);k<=j&&k<=mxd[to[i]];k++)
				g[x][j]=add(g[x][j],mul(g[x][j-k],f[to[i]][k]));
		}
		sum+=mxd[to[i]];
	}
	for(int i=sum+mxd[son];i;i--){
		g[x][i]=0;
		for(int j=max(1,i-sum);j<=i&&j<=mxd[son];j++){
			g[x][i]=add(g[x][i],mul(g[x][i-j],f[son][j]));
			int pos=mul(mul(j,inv[i]),mul(g[x][i-j],f[son][j]));
			f[x][j+1]=add(f[x][j+1],pos);
			ans[son]=add(ans[son],pos);
		}
	}
	sum+=mxd[son];
	for(int i=hd[x];i;i=nxt[i]){
		if(to[i]==fa||to[i]==son) continue;
		int iv=qpow(f[to[i]][mxd[to[i]]]);
		for(int j=0;j<=sum;j++) tmp[j]=g[x][j];
		for(int k=sum-mxd[to[i]];~k;k--){
			int ml=mul(tmp[k+mxd[to[i]]],iv);
			h[to[i]][k]=ml;
			for(int j=0;j<=mxd[to[i]];j++)
				tmp[k+j]=sub(tmp[k+j],mul(ml,f[to[i]][j]));
		}
		sum-=mxd[to[i]];
		for(int j=sum+mxd[to[i]];j;j--)
			for(int k=max(1,j-sum);k<=j&&k<=mxd[to[i]];k++){
				int pos=mul(mul(k,inv[j]),mul(h[to[i]][j-k],f[to[i]][k]));
				f[x][k+1]=add(f[x][k+1],pos);
				ans[to[i]]=add(ans[to[i]],pos);
			}
		sum+=mxd[to[i]];
	}
}
void dfs2(int x,int f){
	for(int i=hd[x];i;i=nxt[i]){
		if(to[i]==f) continue;
		ans[to[i]]=add(sub(1,ans[to[i]]),ans[x]);
		dfs2(to[i],x);
	}
}
int fans;
void solve(){
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		adde(u,v),adde(v,u);
	}
	dfs(1,0);
	dfs2(1,0);
	fans=0;
	for(int i=1;i<=n;i++) fans=add(fans,ans[i]);
	printf("%d\n",fans);
	clr();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	scanf("%d%d",&c,&t);
	while(t--) solve();
	fclose(stdin);
	fclose(stdout);
	return 0;
}
