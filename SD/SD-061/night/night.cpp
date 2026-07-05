#include<cstdio>
#include<cctype>
#include<vector>
#include<deque>
using namespace std;
int read(){
	int v=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		v=(v<<3)+(v<<1)+(c^48);
		c=getchar();
	}
	return v*f;
}
const int N=250+5;
int C,T,n,m,a[N],b[N];
vector<int>stk,ans;
deque<int>lis;
bool check(){
	lis.clear();
	for(int i=1;i<=n;++i)lis.push_back(a[i]);
	for(int o:stk){
		if(o==1){
			int x=lis.front();
			lis.pop_front();
			int y=lis.front();
			lis.pop_front();
			lis.push_back(x^y);
		}else{
			int x=lis.back();
			lis.pop_back();
			int y=lis.back();
			lis.pop_back();
			lis.push_front(x^y);
		}
	}
	for(int i=1;i<=m;++i)if(b[i]!=lis[i-1])return false;
	return true;
}
void dfs(int tot){
	if(tot<=0){
		if(check())ans=stk;
		return;
	}
	stk.push_back(1);
	dfs(tot-1);
	if(!ans.empty())return;
	stk.pop_back();
	stk.push_back(2);
	dfs(tot-1);
	if(!ans.empty())return;
	stk.pop_back();
}
void solve(){
	ans.clear(),stk.clear();
	n=read(),m=read();
	for(int i=1;i<=n;++i)a[i]=read();
	for(int i=1;i<=m;++i)b[i]=read();
	if(n==m){
		for(int i=1;i<=n;++i){
			if(a[i]!=b[i]){
				puts("No");
				return;
			}
		}
		puts("Yes\n");
		return;
	}
	if(m==1){
		int sum=0;
		for(int i=1;i<=n;++i)sum^=a[i];
		if(sum==b[1]){
			puts("Yes");
			for(int i=1;i<=n-m;++i){
				putchar('1');
				putchar(' ');
			}
			putchar('\n');
		}else puts("No");
		return;
	}
	dfs(n-m);
	if(ans.empty())puts("No");
	else{
		puts("Yes");
		for(int op:ans)printf("%d ",op);
		putchar('\n');
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read(),T=read();
	while(T--)solve();
	return 0;
}
