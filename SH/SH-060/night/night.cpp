#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
int a[255],b[255];
namespace Sol1{
	deque<int> dq;
	void solve(){
		int x=n-m;
		for(int i=0;i<(1<<x);i++){
			dq.clear();
			for(int j=1;j<=n;j++)dq.push_back(b[j]);
			for(int j=0;j<x;j++)
				if((i>>j)&1){
					int t1=dq.back();dq.pop_back();
					int t2=dq.back();dq.pop_back();
					dq.push_front(t1^t2);
				}else{
					int t1=dq.front();dq.pop_front();
					int t2=dq.front();dq.pop_front();
					dq.push_back(t1^t2);
				}
			bool vis=1;
			for(int j=1;j<=m;j++)
				if(dq.front()!=b[j]){
					vis=0;
					break;
				}else dq.pop_front();
			if(vis){
				puts("Yes");
				for(int j=0;j<x;j++)printf("%d ",((i>>j)&1)+1);
				puts("");
				return ;
			}
		}
		puts("No");
	}
	void work(){
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++)scanf("%d",&a[i]);
			for(int i=1;i<=m;i++)scanf("%d",&b[i]);
			solve();
		}
	}
}
namespace Sol2{
	void work(){
		while(t--){
			scanf("%d%d",&n,&m);
			int sum=0;
			for(int i=1;i<=n;i++)scanf("%d",&a[i]),sum^=a[i];
			for(int i=1;i<=m;i++)scanf("%d",&b[i]);
			if(sum==b[1]){
				puts("Yes");
				for(int i=1;i<=n-m;i++)printf("2 ");puts("");
			}else{
				puts("No");
			}
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c<=2)Sol1::work();
	else Sol2::work();
	return 0;
}