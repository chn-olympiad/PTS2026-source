#include<bits/stdc++.h>
using namespace std;
const int N=310;
int C,T,n,m;
int a[N],b[N],t[N],s[N];
void subtask1(){
	int tmp=0;
	for(int i=1;i<=n;i++) tmp^=a[i];
	if(tmp!=b[1]) printf("No\n");
	else{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)
		  printf("1 ");
		printf("\n");
	}
}
void twrite(int S){
	printf("Yes\n");
	for(int i=0;i<n-m;i++)
	  printf("%d ",((S>>i)&1)+1);
	printf("\n");
}
void subtask2(){
	for(int S=0;S<(1<<(n-m));S++){
		int l=n+1,r=2*n,fl=1;
		for(int i=1;i<=n;i++) t[i+n]=a[i];
		for(int i=0;i<n-m;i++){
			int x=(S>>i)&1;
			if(!x) t[++r]=t[l]^t[l+1],t[l]=t[l+1]=0,l+=2;
			else t[--l]=t[r]^t[r-1],t[r]=t[r-1]=0,r-=2;
		}
		for(int i=l;i<=r;i++)
		  if(t[i]!=b[i-l+1]){fl=0;break;}
		if(fl){twrite(S);return ;}
	}
	printf("No\n");
}
void subtask3(){
	for(int i=1;i<=n;i++) s[i]=s[i-1]^a[i];
	int flag=0;
	for(int i=1;i<=n;i++)
	  for(int j=i+1;j<=n;j+=2){
	  	int t2=s[j]^s[i-1];
	  	int t1=s[n]^t2;
	  	if(i%2==1&&t1==b[1]&&t2==b[2]){flag=1;break;}
	  }
	if(flag){
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("1 ");
		printf("\n");
	}
	else printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i]; 
		if(m==1) subtask1();
		else if(C<=2) subtask2();
		else if(m==2) subtask3();
		else printf("No\n");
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
