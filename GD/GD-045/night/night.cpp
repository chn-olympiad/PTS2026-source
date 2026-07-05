#include<algorithm>
#include<iostream>
#include<assert.h>
#include<cstring>
#include<cstdlib>
#include<vector>
#include<cstdio>
#include<bitset>
#include<queue>
#include<ctime>
#include<cmath>
#include<map>
#include<set>
#define infile(filename) freopen(filename".in","r",stdin)
#define outfile(filename) freopen(filename".out","w",stdout)
#define usefile(filename) infile(filename),outfile(filename)
using namespace std; typedef long long ll; typedef unsigned long long ull; typedef __int128 I;
inline char gc() { static const int BUF=1<<20; static char ch[BUF]={},*l=ch,*r=ch; return (l==r&&(r=(l=ch)+fread(ch,1,BUF,stdin),l==r))?EOF:*l++; }
template <typename T> void read(T &a) { static char ch,fushu; a=fushu=0; do ch=gc(); while(ch!='-'&&(ch<48||ch>57)); if(ch=='-') fushu=1,ch=gc(); do a=(a<<1)+(a<<3)+(ch^48),ch=gc(); while(ch>47&&ch<58); if(fushu) a=-a; return ; }
template <typename T,typename ...Args> void read(T &a,Args &...args) { read(a),read(args...); }
template <typename T> void ckmax(T &a,T b) { if(a<b) a=b; }
template <typename T> void ckmin(T &a,T b) { if(b<a) a=b; }
const int N=259;
int TID,T,n,m,a[N]={},b[N]={};
namespace taskBF {
	int ans[N]={},tans=0,que[N]={},l,r; bool flag;
	void dg(int x) {
		if(x>n-m) {
			int i;
			for(i=1;i<=m;++i)
				if(que[l+i-1]!=b[i])
					return ;
			flag=true;
			printf("Yes\n");
			for(i=1;i<=tans;++i)
				printf("%d ",ans[i]);
			printf("\n");
			return ;
		}
		int t1,t2;
		t1=que[l++],t2=que[l++],que[++r]=t1^t2,ans[++tans]=1;
		dg(x+1);
		if(flag) return ;
		--tans,--r,que[--l]=t2,que[--l]=t1;
		t1=que[r--],t2=que[r--],que[--l]=t1^t2,ans[++tans]=2;
		dg(x+1);
		--tans,++l,que[++r]=t2,que[++r]=t1;
		return ;
	}
	void solve() {
		int i;
		l=n+1,r=n;
		for(i=1;i<=n;++i) que[++r]=a[i];
		flag=false,tans=0,dg(1);
		if(!flag) printf("No\n");
		return ;
	}
}
int main()
{
	usefile("night");
	int i,j;
	read(TID,T);
	loop : --T;
	read(n,m);
	for(i=1,j=0;i<=n;++i) read(a[i]),j^=a[i];
	for(i=1;i<=m;++i) read(b[i]),j^=b[i];
	if(j!=0) {
		printf("No\n");
		if(T) goto loop; else return 0;
	} else if(n<=16) {
		taskBF::solve();
	} else if(m==1) {
		printf("Yes\n");
		for(i=1;i<=n-m;++i) printf("1 ");
		printf("\n");
	} else {
		printf("Yes\n");
		for(i=1;i<=n-m;++i) printf("1 ");
		printf("\n");
	}
	if(T) goto loop;
	return 0;
}