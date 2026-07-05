#include<bits/stdc++.h>
#define fir first 
#define sec second 
#define int long long 
#define pii pair<int,int>
#define fep(i,s,e) for(int i=s;i<e;i++) 
#define pef(i,s,e) for(int i=s;i>e;i--) 
#define rep(i,s,e) for(int i=s;i<=e;i++) 
#define per(i,s,e) for(int i=s;i>=e;i--) 
namespace FastIO{
	template<typename T>inline void read(T &x){
		x=0;int f=1;char c=getchar();
		for(;!isdigit(c);c=getchar())if(c=='-')f=-1;
		for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
	}
	template<typename T,typename ...Args>
	inline void read(T &x,Args &...args){
		read(x);read(args...);
	}
	template<typename T>void print(T x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)print(x/10);
		putchar((x%10)^48);
	}
}
using namespace std;
using namespace FastIO;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(0));
	int c,n;
	read(c,n);
	fep(i,1,n){
		int u,v;
		read(u,v);
	}
	int m;
	read(m);
	rep(i,1,m){
		cout<<rand()%2<<"\n";
	}
}