#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[600],b[600],p[300];
void print(int x){
	printf("Yes\n");
	for(int i=1;i<=x;i++){
		printf("%d ",p[i]);
	}
	printf("\n");
}
int dfs(int l,int r,int k){
	if(r-l+1==m){
		for(int i=l;i<=r;i++){
			if(a[i]!=b[i-l+1]){
				return 0;
			}
		}
		print(k);
		return 1;
	}
	k++;
	int l1=a[l],l2=a[l+1],rr=a[r+1];
	p[k]=1;
	a[r+1]=l1^l2;
	if(dfs(l+2,r+1,k))return 1;
	a[l]=l1;a[l+1]=l2;a[r+1]=rr;
	int r1=a[r-1],r2=a[r],ll=a[l-1];
	p[k]=2;
	a[l-1]=r1^r2;
	if(dfs(l-1,r-2,k))return 1;
	a[l-1]=ll;a[r-1]=r1;a[r]=r2;
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=201;i<=n+200;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(!dfs(201,200+n,0))printf("No\n");
	}
	return 0;
}
