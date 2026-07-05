#include<bits/stdc++.h>
using namespace std;
int a[505],b[505];
int cnt=0,cun[505];
deque<int> q;
int n,m;
bool flag=0;
void dfs(int now){
	if(flag){
		return ;
	}
	if(now==m){
		bool flag1=1;
		deque<int> q1;
		for(int i=1;i<=m;i++){
			int x=q.front();
//			printf("%d ",x);
			q.pop_front();
			q1.push_back(x);
			if(x!=b[i]){
				flag1=0;
				break;
			}
		}
//		printf("\n");
		if(flag1){
			flag=1;
			printf("Yes\n");
			for(int i=1;i<=cnt;i++){
				printf("%d ",cun[i]);
			}
			printf("\n");
		}
		while(!q1.empty()){
			int x=q1.back();
			q1.pop_back();
			q.push_front(x);
		}
		
		return ;
	}
	int x=q.front();
	q.pop_front();
	int y=q.front();
	q.pop_front();
	int ans=x^y;
//	printf("1 %d %d %d\n",x,y,ans);
	q.push_back(ans);
	cun[++cnt]=1;
	dfs(now-1);
	cnt--;
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	deque<int> q1; 
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	ans=x^y;
//	printf("2 %d %d %d\n",x,y,ans);
	q.push_front(ans);
	cun[++cnt]=2;
	dfs(now-1);
	cnt--;
	q.pop_front();
	q.push_back(y);
	q.push_back(x); 
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d %d",&c,&t);
	while(t--){
		while(!q.empty()){
			q.pop_back();
		}
		flag=0;
		cnt=0;
		scanf("%d %d",&n,&m);
		long long cc=0,cc1=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			q.push_back(a[i]);
			cc=cc^a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
			cc1=cc1^b[i];
		}
		if(n==m){
			bool flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=0;
					break;
				}
			}
			if(flag){
				printf("Yes\n\n");
			}
			else{
				printf("No\n\n");
			}
			continue;
		}
		if(n==1){
			printf("No\n");
			continue;
		}
		if(m==1){
			if(cc==b[1]){
				printf("Yes\n");
				for(int i=1;i<n;i++){
					printf("1 ");
				}
				printf("\n");
			}
			else{
				printf("No\n");
			}
			continue;
		}
		if(n-m<=16){
			dfs(n);
			if(!flag){
				printf("No\n");
			}
		}
		else{
			if(cc!=cc1){
				printf("No\n");
			}
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				printf("\n");
			}
		}
	}
	return 0;
}
