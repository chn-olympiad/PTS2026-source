#include<bits/stdc++.h>
namespace Sol{
	#define P 998244353
	using o=unsigned long long;
	int c,n,i,s,u,v,z,q[5050],w[5050],h[5050],t[10101],e[10101],F[5050],G[5050],f[5050][5050],g[5050][5050];
	void A(int&x,int y){x+=x+y<P?y:y-P;}
	int W(int x){if(x<5010)return q[x];int k=P/x,b=P%x;return(b<<1)>k?o(k+1)*W(x-b)%P:o(P-k)*W(b)%P;}
	void _(int u,int p){
		int&x=w[u]=0,I=h[u],v,y,i,j,X,S,T;
		for(*g[u]=1;I;I=e[I])if(v=t[I],p^v){for(_(v,u),y=w[v],i=x;~i;g[u][i--]=0)for(j=y;j;--j)g[u][i+j]=(g[u][i+j]+(o)g[u][i]*f[v][j])%P;x+=y;}
		if(x){
			for(I=h[u];I;I=e[I])if(v=t[I],p^v){
				for(i=x;~i;--i)G[i]=g[u][i];
				for(y=w[v];!f[v][y];--y);
				for(X=W(f[v][y]),i=x-w[v];~i;--i){
					for(j=y,T=F[i]=(o)X*G[i+y]%P;--j;G[i+j]=(G[i+j]+o(P-T)*f[v][j])%P);
					for(j=y;j;--j)A(f[u][j+1],S=(o)j*T%P*f[v][j]%P*q[i+j]%P),s=(s+S*o(P-w[v]))%P;
				}
			}
		}else f[u][1]=1;++x,u^1?A(s,x),0:0;
	}
	void M(){
		for(i=q[1]=1;++i^5025;q[i]=o(P-P/i)*q[P%i]%P);
		for(scanf("%*d%d",&c);c;){
			for(scanf("%d",&n),i=n;--i;t[z|=1]=v,e[z]=h[u],h[u]=z,t[++z]=u,e[z]=h[v],h[v]=z)scanf("%d%d",&u,&v);
			if(_(1,0),printf("%d\n",s),--c)for(i=n+5,s=z=0,memset(h,0,i<<2);--i;memset(g[i],0,n+5<<2))memset(f[i],0,n+5<<2);
		}
	}
}
int main(){return freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout),Sol::M(),0;}
