#include<bits/stdc++.h>
#define qwe(i,l,r) for(int i=(l);i<=(r);++i)
#define ewq(i,l,r) for(int i=(l);i>=(r);--i)
#define fir first
#define sec second
#define mkp make_pair
#define int long long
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
const int N=255;
int n,m,T;
int a[N],b[N];
namespace solve1{
	deque<int>q;
	int c[N],d[N],e[N];
	void init(){
		e[0]=0;
		while(!q.empty())q.pop_front();
		qwe(i,1,n)q.push_back(a[i]);
	}
	void dfs(int u){
		if(u==n-m+1){
			int top=0;
			while(!q.empty()){
				c[++top]=q.front();
				q.pop_front();
			}
			qwe(i,1,m){
				if(c[i]!=b[i]){
					top=0;
					break;
				}
			}
			if(top){
				qwe(i,1,n-m)e[i]=d[i];
				e[0]=1;
			}
			qwe(i,1,m)q.push_back(c[i]);
			return;
		}
		int x=q.front();q.pop_front();
		int y=q.front();q.pop_front();
		q.push_back(x^y);
		d[u]=1;
		dfs(u+1);
		q.pop_back();
		q.push_front(y);
		q.push_front(x);
		
		x=q.back();q.pop_back();
		y=q.back();q.pop_back();
		q.push_front(x^y);
		d[u]=2;
		dfs(u+1);
		q.pop_front();
		q.push_back(y);
		q.push_back(x);
	}
	void main(){
		init();
		dfs(1);
		if(e[0]){
			puts("Yes");
			qwe(i,1,n-m)printf("%lld ",e[i]);
			puts("");
		}
		else puts("No");
	}
}
namespace solve2{
	void main(){
		int ans=0;
		qwe(i,1,n)ans^=a[i];
		if(ans==b[1]){
			puts("Yes");
			qwe(i,1,n-1)printf("1 ");puts("");
		}
		else{
			puts("No");
		}
	}
}
namespace solve3{
	int s[N];
	bool v[55][55][55][55];
	int check(int w,int x,int y,int z){
		cout<<w<<' '<<x<<' '<<y<<' '<<z<<'\n';
		if(w+x+y+z<=2){
			if(w==1&&x==1||y==1&&z==1)return 1;
			return 0;
		}
		if(w>1)return check(w&1,x,y+(w>>1),z);
		if(z>1)return check(w,x+(z>>1),y,z&1);
		if(x>1&&!w&&y)return check(w,x&1,y,z+(x>>1));
		if(y>1&&!z&&x)return check(w+(x>>1),x,y&1,z);
		if(w==0&&x==0)return check(y,z,0,0);
		if(y==0&&z==0)return check(0,0,w,x);
		return 0;
	}
	void wr(int k,int op){
		while(k--)printf("%lld ",op+1);
	}
	void wr1(int x,int y,int op){
		if(x==1&&y==1)return;
		if(x>y){
			wr(x>>1,op);
			wr1(x>>1,y,!op);
		}
		else{
			wr(y>>1,!op);
			wr1(x,y>>1,!op);
		}
	}
	void main(){
		s[0]=0;
		qwe(i,1,n)s[i]=s[i-1]^a[i];
		qwe(l,1,n){
			qwe(r,l,n){
				if(r-l==n-1)continue;
				int k=s[r]^s[l-1];
				if(k==b[1]&&(s[n]^k)==b[2]){//101
					if(check(0,l-1,r-l+1,n-r)){
						puts("Yes");
						return;
					}
				}
				if(k==b[2]&&(s[n]^k)==b[1]){//010
					if(check(l-1,r-l+1,n-r,0)){
						puts("Yes");
						return;
					}
				}
			}
		}
		puts("No");
	}
}
void solve(){
	n=read();m=read();
	qwe(i,1,n)a[i]=read();
	qwe(i,1,m)b[i]=read();
	if(n<=16){
		solve1::main();
		return;
	}
	if(m==1){
		solve2::main();
		return;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	T=read();
	int Q=read();
	while(Q--)solve();
}

/*
 50 2
90720029 734605254 920842102 26275598 1025695109 172113404 872362461 322153421 26801986 473275274 604036505 248827607 75525247 937581167 934722198 238174356 613962113 325438611 199918449 431853853 808834286 677340296 275301041 369306558 476574805 765003127 627058859 14406672 1027089974 195818367 957349410 608576960 886345783 116098604 897441137 325370519 451026836 825632216 755453915 859245674 653118509 98255899 207367097 551974457 496042287 250148691 121321488 331571183 208556532 364681063
90720029 44155328
*/
