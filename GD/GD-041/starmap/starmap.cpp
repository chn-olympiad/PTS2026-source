#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int C,mx;bool bl[N][N];
struct CZ{
	int x,y,z;
};vector<CZ>ans;
void cao(int x,int y,int z){
	ans.push_back({x,y,z});
	mx-=bl[x][y]+bl[y][z]+bl[x][z];
	bl[x][y]^=1,bl[y][z]^=1,bl[x][z]^=1;
	mx+=bl[x][y]+bl[y][z]+bl[x][z];
}
void init(int c,int t){C=c;return;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(C>=5&&C<=7){
		mx=m,ans.clear();
		memset(bl,0,sizeof bl);
		for(int i=0;i<m;i++)
			bl[u[i]][v[i]]=1;
		for(int i=1;i<n;i++){
			vector<int>P;
			for(int j=i+1;j<=n;j++)
				if(!bl[i][j])
					P.push_back(j);
			sort(P.begin(),P.end());
			for(int j=0;j+2<=int(P.size());j+=2)
				cao(i,P[j],P[j+1]);
			if((int(P.size())&1)&&P[P.size()-1]!=n)
				cao(i,P[P.size()-1],n);
		}
		vector<int>P;
		for(int j=1;j<n;j++)
			if(!bl[j][n])
				P.push_back(j);
		sort(P.begin(),P.end());
		for(int j=0;j+2<=int(P.size());j+=2)
			cao(P[j],P[j+1],n);
		report(mx);
		for(CZ x:ans)
			invert(vector<int>{x.x,x.y,x.z});
	}
}
