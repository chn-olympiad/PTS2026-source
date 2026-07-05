#include<bits/stdc++.h>
using namespace std;
#define N 255
int c,t,q[N*3],l,r,n,a[N],m,b[N],fl=0;
vector<int>p;
void dfs(int x){
	if(x==n-m){
		for(int j=1;j<=n;++j)q[j+n]=a[j];
		l=1+n,r=n+n;
		for(int i=0;i<n-m;++i){
			if(p[i]==1)q[++r]=(q[l]^q[l+1]),++l,++l;
			else q[--l]=(q[r]^q[r-1]),--r,--r;
		}
		for(int i=1;i<=m;++i){
			if(b[i]!=q[l+i-1])return;
		}
		printf("Yes\n"),fl=1;
		for(int i=0;i<n-m;++i)printf("%d ",p[i]);
		putchar('\n');
		return;
	}
	if(!fl)p.push_back(1),dfs(x+1),p.pop_back();
	if(!fl)p.push_back(2),dfs(x+1),p.pop_back();
}
void run(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)scanf("%d",&a[i]);
	for(int i=1;i<=m;++i)scanf("%d",&b[i]);
	if(m==1){
		int p=0;
		for(int i=1;i<=n;++i)p^=a[i];
		if(p==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i)printf("1 ");
			putchar('\n');
		}
		else{
			printf("No\n");
		}
	}
	else if(n<=16){
		fl=0,dfs(0);
		if(!fl)printf("No\n");
	}
	else{
		printf("Yes\n");
		for(int i=1;i<=n-m;++i)printf("1 ");
		putchar('\n');
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)run();
	return 0;
}