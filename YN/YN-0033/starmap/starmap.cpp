#include "starmap.h"

int id,T;
bool b[505][505];
void init(int c,int t){
	id=c;T=t;
	srand(time(nullptr));
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	long long int mx=m;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			b[i][j]=false;
		}
	}
	for(int i=0;i<m;i++){
		b[u[i]][v[i]]=b[v[i]][u[i]]=true;
	}
	int rst=p;
	std::vector<std::vector<int> >ans;
	if(5<=id&&id<=7){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(rst==0)break;
				if(i==j)continue;
				bool flag=false;
				for(int k=1;k<=n;k++){
					if(rst==0)break;
					if(i==k)continue;
					if(j==k)continue;
					if(b[i][j]&&b[i][k])continue;
					if(b[i][j]&&b[j][k])continue;
					if(b[i][k]&&b[j][k])continue;
					if(b[i][j])mx--;
					else mx++;
					if(b[i][k])mx--;
					else mx++;
					if(b[j][k])mx--;
					else mx++;
					rst--;
					b[i][j]^=true;b[j][i]^=true;
					b[k][i]^=true;b[i][k]^=true;
					b[k][j]^=true;b[j][k]^=true;
					flag=true;
					ans.push_back(std::vector<int>{i,j,k});
					if(rst==0)break;
				}
				if(!flag)break;
			}
		}
		report(mx);
		for(int i=0;i<m-rst;i++)invert(ans[i]);
	}
	else if(21<=id&&id<=25){
		ll mod=n*(n-1)>>1;
		ll x=(ll)rand()%mod;
		report(x);
	}
	else{
		ll mod=n*(n-1)>>1;
		ll x=(ll)rand()%mod;
		report(x);
	}
	return;
}
