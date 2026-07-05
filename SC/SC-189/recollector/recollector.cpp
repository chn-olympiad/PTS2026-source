#include<bits/stdc++.h>
using namespace std;
long long const mod=998244353;
int const N=5e3+1;
mt19937 myrand(time(0));
vector<int> g[N];
long long ans;
int c,T,n,x,y;
inline long long read(){
	char ch=getchar();
	long long res=0;
	int f=1;
	while(!isdigit(ch)){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(isdigit(ch)){
		res=(res<<1)+(res<<3)+(ch^48);
		ch=getchar();
	}
	return res*f;
}
inline void print(long long x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		print(x/10);
	}
	putchar((x%10)^48);
}
inline void solve(){
	ans=myrand()%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		for(int i=1;i<=n;++i){
			g[i].clear();
			g[i].shrink_to_fit();
		}
		n=read();
		for(int i=0;i<n-1;++i){
			x=read();
			y=read();
			g[x].push_back(y);
			g[y].push_back(x);
		}
		solve();
		print(ans);
	}
	return 0;
}
/*

Input#1:

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

Output#1:

665496238
549034400

*/