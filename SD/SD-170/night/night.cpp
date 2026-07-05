#include <iostream>
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
#include <queue>
using namespace std;
int c,t,n,m,a[1001],tmp[1001],b[1001],fl,ans[101],l,r;
bool ck(){
	l=n+1,r=(n<<1);
	for(int i=l;i<=r;i++)tmp[i]=a[i-n];
	for(int i=1;i<=n-m;i++){
		if(ans[i]==1){
			l+=2;
			r++;
			tmp[r]=tmp[l-2]^tmp[l-1];
		}else{
			l--;
			r-=2;
			tmp[l]=tmp[r+2]^tmp[r+1];
		}
	}
	for(int i=1;i<=m;i++){
		if(tmp[l+i-1]!=b[i])return 0;
	}
	return 1;
}
void dfs(int x){
	if(x>n-m){
		if(ck()){
			fl=1;
		}
		return;
	}
	ans[x]=1;
	dfs(x+1);
	if(fl)return;
	ans[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		for(int i=1;i<=n-m;i++)ans[i]=0;
		scanf("%d%d",&n,&m);
		fl=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		dfs(1);
		if(fl){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%d ",ans[i]);
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	return 0;
}
