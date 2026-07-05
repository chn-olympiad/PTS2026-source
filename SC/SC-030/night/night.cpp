#include<bits/stdc++.h>

//#define DBG

#ifdef DBG
#define dbg(...) fprintf(stderr,__VA_ARGS__)
#else
#define dbg(...) void()
#endif

#define il inline __attribute((always_inline))

using u32=unsigned int;
using i64=long long;
using u64=unsigned long long;

template<typename T=int>
il T read(){
	T x=0;char c=getchar(),f=0;
	while(c<'0'||'9'<c) f=(c=='-'),c=getchar();
	while('0'<=c&&c<='9') x=x*10+(c&15),c=getchar();
	return f?-x:x;
}

template<typename T>
void print(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) print(x/10),x%=10;
	putchar(x|'0');
}

int subid;

const int N=260;

int n,m;
int A[N*2],B[N];
char ops[N];
char res=0;

void dfs(int p,int l,int r){
	if(r-l+1==m){
		int i;
		for(i=l;i<=r;++i) if(A[i]!=B[i-l+1]) return;
		res=1;
		printf("Yes\n");
		for(i=0;i<p;++i) putchar(ops[i]+'1'),putchar(' ');
		putchar('\n');
		return;
	}
	
	int cp;
	
	ops[p]=0,cp=A[r+1];
	A[r+1]=A[l]^A[l+1];
	dfs(p+1,l+2,r+1);
	if(res) return;
	A[r+1]=cp;
	
	ops[p]=1,cp=A[l-1];
	A[l-1]=A[r-1]^A[r];
	dfs(p+1,l-1,r-2);
	A[l-1]=cp;
}

void solve(){
	int i,xrA=0,xrB=0;
	n=read();
	m=read();
	
//	assert(m!=1);
	
	for(i=n;i<n+n;++i) xrA^=(A[i]=read());
	for(i=1;i<=m;++i)  xrB^=(B[i]=read());
	
	if(xrA!=xrB) return printf("No\n"),void();
	
	res=0,dfs(0,n,n+n-1);
	if(!res) printf("No\n");
}

int main(){
#ifndef ZIGAO
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	
	subid=read();
	int T=read();
	while(T--) solve();
	
	return 0;
}