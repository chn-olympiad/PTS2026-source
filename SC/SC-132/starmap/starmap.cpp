#include "starmap.h"
using namespace std;
const int MAXN=500+5;
int ID,T,a[MAXN][MAXN];
void init(int c,int t){
	ID=c;
	T=t;
}
vector<int>ru;
void starmap(int n,int m,int K,int p,vector<int> U,vector<int> V){
	if(5<=ID&&ID<=7){
		int re=0,cnt=0;
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)a[i][j]=0;
		for(int i=0;i<U.size();i++)a[U[i]][V[i]]=a[V[i]][U[i]]=1;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(j==i)continue;
				for(int k=1;k<=n;k++){
					if(k==i||k==j)continue;
					if(!a[i][j]&&!a[j][k]&&!a[k][i]){
						re+=3;
						cnt++;
						a[i][j]=a[j][i]=a[j][k]=a[k][j]=a[k][i]=a[i][k]=1;
						ru.clear();
						ru.push_back(i);
						ru.push_back(j);
						ru.push_back(k);
						invert(ru);
					}
					if(cnt==p)break;
				}
				if(cnt==p)break;
			}
			if(cnt==p)break;
		}
		if(cnt<p){
			for(int i=1;i<=n;i++){
				for(int j=1;j<=n;j++){
					if(j==i)continue;
					for(int k=1;k<=n;k++){
						if(k==i||k==j)continue;
						if(a[i][j]+a[j][k]+a[k][i]==1){
							re++;
							cnt++;
							a[i][j]^=1,a[j][i]^=1,a[j][k]^=1,a[k][j]^=1,a[k][i]^=1,a[i][k]^=1;
							ru.clear();
							ru.push_back(i);
							ru.push_back(j);
							ru.push_back(k);
							invert(ru);
						}
						if(cnt==p)break;
					}
					if(cnt==p)break;
				}
				if(cnt==p)break;
			}
		}
		report(re);
		return;
	}
}