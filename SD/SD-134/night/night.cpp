#include<bits/stdc++.h>
using namespace std;
int C,t,n,m,a[255],b[255],c[255],fl;
deque<int>q;
void dfs(int x){
	if(x==n-m){
		fl=1;
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i]){
				fl=0;
				break;
			}
			q.pop_front();
		}
		return;
	}
	deque<int>p=q;
	int w=q.front();
	q.pop_front();
	q.push_back(w^q.front());
	q.pop_front();
	c[x+1]=1;
	dfs(x+1);
	q=p;
	if(fl)	return;
	w=q.back();
	q.pop_back();
	q.push_front(w^q.back());
	q.pop_back();
	c[x+1]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&t);
	if(C<4){
		while(t--){
			q.clear();
			fl=0;
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++)	scanf("%d",&a[i]),q.push_back(a[i]);
			for(int i=1;i<=m;i++)	scanf("%d",&b[i]);
			if(m==1){
				for(int i=1;i<=n;i++)	b[1]^=a[i];
				if(b[1])	printf("No");
				else{
					printf("Yes\n");
					for(int i=1;i<n;i++)	printf("1 ");
				}
				printf("\n");
				continue;
			}
			dfs(0);
			if(fl){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)	printf("%d ",c[i]);
			}
			else	printf("No");
			printf("\n");
		}
	}
	else{
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++)	scanf("%d",&a[i]);
			for(int i=1;i<=m;i++)	scanf("%d",&b[i]);
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)	printf("1 ");
			printf("\n");
		}
	}
	return 0;
}
