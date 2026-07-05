#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,t,a[255],b[255],c[255];
void dfs(int d,int x){
	if(t) return;
	if(d==m){
		for(int i=1;i<=m;i++) if(a[i]!=b[i]) return;
		puts("Yes");
		for(int i=1;i<x;i++) printf("%d ",c[i]);
		putchar('\n'),t=1;
		return;
	}
	int A[255];
	for(int i=1;i<=d;i++) A[i]=a[i];
	a[d]^=a[d-1],c[x]=2;
	for(int i=d-1;i;i--) a[i]=a[i-1];
	a[1]=a[d],dfs(d-1,x+1);
	for(int i=1;i<=d;i++) a[i]=A[i];
	a[0]=a[1]^a[2],c[x]=1;
	for(int i=1;i<d-1;i++) a[i]=a[i+2];
	a[d-1]=a[0],dfs(d-1,x+1);
	for(int i=1;i<=d;i++) a[i]=A[i];
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++) s^=a[i];
			if(s==b[1]){
				puts("Yes");
				for(int i=1;i<n;i++) printf("1 ");
				putchar('\n');
			}
			else puts("No");
			continue;
		}
		t=0,dfs(n,1);
		if(!t) puts("No");
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
