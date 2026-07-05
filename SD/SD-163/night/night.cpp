#include<bits/stdc++.h>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod
#define maxn 255
#define int long long
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
int C,T,n,m,a[maxn],b[maxn];
namespace Sub1{
	int ans[maxn];
	std::deque<int> dq;
	void opt1(){
		int x=dq.front();dq.pop_front();
		int y=dq.front();dq.pop_front();
		dq.push_back(x^y);
	}
	void opt2(){
		int x=dq.back();dq.pop_back();
		int y=dq.back();dq.pop_back();
		dq.push_front(x^y);
	}
	void solve(){
		for(int i=0;i<(1<<(n-m));i++){
			while(!dq.empty()) dq.pop_back();
			for(int j=1;j<=n;j++) dq.push_back(a[j]);
			for(int j=1;j<=n-m;j++){
				ans[j]=((i>>(j-1))&1)+1;
				if(ans[j]==1) opt1();
				else opt2();
			}
			int flag=1;
			for(int i=1;i<=m;i++){
				if(dq[i-1]!=b[i]) flag=0;
			}
			if(flag){
				puts("Yes");
				for(int i=1;i<=n-m;i++) printf("%lld ",ans[i]);
				puts("");
				return;
			} 
		}
		puts("No");
	}
}
namespace Sub2{
	void solve(){
		int ans=0;
		for(int i=1;i<=n;i++) ans^=a[i];
		if(ans==b[1]){
			puts("Yes");
			for(int i=1;i<=n-1;i++) printf("1 ");
			puts("");
		}else puts("No");
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(C<=2) Sub1::solve();
		else if(C==3) Sub2::solve();
		else{
			int res1=0,res2=0; 
			for(int i=1;i<=n;i++) res1^=a[i];
			for(int i=1;i<=m;i++) res2^=b[i];
			if(res1==res2){
				puts("Yes");
				for(int i=1;i<=n-m;i++) printf("1 ");
				puts("");
			}else puts("No");
		}
	}
	return 0;
}
/*
? Sub 1~3

*/

