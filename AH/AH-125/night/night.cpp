#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,x,fg,a[10005],ans[10005],f[10005],b[10005];
deque<int> q;
int check(){
	for(int i=1;i<=m;i++){
		f[i]=q.front();
		q.pop_front();
		q.push_back(f[i]);
	}
	for(int i=1;i<=m;i++){
		if(f[i]!=a[i]) return 0;
	}
	return 1;
}
void dfs(int sum){
	if(fg) return;
	if(sum-1==n-m){
		if(check()==1){
			fg=1;
		}
		return;
	}
	ans[sum]=1;
	int l1=q.front();
	q.pop_front();
	int l2=q.front();
	q.pop_front();
	q.push_back(l1^l2);
	dfs(sum+1);
	q.push_front(l2);q.push_front(l1);q.pop_back();
	ans[sum]=2;
	int r1=q.back();
	q.pop_back();
	int r2=q.back();
	q.pop_back();
	q.push_front(r1^r2);
	dfs(sum+1);
	q.push_back(r2);q.push_back(r1);q.pop_front();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		if(c==3||c==0){
			scanf("%d%d",&n,&m);
			int ansc3=0;
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			if(n==m){
				int prf=1;
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]) prf=0;
				}
				if(prf){
					puts("Yes");
					for(int i=1;i<=n-m;i++) printf("1 ");
					puts("");	
				}
				else puts("No");
			}
			else{
				ansc3=a[1]^a[2];
				for(int i=3;i<=n;i++){
					ansc3=ansc3^a[i];
				}
				if(ansc3==b[1]){
					puts("Yes");
					for(int i=1;i<=n-m;i++) printf("1 ");
					puts("");	
				}
				else puts("No");
			}
			continue;
		}
		fg=0;
		while(!q.empty()) q.pop_front();
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&x);
			q.push_back(x);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&a[i]);
		}
		dfs(1);
		if(!fg) puts("No");
		else{
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("%d ",ans[i]);
			puts("");
		}
	}
	return 0;
}
