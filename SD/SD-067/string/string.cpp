#include <bits/stdc++.h>
#define LF putchar('\n')
#define SP putchar(' ')
#define ll unsigned long long
#define ui unsigned int
#define N 20005
#define M 30005
#define INF 0x3f3f3f3f
#define mod 1000000007
using namespace std;
template<typename T> void read(T& x) {
	x=0; char ch=getchar(); bool f=false; while(ch<'0' || ch>'9') { if(ch=='-') f=true; ch=getchar(); }
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch&15), ch=getchar(); if(f) x=-x; 
}
template<typename T, typename... Args> void read(T& x, Args&... args) { read(x); read(args...); }
template<typename T> void write(T x) {
	if(x==0) { putchar('0'); return ; } if(x<0) { putchar('-'); x=-x; }
	ui a[25], c=0; while(x) a[++c]=x%10, x/=10; while(c) putchar(a[c--]|48);
}
template<typename T, typename... Ts> void write(T x, Ts... args) { write(x); if(sizeof...(args)!=0) { SP; write(args...); } }
ui n, m, ans_cnt;
char s[N], ans[N], b[N];
void solve() {
	
}
namespace S1 {
	void solve() {
		read(n, m);
		scanf("%s", s+1);
		for(ui i=1; i<=n; ++i) {
			
		}
	}
}
namespace S0 {
ui u[N], v[N], vis[N], f[M], g[M];
void solve() {
	read(n, m);
	scanf("%s", s+1);
	if(n==1 || m<(n-1)*(n+2)>>1) {
		puts("Impossible");
		return;
	}
	m-=(n-1)*(n+2)>>1;
	for(ui i=1; i<=m; ++i) {
		f[i]=500000, g[i]=i;
	}
	for(ui i=1; i<n; ++i)
		u[i]=u[i-1]+i, v[i]=i+1;
	u[n]=n-1, v[n]=1;
	for(ui i=n; i; --i) {
		for(ui j=u[i]; j<=m; ++j) {
			const ui val=f[j-u[i]]+v[i];
			if(val<f[j])
				f[j]=val, g[j]=i;
		}
	}
	if(f[m]<4051) {
		for(ui i=m; i; i=i-u[g[i]])
			++vis[g[i]];
		for(ui i=1; i<=n; ++i)
			putchar(s[i]);
		while(vis[n]--)
			putchar('0');
		vis[n]=0;
		for(ui i=1; i<n; ++i) {
			while(vis[i]--) {
				putchar('1');
				for(ui j=0; j<i; ++j)
					putchar('0');
			}
			vis[i]=0;
		}
		LF;
	}
	else
		puts("Impossible");
}
}
namespace baoli {
void dfs(ui x) {
	if(x>n) {
		const ui y=x-n;
		for(ui i=1; i<=y; ++i) {
			bool flag=true;
			for(ui j=1; j<=n; ++j) {
				if(b[i+j-1]!=s[j]) {
					flag=false;
					break;
				}
			}
			if(flag) {
				ui cnt=0;
				for(ui i=1; i<x; ++i) {
					for(ui j=i, k=1; j<x&&k<=n; ++j, ++k) {
						if(b[j]>s[k])
							break;
						else if(b[j]<s[k]) {
							cnt+=x-j;
							break;
						}
						else if(k<n)
							++cnt;
					}
				}
				if(cnt==m) {
					if(ans_cnt>=x) {
						ans_cnt=x-1;
						for(ui i=1; i<x; ++i)
							ans[i]=b[i];
					}
					return ;
				}
				break;
			}
		}
	}
	if(x>=ans_cnt)
		return ;
	b[x]='0';
	dfs(x+1);
	b[x]='1';
	dfs(x+1);
}
void solve() {
	read(n, m);
	scanf("%s", s+1);
	ans_cnt=16;
	dfs(1);
	if(ans_cnt<16)
		for(ui i=1; i<=ans_cnt; ++i)
			putchar(ans[i]);
	else
		printf("Impossible");
	putchar('\n');
}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ui c, T;
	read(c, T);
	if(c<4) {
		while(T--)
			baoli :: solve();
	}
	else if(c>3&&c<7) {
		while(T--)
			S0 :: solve();
	}
	else if(c>6&&c<=9) {
		while(T--)
			baoli :: solve();
	}
	else {
		while(T--)
			baoli :: solve();
	}
	return 0;
}
