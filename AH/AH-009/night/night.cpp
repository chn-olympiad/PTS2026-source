#include "bits/stdc++.h"
using namespace std;
const int N=805;
int a[N],b[N],n,m;
int stk[N],top=0;
bool check(int l,int r){
	bool fl=1;
	for(int i=l,j=1;i<=r;i++,j++){
		if(a[i]!=b[j])fl=0;
	}
	if(!fl)return 0;
	printf("Yes\n");
	for(int i=1;i<=top;i++)printf("%d ",stk[i]);
	printf("\n");
	return 1;
}
bool dfs(int l,int r){
	if(r-l+1==m)return check(l,r);
	int x,y;

	stk[++top]=1;
	x=a[l],y=a[l+1];
	a[r+1]=x^y;
	if(dfs(l+2,r+1))return 1;
	a[l]=x,a[l+1]=y;
	top--;

	stk[++top]=2;
	x=a[r-1],y=a[r];
	a[l-1]=x^y;
	if(dfs(l-1,r-2))return 1;
	a[r-1]=x,a[r]=y;
	top--;
	return 0;
}
void work(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i+n]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	top=0;
	if(m==1){
		int res=0;
		for(int i=1;i<=n;i++)res^=a[i];
		if(res!=b[1]){printf("No\n");return;}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("1 ");
		printf("\n");
		return;
	}
	bool fl=dfs(1+n,n+n);
	if(!fl)printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T=0,CT=0;
	scanf("%d%d",&CT,&T);
	while(T--)work();
	return 0;
}