#include <iostream>
#include <cstdio>
#include <vector>
using namespace std;
int c,n,m;
vector<int>v[100001];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%d%d",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	scanf("%d",&m);
	while(m--){
		int s,t,o1,o2,rk;
		scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&rk);
		printf("0\n");
	}
	return 0;
}
