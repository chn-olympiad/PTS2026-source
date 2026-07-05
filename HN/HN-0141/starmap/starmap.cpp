#include "starmap.h"
using namespace std;
#include<bits/stdc++.h>
int C;
void init(int c, int t){
	C=c;
	return;
}
const int N=510;
int f[N][N],tot;
struct node{
	int x,y,z;
}ans[N*N];
bool operator<(node a,node b){
	if(a.z==b.z){
		return a.x<b.x;
	}
	else{
		return a.z>b.z;
	}
}
priority_queue<node>q;
bool ok[N*3];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(C>=5&&C<=7){
		tot=0;
		for(int i=1;i<=n;i++){
			ok[i]=ok[n+i]=ok[n*2+i]=false;
			for(int j=1;j<=n;j++){
				f[i][j]=0;
			}
		}
		int Ans=m;
		for(int i=0;i<m;i++){
			f[u[i]][v[i]]=f[v[i]][u[i]]=1;
		}
		while(!q.empty()) q.pop();
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(f[i][j]==0){
					q.push({i,j,0});
				}
			}
		}
		ok[0]=true;
		while(!q.empty()){
			if(tot==p) break;
			node t1=q.top();
			if(ok[t1.z]==false) break;
			q.pop();
			if(f[t1.x][t1.y]==1) continue;
			//cout<<t1.x<<" "<<t1.y<<endl;
			node t2={0,0,0};
			while(!q.empty()){
				t2=q.top();
				if(f[t2.x][t2.y]==1){
					q.pop();
					t2={0,0,0};
					continue;
				}
				else break;
			}
			//cout<<"t2  = "<<t2.x<<" "<<t2.y<<endl;
			if(t2.x!=t1.x||t1.y==t2.y){
				q.push({t1.x,t1.y,t1.z+1});
				continue;
			}
			q.pop();
			if(t1.x==t2.x){
				int z=t1.x;
				Ans+=2;
				int x=t2.y,y=t1.y;
				ans[++tot]={x,y,z};
				//cout<<x<<" "<<y<<" "<<z<<endl;
				if(f[x][y]==1){
					ok[t1.z+1]=true;
					Ans--;
					q.push({x,y,t1.z+1});
				}
				else{
					Ans++;
				}
				f[x][y]=f[y][x]=f[x][y]^1;
				f[x][z]=f[z][x]=f[x][z]^1;
				f[y][z]=f[z][y]=f[y][z]^1;
			}
		}
		report(Ans);
		for(int i=1;i<=tot;i++){
			invert({ans[i].x,ans[i].y,ans[i].z});
		}
	}
}