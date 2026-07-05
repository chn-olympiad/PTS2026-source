#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long
#define uLL unsigned LL

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

#define gc() getchar()
#define putc(x) putchar(x)
namespace IO{
	char ch;bool f;
	template<typename I>void read(I &x){
		for(ch=gc(),f=0;ch<'0'||ch>'9';ch=gc())if(ch=='-')f=1;
		for(x=0;ch>='0'&&ch<='9';ch=gc())x=x*10+(int)(ch-'0');
		if(f)x=-x;
		return;
	}
	char stk[65];int stk1;
	template<typename I>void write(I x){
		if(x<0)putc('-'),x=-x;
		stk1=0;
		do stk[stk1++]=x%10+'0';while(x/=10);
		while(stk1)putc(stk[--stk1]);
		return;
	}
}
using IO::read;using IO::write;

int Tid;

using namespace std;

const int N=1e6+5;

int n,Q;
VI nxt[N];
struct query{
	int si,ti;
	bool ox,oy;
	int lim;
}q[N];

namespace sub1{
	int rt;
	int f(int x,int y){
		if(x==rt)return (y!=rt)+1;
		return (y!=x)+(y!=x&&y!=rt)+1;
	}
	int a[N],a1,Ans;
	void Solve(){
		fr(i,1,n){
			if((int)nxt[i].size()==n-1){
				rt=i;break;
			}
		}
		fr(i,1,Q){
			a1=0;
			a[++a1]=q[i].si;
			if(q[i].si!=rt&&q[i].ti!=rt)a[++a1]=rt;
			if(q[i].si!=q[i].ti)a[++a1]=q[i].ti;
			Ans=0;
			fr(x,1,q[i].ox?a1:1){
				fr(y,q[i].oy?1:a1,a1){
					Ans+=(f(x,y)<=q[i].lim);
				}
			}
			write(Ans);putc('\n');
		}
		return;
	}
}

namespace sub2{
	int dep[N],fa[N][20];
	void dfs(int x){
		for(int j=1;fa[x][j-1]!=0;j++){
			fa[x][j]=fa[fa[x][j-1]][j-1];
		}
		for(int y:nxt[x]){
			if(y==fa[x][0])continue;
			fa[y][0]=x;
			dep[y]=dep[x]+1;
			dfs(y);
		}
		return;
	}
	int LCA(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		fd(i,19,0){
			if(dep[fa[x][i]]>=dep[y]){
				x=fa[x][i];
			}
		}
		fd(i,19,0){
			if(fa[x][i]!=fa[y][i]){
				x=fa[x][i];
				y=fa[y][i];
			}
		}
		if(x!=y)x=fa[x][0];
		return x;
	}
	int dis(int x,int y){
		return dep[x]+dep[y]-2*dep[LCA(x,y)];
	}
	void Solve(){
		fr(i,1,Q){
			if(q[i].ox&&q[i].oy){
				printf("%d\n",dis(q[i].si,q[i].ti));
			}
			else if(q[i].ox==q[i].oy){
				printf("%d\n",(q[i].si==q[i].ti));
			}
			else{
				printf("1\n");
			}
		}
		return;
	}
}

namespace sub5_8{
	int f[2005][2005];
	
	int fa[N],rid[N];
	void dfs(int x){
		rid[x]=0;
		for(int y:nxt[x]){
			if(y==fa[x])continue;
			rid[x]++;
			fa[y]=x;
			dfs(y);
		}
		return;
	}
	
	void Solve(){
		
		fr(i,1,n){
			fa[i]=0;
			dfs(i);
			
			
		}
		
		return;
	}
}

void Main(){
	
	read(n);
	fr(i,1,n-1){
		int x,y;
		read(x);read(y);
		nxt[x].pub(y);
		nxt[y].pub(x);
	}
	read(Q);
	fr(i,1,Q){
		read(q[i].si);
		read(q[i].ti);
		read(q[i].ox);
		read(q[i].oy);
		read(q[i].lim);
	}
	
	if(Tid==1)sub1::Solve();
	else if(Tid==2)sub2::Solve();
	
	return;
}

int main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	read(Tid);
	
	int Test=1;
//	read(Test);
	while(Test--)Main();
	
	return 0;
}
