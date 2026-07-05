#include "perm.h"
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<queue>
#include<vector>

using namespace std;

int c,t;

const int N=105;
bool a[N][N],b[N][N];
int vis[N];
struct node{
	int v,id;
	bool operator <(const node &x ){
		if(x.v==v)return x.id>id;
		return x.v>v;
	}
};
node a1[N];

void init(int c1, int t1) {
	c=c1,t=t1;
    return;
}
std::vector<int> perm(int n) {
	
   	vector<int>g;
    
    if(c>=1&&c<=8){
    	for(int i=0;i<=n-1;i++){
    		for(int j=0;j<=n-1;j++){
    			a[i][j]=1;
    			b[i][j]=0;
			}
			vis[i]=-1;
		}
    	for(int i=0;i<=n-1;i++){
    		for(int j=i+1;j<=n-1;j++){
    			
    			int p=0;
				p=query(i,j);
				
//				cout<<i<<" "<<j<<" "<<p<<" qwq\n";
				
				for(int r=0;r<p;r++){
					for(int k=1;k<=i-1;k++){
						a[k][r]=0;
					}
					for(int k=j+1;k<=n-1;k++){
						a[k][r]=0;
					}
				}
				
				for(int k=i;k<=j;k++){
					a[k][p]=0;
				}
			}
		}
//		for(int i=0;i<=n-1;i++){
//			for(int j=0;j<=n-1;j++){
//				cout<<b[i][j]<<" ";
//			}
//			cout<<"\n";
//		}
//		cout<<"\n";
		for(int j=0;j<=n-1;j++){
			int sum=0;
			for(int i=0;i<=n-1;i++){
				if(a[i][j]==1)sum++;
			}
			a1[j].v=sum;
			a1[j].id=j;
		}
		sort(a1,a1+n);
		for(int j=0;j<=n-1;j++){
			for(int i=0;i<=n-1;i++){
//				cout<<j<<" "<<i<<" \n";
				if(a[i][a1[j].id]==1&&vis[i]==-1){
					vis[i]=a1[j].id;
//					cout<<j<<" "<<i<<" "<<vis[i]<<" qwq\n";
					break;
				}
			}
		}
		for(int i=0;i<=n-1;i++){
			g.push_back(vis[i]);
		}
		
	}
	
//	for(int i=0;i<g.size();i++){
//		cout<<g[i]<<" "; 
//	}
	
	return g;
    
//	query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
    
}

/*

2 1
9
7 5 8 6 0 4 1 2 3 

*/
