#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10;
long long c,t,n,m,a[N],b[N],hh[N],tt[N],cnt[N][N],ans[N];
bool flag;
void dfs(int x){
	if(x==n-m+1){
		for(int i=hh[x-1];i<=tt[x-1];i++){
			if(cnt[x-1][i]!=b[i-hh[x-1]+1]){
				return;
			}
		}
		flag=true;
		return;
	}
	if(flag){
		return;
	}
	int cntt=0;
	hh[x]=hh[x-1],tt[x]=tt[x-1];
	memcpy(cnt[x],cnt[x-1],sizeof cnt[x-1]);
	ans[x]=1;
	cntt=cnt[x-1][hh[x-1]]^cnt[x-1][hh[x-1]+1];
	cnt[x][hh[x]]=cnt[x][hh[x]+1]=0;
	hh[x]+=2;
	cnt[x][++tt[x]]=cntt;
	dfs(x+1);
	if(flag){
		return;
	}
	hh[x]=hh[x-1],tt[x]=tt[x-1];
	memcpy(cnt[x],cnt[x-1],sizeof cnt[x-1]);
	ans[x]=2;
	cntt=cnt[x-1][tt[x]]^cnt[x-1][tt[x]-1];
	cnt[x][tt[x]]=cnt[x][tt[x]-1]=0;
	tt[x]-=2;
	cnt[x][--hh[x]]=cntt;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);
			cnt[0][i+300]=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%lld",&b[i]);
		}
		if(m==1){
			int cnt=0;
			for(int i=1;i<=n;i++){
				cnt^=a[i];
			}
			if(cnt==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				printf("\n");
			}else{
				printf("No\n");
			}
			continue;
		}
		hh[0]=301,tt[0]=n+300;
		flag=false;
		dfs(1);
		if(flag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%lld ",ans[i]);
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	return 0;
}
