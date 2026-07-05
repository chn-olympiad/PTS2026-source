#include<bits/stdc++.h>
using namespace std;
const int N=255;
bool flag=0;
int c,T,n,m,a[N],b[N],d[N];
void dfs(int x){
	if(flag)return;
	if(x==n-m+1){
		deque<int>q;
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
			if(d[i]==1){
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			else{
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front())return;
			q.pop_front();
		}
		flag=1;
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("%d ",d[i]);
		printf("\n");
		return;
	}
	d[x]=1;
	dfs(x+1);
	d[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		if(1<=c&&c<=2){
			flag=0;
			dfs(1);
			if(!flag)printf("No\n");
		}
	}
	return 0;
}
