#include<bits/stdc++.h>
#define int long long
#define ll long long
#define pii pair<int,int>
#define fr first
#define sc second
#define gtc getchar
#define ptc putchar
#define root 1,1,n
#define lsrt rt<<1
#define rsrt rt<<1|1
using namespace std;
ll read(){
	ll x=0,f=1;char ch=gtc();
	while(ch<'0'||ch>'9') {if(ch=='-') f=-1; ch=gtc();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0',ch=gtc();}
	return x*f;
}
void write(ll x){
	if(x<0) ptc('-'),x=-x;
	if(x>=10) write(x/10);
	ptc(x%10+'0');
}
inline void println(ll x){ write(x),ptc('\n'); }
inline void printsp(ll x){ write(x),ptc(' ');}
const int maxn=255;
int n,m,Test,T,a[maxn],b[maxn],rk[maxn],flag=0;


bool check(){
	deque<int> q;
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if(rk[i]==1){
			int p1=q.front(); q.pop_front();
			int p2=q.front(); q.pop_front();
			q.push_back(p1^p2);
		}else{
			int p1=q.back(); q.pop_back();
			int p2=q.back(); q.pop_back();
			q.push_front(p1^p2);
		}
	}
	for(int i=1;i<=m;i++){
		int p=q.front(); q.pop_front();
//		cout<<p<<" ppp\n";
		if(p!=b[i]) return 0;
	}
	return 1;
}
void dfs(int dep){
	if(flag) return ;
	if(dep==n-m+1){
		if(check()){
			flag=1;	
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				printsp(rk[i]);
			ptc('\n');
		}
		return ;
	}
	rk[dep]=1,dfs(dep+1);
	rk[dep]=2,dfs(dep+1);
}
void solve(){
	flag=0;
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	dfs(1);
	if(!flag){
		puts("No");
		return ;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	Test=read(),T=read(); 
	while(T--) solve();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
