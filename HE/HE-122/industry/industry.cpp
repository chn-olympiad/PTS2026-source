#include<bits/stdc++.h>
using namespace std;
const int N=4010;
int c,n;
bool ok[N][N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		ok[x][y]=1;
		ok[y][x]=1;
	}
	int m;
	cin>>m;
	for(int i=1,a,b,c,d,e;i<=m;i++){
		cin>>a>>b>>c>>d>>e;
		if(ok[a][b])cout<<'1'<<'\n';
		else cout<<'0'<<'\n';
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
