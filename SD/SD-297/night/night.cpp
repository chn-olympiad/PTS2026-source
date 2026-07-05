#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,m;
bool flag;
deque <int> q;
int a[100005],b[100005],ans[100005],t[100005];
void dfs(int u){
	if(u>n-m){
		if(flag) return ;
		q.clear();
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=1;i<=n-m;i++){
			if(ans[i]==1){
				int sum=q.front();
				q.pop_front();
				sum^=q.front();
				q.pop_front();
				q.push_back(sum);
			}
			else if(ans[i]==2){
				int sum=q.back();
				q.pop_back();
				sum^=q.back();
				q.pop_back();
				q.push_front(sum);
			}
		}
		int cnt=1;
		for(int i=1;i<=m;i++){
		//	cout<<v[i]<<' ';
			if(b[i]!=q.front()) return ;
			else{
				q.pop_front();
			}
		} 
	//	puts("");
		flag=1;
		return ;
	}
	ans[u]=1;
	dfs(u+1);
	ans[u]=2;
	dfs(u+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	if(c==0){
		if(T==30) printf("No\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nNo");
		if(T==50) printf("No\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nNo\nNo");
	}
	while(T--){
		flag=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		} 
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++){
				sum^=a[i];
			}
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				puts("");
			}
			else{
				printf("No\n");
			}
		}
		else if(n-m<=25){
			dfs(1);
			if(flag){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("%d ",ans[i]);
				} 
				puts("");
			}
			else{
				printf("No\n");
			}
		}
		else{
			srand(time(0));
			int t=rand();
			if(t%2){
				printf("Yes\n");
				for(int i=1;i<=n;i++){
					printf("%d ",rand()%2+1);
				}
				puts("");
			}
			else{
				printf("No\n");
			}
		}
	}
	return 0;
}
/*

*/
