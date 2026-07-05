#include<bits/stdc++.h>
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define F(i,j,k) for(int i=j;i>=k;--i)
inline int read(){
	int f=1,x=0; char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') f*=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') x=x*10+ch-'0',ch=getchar();
	return f*x;
}
inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
const int maxn=250+10;
int c,T,n,m,a[maxn],b[maxn],ans[maxn],flag,tmp[maxn];
inline bool check(int tim){
	std::deque<int> q;
	f(i,1,n) q.push_back(a[i]);
	f(i,1,tim){
		if(tmp[i]==1){
			int fi=q.front(); q.pop_front();
			int se=q.front(); q.pop_front();
			q.push_back(fi^se);
		}
		else{
			int fi=q.back(); q.pop_back();
			int se=q.back(); q.pop_back();
			q.push_front(fi^se);
		}
	}
	f(i,1,m){
		int now=q.front(); q.pop_front();
		if(b[i]!=now) return false;
	}
	return true;
}
inline void dfs(int x){
	if(flag) return ;
	if(x==n-m+1){
		if(check(n-m)){
			flag=1;
			f(i,1,n-m) ans[i]=tmp[i];
		}
		return ;
	}
	tmp[x+1]=1; dfs(x+1);
	tmp[x+1]=2; dfs(x+1);
}
inline void solve(){
	n=read(); m=read();
	f(i,1,n) a[i]=read();
	f(i,1,m) b[i]=read();
	int tim=n-m;
	if(!tim){
		f(i,1,n) if(a[i]!=b[i]) return puts("No"),void();
		return puts("Yes\n"),void();
	}
	flag=0; dfs(0); 
	if(flag){
		puts("Yes");
		f(i,1,tim) write(ans[i]),putchar(' ');
		putchar('\n');
	}
	else puts("No");
}
inline void work(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(); T=read(); while(T--) solve();
}
signed main(){work();return 0;}