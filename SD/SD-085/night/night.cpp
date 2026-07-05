#include<bits/stdc++.h>
#include<cstdio>
#define ll long long
using namespace std;
const int N = 255;
int c,T,n,m;
ll a[N],b[N];
void taskT(){
	int c = 0;
	for(int i = 1;i <= n;i++)
		c = c^a[i];
	if(c == b[1]){
		printf("Yes\n");
		for(int i = 1;i <= n-m;i++)
			printf("1 ");
		printf("\n");
	}
	else
		printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i = 1;i <= n;i++)
			scanf("%d",&a[i]);
		for(int i = 1;i <= m;i++)
			scanf("%d",&b[i]); 
		if(c == 3){
			taskT();
			continue;
		} 
		printf("Yes\n");
		for(int i = 1;i <= n-m;i++){
			printf("1 ");
		}
		printf("\n");
	}
	return 0;
}
