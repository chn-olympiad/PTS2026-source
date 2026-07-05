#include<bits/stdc++.h>
using namespace std;
const int maxn=255,N=250;

int n,m,a[maxn],b[maxn];
void Solvem1(){
	int sum=0;
	for(int i=1;i<=n;i++)
		sum^=a[i];
	if(sum==b[1]){
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("1 ");
		printf("\n");
	}
	else printf("No\n");
}

bool Solve2(){
	for(int i=1;i<=m;i++)
		if(a[i]!=b[i]) return false;
	return true;
}

int c[maxn*3],opt[maxn];
bool Chk(){
	int l=1+N,r=n+N;
	for(int i=1;i<=n;i++) c[i+N]=a[i];
	for(int i=1;i<=n-m;i++){
		if(opt[i]==1){
			int tmp=c[l]^c[l+1]; l+=2;
			c[++r]=tmp;
		}
		else{
			int tmp=c[r]^c[r-1]; r-=2;
			c[--l]=tmp;
		}
	}
	for(int i=l,j=1;i<=r;i++,j++)
		if(c[i]!=b[j]) return false;
	return true;
}

bool ok;
void Dfs(int len){
	if(len==n-m+1){
		if(Chk()){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",opt[i]);
			printf("\n");
			ok=1;
		}
		return;
	}
	opt[len]=1,Dfs(len+1);
	if(ok) return;
	opt[len]=2,Dfs(len+1);
}

void Solvebl(){
	ok=0,Dfs(1);
	if(!ok) printf("No\n");
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,T; scanf("%d%d",&id,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1){
			Solvem1();
			continue;
		}
		if(n==m){
			if(Solve2()) printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		Solvebl();
	}
	return 0;
}
