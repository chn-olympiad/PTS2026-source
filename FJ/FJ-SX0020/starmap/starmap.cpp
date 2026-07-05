#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int C;
void init(int c, int t){
	C=c;
}
const int N=505;
int a[N],q[1<<22][3],D[100],E[100][10],jjx[N];
bitset<1<<28>bs;
bool G[501][501];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;++i)a[i]=0;
	for(int i=0;i<m;++i)a[u[i]]^=1,a[v[i]]^=1;
	if(C>=5&&C<=7){
		memset(G,0,sizeof(G));
		for(int i=0;i<m;++i)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
		if(n&1){
			int num=0;
			for(int i=1;i<=n;++i)num+=a[i];
			report(n*(n-1)/2-num/2);
			for(int i=1;i<=n;++i){
				if(!a[i]){
					for(int j=1;j<=n;++j){
						if(G[i][j]||j==i)continue;
						vector<int>s;
						s.push_back(i),s.push_back(j),s.push_back(n);
						invert(s);
						G[i][j]^=1,G[j][i]^=1;
						G[i][n]^=1,G[n][i]^=1;
						G[j][n]^=1,G[n][j]^=1;
					}
				}
			}
			num=0;
			for(int i=1;i<=n;++i)if(a[i])jjx[++num]=i;
			for(int i=1;i<=num;i+=2){
				if(G[jjx[i]][jjx[i+1]]){
					vector<int>s;
					int j=i+2;
					s.push_back(jjx[i]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
					invert(s);
					G[jjx[i]][jjx[j]]^=1,G[jjx[j]][jjx[i]]^=1;
					G[jjx[i]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[i]]^=1;
					G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
				}
				for(int j=i+2;j<=num;++j){
					if(!G[jjx[i]][jjx[j]]){
						vector<int>s;
						s.push_back(jjx[i]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
						invert(s);
						G[jjx[i]][jjx[j]]^=1,G[jjx[j]][jjx[i]]^=1;
						G[jjx[i]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[i]]^=1;
						G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
					}
				}
				for(int j=i+2;j<num;++j){
					if(!G[jjx[i+1]][jjx[j]]){
						vector<int>s;
						s.push_back(jjx[j+1]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
						invert(s);
						G[jjx[j+1]][jjx[j]]^=1,G[jjx[j]][jjx[j+1]]^=1;
						G[jjx[j+1]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[j+1]]^=1;
						G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
					}
				}
			}
		}
		else{
			int num=0;
			for(int i=1;i<=n;++i)num+=1-a[i];
			report(n*(n-1)/2-num/2);
			for(int i=1;i<=n;++i){
				if(a[i]){
					for(int j=1;j<=n;++j){
						if(G[i][j]||j==i)continue;
						vector<int>s;
						s.push_back(i),s.push_back(j),s.push_back(n);
						invert(s);
						G[i][j]^=1,G[j][i]^=1;
						G[i][n]^=1,G[n][i]^=1;
						G[j][n]^=1,G[n][j]^=1;
					}
				}
			}
			num=0;
			for(int i=1;i<=n;++i)if(!a[i])jjx[++num]=i;
			for(int i=1;i<=num;i+=2){
				if(G[jjx[i]][jjx[i+1]]){
					vector<int>s;
					int j=i+2;
					s.push_back(jjx[i]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
					invert(s);
					G[jjx[i]][jjx[j]]^=1,G[jjx[j]][jjx[i]]^=1;
					G[jjx[i]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[i]]^=1;
					G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
				}
				for(int j=i+2;j<=num;++j){
					if(!G[jjx[i]][jjx[j]]){
						vector<int>s;
						s.push_back(jjx[i]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
						invert(s);
						G[jjx[i]][jjx[j]]^=1,G[jjx[j]][jjx[i]]^=1;
						G[jjx[i]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[i]]^=1;
						G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
					}
				}
				for(int j=i+2;j<num;++j){
					if(!G[jjx[i+1]][jjx[j]]){
						vector<int>s;
						s.push_back(jjx[j+1]),s.push_back(jjx[j]),s.push_back(jjx[i+1]);
						invert(s);
						G[jjx[j+1]][jjx[j]]^=1,G[jjx[j]][jjx[j+1]]^=1;
						G[jjx[j+1]][jjx[i+1]]^=1,G[jjx[i+1]][jjx[j+1]]^=1;
						G[jjx[i+1]][jjx[j]]^=1,G[jjx[j]][jjx[i+1]]^=1;
					}
				}
			}
		}
		return;
	}
	int MAX;
	if(k&1){
		if(n&1){
			int num=0;
			for(int i=1;i<=n;++i)num+=a[i];
			MAX=n*(n-1)/2-num/2;
		}
		else{
			int num=0;
			for(int i=1;i<=n;++i)num+=1-a[i];
			MAX=n*(n-1)/2-num/2;
		}
	}
	else{
		MAX=n*(n-1)/2;
	}
	if(C<=2){
		bs.reset();
		int num=0;
		for(int S=0;S<(1<<n);++S){
			if(__builtin_popcount(S)==k){
				++num;
				D[num]=0;
				int now=0;
				for(int i=0;i<n;++i)if((S>>i)&1)E[num][++now]=i;
				for(int i=0;i<n;++i)if((S>>i)&1)for(int j=i+1;j<n;++j)if((S>>j)&1)D[num]^=(1<<(j*(j-1)/2+i));
			}
		}
		int S=0;
		for(int i=0;i<m;++i){
			--u[i],--v[i];
			S|=(1<<(v[i]*(v[i]-1)/2+u[i]));
		}
		int l=1,r=1;
		q[1][0]=S,q[1][1]=0;
		bs[S]=1;
		int ans=m,Z=S,jjx;
		while(l<=r){
			S=q[l][0];
			int dd=q[l][1];
			++l;
			if(dd<p){
				for(int i=1;i<=num;++i){
					int T=S^D[i];
					if(!bs[T]){
						bs[T]=1;
						if(r+1<(1<<21)){
							q[++r][0]=T;
							q[r][1]=dd+1;
							q[r][2]=l-1;
						}
						if(__builtin_popcount(T)>ans){
							ans=__builtin_popcount(T),Z=T,jjx=l-1;
							if(ans==MAX)break;
						}
					}
				}
			}
			if(ans==MAX)break;
		}
		report(ans);
		if(Z!=q[1][0]){
			++r;
			q[r][0]=Z,q[r][2]=jjx;
			Z=r;
		}
		else Z=1;
		vector<int>ve;
		while(Z!=1){
			int x=q[Z][0]^q[q[Z][2]][0];
			for(int i=1;i<=num;++i)if(D[i]==x){
				ve.push_back(i);
				break;
			}
			Z=q[Z][2];
		}
		int siz=ve.size();
		for(int i=siz-1;i>=0;--i){
			vector<int>s;
			for(int j=1;j<=k;++j)s.push_back(E[ve[i]][j]+1);
			invert(s);
		}
		return;
	}
	report(MAX);
}
