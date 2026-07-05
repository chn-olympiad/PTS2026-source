#include<bits/stdc++.h>
#define fir first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
template <typename ty>
inline void read(ty &x) {
	x=0; bool f=0; char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-') f=1;
		c=getchar();
	}
	while(c>='0'&&c<='9') {
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	if(f) x=-x;
}
template <typename ty,typename ...T>
inline void read(ty &x,T &...te) {
	read(x); read(te...);
}
const int N=260;
int a[N],b[N];
int n,m;
int Ans[N];
deque<int>dq;
bool fin;
void dfs(int dep) {
	if(fin) return ;
	if(dep==n-m) {
		bool flag=true;
		for(int i=1;i<=m;i++) 
			if(dq[i-1]!=b[i]) flag=false;
		if(flag) {
			fin=true;
			puts("Yes");
			for(int i=0;i<n-m;i++) printf("%d ",Ans[i]); puts("");
		}
		return ;
	}
	int sz=dq.size(),x,y;
	x=dq[0],y=dq[1];
	Ans[dep]=1;
	dq.pop_front(); dq.pop_front(); dq.push_back(x^y);
	dfs(dep+1);
	dq.pop_back(); dq.push_front(y); dq.push_front(x);
	
	x=dq[sz-2],y=dq[sz-1];
	Ans[dep]=2;
	dq.pop_back(); dq.pop_back(); dq.push_front(x^y);
	dfs(dep+1);
	dq.pop_front(); dq.push_back(x); dq.push_back(y);
}
int c,T;
void solve() {
	fin=false;
	read(n,m);
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=m;i++) read(b[i]);
	
	int al=0;
	for(int i=1;i<=n;i++) al^=a[i];
	for(int i=1;i<=m;i++) al^=b[i];
	if(al) {
		puts("No");
		return ;
	}
	if(m==1) {
		int al=0;
		for(int i=1;i<=n;i++) al^=a[i];
		if(b[1]==al) {
			puts("Yes");
			for(int i=0;i<n-m;i++) printf("1 "); puts("");
		}
		else puts("No");
		return ;
	}
	if(c==1||c==2) {
		dq.clear();
		for(int i=1;i<=n;i++) dq.push_back(a[i]);
		dfs(0);
		if(!fin) puts("No");
		return ;
	}else { 
		bool flag=false;
		for(int i=1;i<=n;i++) {
			int x=0;
			for(int j=i;j<=n;j++) {
				x^=a[j];
				if(x==b[1]||x==b[2]) flag=true;
			}
		}
		if(flag) {
			puts("Yes");
			for(int i=0;i<n-m;i++) printf("1 "); puts("");
		}
		else puts("No");
		return ;
	}
	puts("No");
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c,T);
	while(T--) 
		solve();
	return 0;
}
