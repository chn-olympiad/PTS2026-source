#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();
	for(;ch<'0'||ch>'9';ch=gc());
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
}
constexpr int _=1e5+5,__=2005;
int C;
int n,q,a[__][__],b[__][__];
std::basic_string<int>e[_];
int rt;
int cmp(int x,int y){
	if(!x||!y){
		if(x)return 1;
		else if(y)return -1;
		else return 0;
	}
	int i=0,j=0,tx=e[x].size()-(x!=rt),ty=e[y].size()-(y!=rt);
	for(;i<tx&&j<ty;){
		int u=e[x][i],v=e[y][i];
		int val=cmp(u,v);
		if(val)return val;
	}
	if(i<tx-1)return 1;
	else if(j<ty-1)return -1;
	else return 0;
}
void dfs(int u,int fa){
	for(int v:e[u])if(v^fa){
		dfs(v,u);
	}
	std::sort(e[u].begin(),e[u].end(),[&](int x,int y){
		if(x==fa)return 0;
		else if(y==fa)return 1;
		else return cmp(x,y)>0?1:0;
	});
}
std::basic_string<int>f,g;
int calc(int x,int y){
	if(x==rt){
		if(y==rt)return 1;
		else return 2;
	}
	else{
		if(y==x)return 1;
		else if(y==rt)return 2;
		else return 3;
	}
}
#define fio(x) freopen(x ".in","r",stdin);freopen(x ".out","w",stdout);
int main(){
	fio("industry");
	rd(C);rd(n);
	for(int i=1,u,v;i<n;++i)rd(u),rd(v),e[u]+=v,e[v]+=u;
	rd(q);
	if(C==1){
		rt=0;
		for(int i=1;i<=n;++i)if(e[i].size()>1u)rt=i;
		for(int x,y,ox,oy,z;q;--q){
			rd(x),rd(y),rd(ox),rd(oy),rd(z);
			f.clear();f+=x;g.clear();g+=y;
			if(ox){
				if(x^y){
					f+=y;
					if(x^rt&&y^rt)f+=rt;
				}
			}
			if(oy){
				if(x^y){
					f+=x;
					if(x^rt&&y^rt)f+=rt;
				}
			}
			int ans=0;
			for(int u:f)for(int v:g)ans+=calc(u,v)<=z;
			printf("%d\n",ans);
		}
		return 0;
	}
	for(int i=1;i<=n;++i){
		rt=i;
		dfs(i,0);
		std::iota(a[i]+1,a[i]+n+1,1);
		std::sort(a[i]+1,a[i]+n+1,[](int x,int y){return cmp(x,y)>0;});
		int p=1;b[i][a[i][1]]=1;
		for(int j=2;j<=n;++j){
			if(cmp(a[i][j-1],a[i][j])>0)p=i;
			b[i][a[i][j]]=p;
		}
	}
	for(int x,y,ox,oy,v;q;--q){
		rd(x),rd(y),rd(ox),rd(oy),rd(v);
		if(b[x][y]<=v)printf("1\n");
		else printf("0\n");
	}
}
/*
288+91+104
goodbye, NOI
AFO on 2026.3.8
//freopen("industry1.in","w",stdont);
*/