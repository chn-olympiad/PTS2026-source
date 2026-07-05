#include<bits/stdc++.h>
#define FOR(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
int c,t;
int n,m;
const int N=1021;
int a[N],b[N];
int opt[N],cnt;
bool cg;
void dfs(int l,int r){
	if(r-l==m-1){
		FOR(i,l,r){
			if(a[i]!=b[i-l+1]){
				return ;
			}
		}
		cg=1;
		puts("Yes");
		FOR(i,1,cnt)printf("%d ",opt[i]);
		puts("");
		//FOR(i,l,r)printf("%d ",a[i]);
		//puts("");
		return ;
	}
	//int la=a[l],lb=a[l+1],ra=a[r-1],rb=a[r];
	int RR=a[r+1],LL=a[l-1];
	a[r+1]=a[l]^a[l+1];
	opt[++cnt]=1,dfs(l+2,r+1);
	a[r+1]=RR;
	--cnt;
	if(cg)return ;
	a[l-1]=a[r]^a[r-1];
	opt[++cnt]=2,dfs(l-1,r-2);
	a[l-1]=LL;
	--cnt;
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		cg=0;cnt=0;
		scanf("%d%d",&n,&m);
		FOR(i,n+1,n+n)scanf("%d",&a[i]);
		FOR(i,1,m)scanf("%d",&b[i]);
		dfs(n+1,n+n);
		if(!cg){
			puts("No");
		}
	}
	return 0;
}
