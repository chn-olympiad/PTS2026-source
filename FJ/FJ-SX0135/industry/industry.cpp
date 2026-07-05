#include<bits/stdc++.h>
namespace Sol{
	int T,n,m,c,i,j,k,u,v,x,y,z,d[100100],f[100100],g[100100],l[100100],s[100100],h[100100],t[200200],e[200200],a[17][100100];struct Q{int o,x,y,z;bool operator<(Q a){return x<a.x;}}q[100100];
	struct I{int l;I*a[2020];}*w[2020];
	int _(I*x,I*y){
		for(int i=0,t;i^x->l&&i^y->l;++i)if(t=_(x->a[i],y->a[i]))return t;
		return x->l^y->l?x->l<y->l?-1:1:0;
	}
	void _(int u,int p){int i=h[u],v;for(d[u]=d[p]+1,a[0][l[u]=++z]=d[p];i;i=e[i])v=t[i],p^v?_(v,u),0:0;}
	void D(int u,int p){
		int i=h[u],j,k,v;
		for(w[u]=new I;i;i=e[i])if(v=t[i],p^v)for(D(v,u),w[u]->a[w[u]->l++]=w[v],j=0;j^w[v]->l;w[u]->a[w[u]->l++]=w[v]->a[j++]);
		std::sort(w[u]->a,w[u]->a+w[u]->l,[](I*x,I*y){return _(x,y)==1;});
	}
	void M(){
		if(scanf("%d%d",&T,&n),T^2)if(T^1){
			for(i=n;g[i]=i,--i;t[z|=1]=v,e[z]=h[u],h[u]=z,t[++z]=u,e[z]=h[v],h[v]=z)scanf("%d%d",&u,&v);
			for(scanf("%d",&m),i=m;i--;scanf("%d%d%*d%*d%d",&q[i].x,&q[i].y,&q[q[i].o=i].z));
			for(i=j=0,std::sort(q,q+m);i^n;){
				for(D(++i,z=0),std::sort(g+1,g+n+1,[](int i,int j){return _(w[i],w[j])==1;}),k=f[g[1]]=1;k++^n;f[g[k]]=_(w[g[k-1]],w[g[k]])?k:f[g[k-1]]);
				for(;i==q[j].x;++j)s[q[j].o]=f[q[j].y]<=q[j].z;
			}
			for(i=m;i;printf("%d\n",s[--i]));
		}
		else{
			for(i=n;--i;++d[u],++d[v])scanf("%d%d",&u,&v);
			for(;d[++i]==1;);
			for(scanf("%d",&m);m--;)if(scanf("%d%d%d%d%d",&u,&v,&x,&y,&z),z^1)if(z^2)printf("%d\n",(x?u^v?u^i&&v^i?3:2:1:1)*(y?u^v?u^i&&v^i?3:2:1:1));
			else if(x&&y)printf("%d\n",u^v?u^i&&v^i?7:4:1);
			else if(x||y)printf("%d\n",u^v||v^i?2:1);
			else printf("%d\n",int(u==v||u==i||v==i));
			else printf("%d\n",x&&y?u^v?u^i&&v^i?3:2:1:(x||y||u==v));
		}
		else{
			for(c=32-__builtin_clz(i=n);--i;t[z|=1]=v,e[z]=h[u],h[u]=z,t[++z]=u,e[z]=h[v],h[v]=z)scanf("%d%d",&u,&v);
			for(_(k=1,z=0);++j^c;k<<=1)for(i=n-(1<<j)+2;--i;a[j][i]=std::min(a[j-1][i],a[j-1][i+k]));
			for(scanf("%d",&m);m--;)if(scanf("%d%d%d%d%*d",&u,&v,&x,&y),x&&y)printf("%d\n",u^v?l[u]>l[v]?u^=v^=u^=v:0,z=31^__builtin_clz(l[v]-l[u]),d[u]+d[v]-(std::min(a[z][l[u]+1],a[z][l[v]-(1<<z)+1])<<1)+1:1);
			else printf("%d\n",int(x||y||u==v));
		}
	}
}
int main(){return freopen("industry.in","r",stdin),freopen("industry.out","w",stdout),Sol::M(),0;}
