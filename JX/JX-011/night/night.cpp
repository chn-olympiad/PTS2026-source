#include <bits/stdc++.h>
#define ls p<<1
#define rs p<<1|1
#define il inline
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
const int SZ=1000+5;
const int INF=0x3f;
const int NUM_INF=(1LL<<31)-1;
const int MOD=998244353;
const double EPS=1e-9;

int c,t,n,m,a[SZ],b[SZ],flag;
vector<int> ans;

il ll read(){
	ll res=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		res=(res<<3)+(res<<1)+(c^48);
		c=getchar();
	}
	return res*f;
}
il bool check(int L,int R){
	for(int i1=1,i2=L;i1<=m;i1++,i2++)if(b[i1]!=a[i2]) return 0;
	return 1;
}
il void dfs(int L,int R){
	if(flag) return;
	if(R-L+1==m){
		if(check(L,R)) flag=1;
		return;
	}
	ans.push_back(1);
	int c=a[R+1];
	a[R+1]=a[L]^a[L+1];
	dfs(L+2,R+1);
	a[R+1]=c;
	if(flag) return;
	ans.pop_back();
	ans.push_back(2);
	c=a[L-1];
	a[L-1]=a[R]^a[R-1];
	dfs(L-1,R-2);
	a[L-1]=c;
	if(flag) return;
	ans.pop_back();
}
il void solve0(){
	while(t--){
		n=read();m=read();
		ans.clear();flag=0;
		for(int i=1;i<=n;i++) a[300+i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		dfs(301,300+n);
		if(flag){
			puts("Yes");
			for(int i:ans) printf("%d ",i);
			puts("");
		}
		else puts("No");
	}
}
il void solve1(){
	while(t--){
		n=read();m=read();
		int now=0;
		for(int i=1;i<=n;i++) a[i]=read(),now^=a[i];
		for(int i=1;i<=m;i++) b[i]=read();
		if(b[1]==now){
			puts("Yes");
			for(int i=1;i<n;i++) printf("1 ");
			puts("");
		}
		else puts("No");
	}
}
il void solve2(){
	while(t--){
		n=read();m=read();
		int x=0,y=0;
		for(int i=1;i<=n;i++) a[i]=read(),x^=a[i];
		for(int i=1;i<=m;i++) b[i]=read(),y^=a[i];
		if(x==y){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
		}
		else puts("No");
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();t=read();
	if(c<=2) solve0();
	else if(c<=3) solve1();
	else solve2();
	return 0;
}
