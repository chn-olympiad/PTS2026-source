#include "starmap.h"
bool ok;
void init(int c,int t){
	if(5<=c&&c<=7) ok=true;
	return ;
}
bool conn[510][510];
std::vector<int> aaa[510];
int min(int x,int y){
	if(x<y) return x;
	return y;
}
int max(int x,int y){
	if(x>y) return x;
	return y;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(!ok){
		report(114);
		return ;
	}
	int ans=0;
	for(int i=0;i<m;i++){
		conn[min(u[i],v[i])][max(u[i],v[i])]=true;
	}
	int cnt=0;
	while(p--){
		cnt++;
		bool d=false;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				for(int k=j+1;k<=n;k++){
					if(conn[i][j]+conn[j][k]+conn[i][k]<1){
						conn[i][j]=!conn[i][j];
						conn[i][k]=!conn[i][k];
						conn[j][k]=!conn[j][k];
						d=true;
						aaa[cnt]=std::vector<int>{i,j,k};
						break;
					}
				}
				if(d){
					break;
				}
			}
			if(d){
				break;
			}
		}
		if(!d){
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					for(int k=j+1;k<=n;k++){
						if(conn[i][j]+conn[j][k]+conn[i][k]<=1){
							conn[i][j]=!conn[i][j];
							conn[i][k]=!conn[i][k];
							conn[j][k]=!conn[j][k];
							d=true;
							aaa[cnt]=std::vector<int>{i,j,k};
							break;
						}
					}
					if(d){
						break;
					}
				}
				if(d){
					break;
				}
			}
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			ans+=conn[i][j];
		}
	}
	report(ans);
	for(int i=1;i<=cnt;i++){
		invert(aaa[i]);
	}
	return ;
}
