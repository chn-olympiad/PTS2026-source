#include<bits/stdc++.h>
#define int long long
#define qwe(i,l,r)for(int i=(l);i<=(r);++i)
#define ewq(i,l,r)for(int i=(l);i>=(r);--i)
#define mkp make_pair
#define fir first
#define sec second
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f=ch=='-'?-f:f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return f*x;
}
int Max(int a,int b){
	return a>b?a:b;
}
int Min(int a,int b){
	return a<b?a:b;
}
const int N=1e5+5;
int c,n;
int h[N],ne[N<<1],t[N<<1],cnt,d[N];
void add_edge(int x,int y){
	t[++cnt]=y;
	ne[cnt]=h[x];
	h[x]=cnt;
	++d[x];
}
namespace _1{
	void main(){
		int mm=1;
		qwe(i,2,n)if(d[i]>d[mm])mm=i;
		int m=read();
		while(m--){
			int x=read(),y=read(),o1=read(),o2=read(),r=read(),len=0;
			if(x==y)o1=o2=0,len=1;
			else if(x==mm||y==mm)o1<<=1,o2<<=1,len=2;
			else o1*=3,o2*=3,len=3;
			o1=Max(o1,1);
			o2=Max(o2,1);
			if(r==1){
				if(len!=1&&o1==1&&o2==1)puts("0");
				else printf("%lld\n",Min(o1,o2));
			}
			if(r==2){
				if(o1==3&&o2==3)printf("7\n");
				else if(o1==3||o2==3)puts("2");
				else if(len==3)puts("0");
				else printf("%lld\n",o1*o2);
			}
			if(r>=3)printf("%lld\n",o1*o2);
		}
	}
}
namespace _2{
	int f[N][22],dep[N];
	void dfs(int u,int fa){
		dep[u]=dep[fa]+1;
		f[u][0]=fa;
		qwe(i,1,20)f[u][i]=f[f[u][i-1]][i-1];
		for(int e=h[u];e;e=ne[e])if(t[e]!=fa)dfs(t[e],u);
	}
	int lca(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		ewq(i,20,0)if(dep[f[x][i]]>=dep[y])x=f[x][i];
		if(x==y)return x;
		ewq(i,20,0){
			if(f[x][i]!=f[y][i]){
				x=f[x][i];
				y=f[y][i];
			}
		}
		return f[x][0];
	}
	void main(){
		dfs(1,0);
		int m=read();
		while(m--){
			int x=read(),y=read(),o1=read(),o2=read(),r=read();
			int k=lca(x,y);
			int len=dep[x]+dep[y]-dep[k]*2;
			if(o1&&o2)printf("%lld\n",len+1);
			else if(o1||o2)puts("1");
			else puts("0");
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();n=read();
	qwe(i,1,n-1){
		int x=read(),y=read();
		add_edge(x,y);
		add_edge(y,x);
	}
	if(c==1)_1::main();
	if(c==2)_2::main();
}
