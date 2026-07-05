#include<bits/stdc++.h>
using namespace std;
template<typename T> void read(T &x){
	T w=1;
	x=0;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') w=-1;
		c=getchar();
	}
	while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	x*=w;
}
template<typename T> void write(T x){
	if(x<0) putchar('-'),x=(~x)+1;
	if(x>9) write(x/10);
	putchar(x%10^48);
}
typedef long long ll;
const int N=300;
int n,m;
int a[N],b[N],ans[N];
deque<int>q;
bool fl;
void dfs(int pos){
	if(fl) return ;
	if(pos==0){
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			if(ans[i]==1){
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}
			else{
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		int now=0;
		bool op=1;
		while(q.size()){
			int x=q.front();
			q.pop_front();
			now++;
			if(x!=b[now]){
				op=0;
				break;
			}
		}
		while(q.size()) q.pop_front();
		if(op){
			fl=1;
			return ;
		}
		return ;
	}
	ans[pos]=1;
	dfs(pos-1);
	if(fl) return ;
	ans[pos]=2;
	dfs(pos-1);
	if(fl) return ;
}
void solve(){
	read(n),read(m);
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=m;i++) read(b[i]);
	fl=0;
	dfs(n-m);
	if(fl){
		puts("Yes");
		for(int i=1;i<=n-m;i++) write(ans[i]),putchar(' ');
		putchar('\n');
	}
	else puts("No");
}
void solve2(){
	read(n),read(m);
	int sum=0;
	for(int i=1;i<=n;i++) read(a[i]),sum^=a[i];
	for(int i=1;i<=m;i++) read(b[i]);
	if(sum!=b[1]) puts("No");
	else{
		puts("Yes");
		for(int i=1;i<=n-m;i++) write(1),putchar(' ');
		putchar('\n');
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	read(c),read(T);
	while(T--){
		if(0<=c&&c<=2) solve();
		else if(c==3) solve2();
	}
	return 0;
}

