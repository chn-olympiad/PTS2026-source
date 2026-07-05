#include<bits/stdc++.h>
#define int long long
#define MAXN 255
using namespace std;
int c,T,n,m,a[MAXN],b[MAXN],d[MAXN],flag;
deque<int>q;
void f(int x){
	if(x==n-m+1){
		for(int i=1;i<=n-m;i++){
			printf("%lld",d[i]);
		}
		printf("\n");
		q.clear();
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			if(d[i]==1){
				int a=q.front();
				q.pop_front();
				int b=q.front();
				q.pop_front();
				q.push_back(a^b);
			}else{
				int a=q.back();
				q.pop_back();
				int b=q.back();
				q.pop_back();
				q.push_front(a^b);
			}
		}
		int ff=1;
		for(int i=1;i<=m;i++){
			int x=q.front();q.pop_front();
			if(x!=b[i]){
				ff=0;
				break;
			}
		}
		if(ff)flag=1;
		return;
	}
	if(flag)return;
	d[x]=1;
	f(x+1);
	if(flag)return;
	d[x]=2;
	f(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--){
		scanf("%lld%lld",&n,&m);
		if(n>16){
			printf("No\n");
			continue;
		}
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%lld",&b[i]);
		}
		flag=0;
		f(1);
		if(flag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)printf("%lld ",d[i]);
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	return 0;
}

