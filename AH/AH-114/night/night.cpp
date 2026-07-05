#include<bits/stdc++.h>
using namespace std;
int a[251],b[251],D[751],H,T;
vector<int> czxl;
int dfs(int now,int to){
	if(now==to){
		for(int i=H,j=1;i<=T;i++,j++)if(D[i]!=b[j])return 0;
		return 1;
	}
	int tmp1=D[H],tmp2=D[H+1];
	H+=2,T++;
	D[T]=tmp1^tmp2;
	czxl.push_back(1);
	if(dfs(now-1,to))return 1;
	czxl.pop_back();
	D[T]=0;T--;H-=2;
	D[H]=tmp1;D[H+1]=tmp2;
	tmp1=D[T],tmp2=D[T-1];
	H--,T-=2;
	D[H]=tmp1^tmp2;
	czxl.push_back(2);
	if(dfs(now-1,to))return 1;
	czxl.pop_back();
	D[H]=0;H++;T+=2;
	D[T]=tmp1,D[T-1]=tmp2;
	return 0;
}
void work3(){
	int n,m;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	int X=0,Y=0;
	for(int i=1;i<=n;i++)X^=a[i];
	for(int i=1;i<=m;i++)Y^=b[i];
	if(X!=Y){
		printf("No\n");
		return;
	}
	printf("Yes\n");
	if(n==m){
		printf("\n");
		return;
	}
	for(int i=1;i<n-m;i++)printf("1 ");
	printf("1\n");
}
void work2(){
	int n,m;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	int X=0,Y=0;
	for(int i=1;i<=n;i++)X^=a[i];
	for(int i=1;i<=m;i++)Y^=b[i];
	if(X!=Y){
		printf("No\n");
		return;
	}
	for(int i=1;i<=n;i++)D[250+i]=a[i];
	H=251,T=250+n;
	if(dfs(n,m)){
		printf("Yes\n");
		if(n!=m){
			for(int i=0;i<czxl.size()-1;i++)printf("%d ",czxl[i]);
			printf("%d\n",czxl[czxl.size()-1]);
		}
		else printf("\n");
	}
	else printf("No\n");
	for(int i=H;i<=T;i++)D[i]=0;
	czxl.clear();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	if(c==3){
		while(t--)work3();
	}
	else if(c<=2){
		while(t--)work2();
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
