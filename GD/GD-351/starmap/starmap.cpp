#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
using ll=long long;
int const maxn=500;
int C,T; 
void init(int c,int t){
	C=c,T=t;
}
int n,m,k,p;
int to[maxn+1][maxn+1];
bitset<18*18+1>f[501];
int fr[501];
int c[maxn+1];
vector<bitset<18*18+1>>vt;
vector<int>gp;
void starmap(int N,int M,int K,int P,vector<int>U,vector<int>V){
	n=N,m=M,k=K,p=P;
	if(C>7){
		report(m*(m-1)/2);
		return;
	}
//	cout<<n<<" "<<m<<" "<<k<<" "<<p<<"\n";
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			to[i][j]=0;
		}
	}
	for(int i=0;i<m;i++){
		int u=U[i],v=V[i];
		to[u][v]=to[v][u]=1;
	}
	if(k==3){
		struct node{
			int a,b,c;
		};
		deque<node>qu;
		vector<node>ans;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				for(int k=j+1;k<=n;k++){
					int tot=to[i][j]+to[j][k]+to[i][k];
					if(tot==0){
						qu.push_front({i,j,k});
						continue;
					}
					if(tot==1){
						qu.push_back({i,j,k});
						continue;
					}
				}
			}
		}
		while(!qu.empty()&&ans.size()<p){
			auto [a,b,c]=qu.front();
			qu.pop_front();
			int tot=to[a][b]+to[b][c]+to[c][a];
			if(tot>=2){
				continue;
			}
			to[a][b]^=1;
			to[b][a]^=1;
			to[b][c]^=1;
			to[c][b]^=1;
			to[a][c]^=1;
			to[c][a]^=1;
			int i=0,j=0;
			if(to[a][b]==0){
				i=a,j=b;
			}
			if(to[b][c]==0){
				i=b,j=c;
			}
			if(to[a][c]==0){
				i=a,j=c;
			}
			if(i!=0){
				for(int k=1;k<=n;k++){
					if(k==i||k==j){
						continue;
					}
					int tot=to[i][j]+to[j][k]+to[i][k];
					if(tot==0){
						qu.push_front({i,j,k});
						continue;
					}
					if(tot==1){
						qu.push_back({i,j,k});
						continue;
					}
				}
			}
			ans.push_back({a,b,c});
		}
		int tot=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				tot+=to[i][j];
			}
		}
//		cout<<tot<<"===\n";
		report(tot);
		for(auto [a,b,c]:ans){
			invert(vector<int>{a,b,c});
		}
		return;
	}
	vt.clear();
	gp.clear();
	for(int i=0;i<=p;i++){
		f[i].reset();
		fr[i]=0;
	}
	int w=1<<n;
	for(int t=0;t<w;t++){
		int tot=0;
		for(int i=1;i<=n;i++){
			if((t>>(i-1))&1){
				tot++;
			}
		}
		if(tot!=k){
			continue;
		}
		for(int i=1;i<=n;i++){
			c[i]=((t>>(i-1))&1);
		}
		bitset<18*18+1>pt;
		for(int i=1;i<=n;i++){
			if(!c[i]){
				continue;
			}
			for(int j=i+1;j<=n;j++){
				if(!c[j]){
					continue;
				}
				pt[(i-1)*n+j]=1;
			}
		}
		vt.push_back(pt);
		gp.push_back(t);
	}
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			f[0][(i-1)*n+j]=to[i][j];
		}
	}
//	cout<<vt.size()<<"==\n";
	for(int pp=1;pp<=p;pp++){
		bitset<18*18+1>ff;
		for(int i=0;i<vt.size();i++){
			ff=vt[i]^f[pp-1];
			if(ff.count()>f[pp].count()){
				f[pp]=ff;
				fr[pp]=gp[i];
			}
		}
	}
	int maxx=0;
	int ans=-1;
	for(int i=0;i<=p;i++){
		if(f[i].count()>maxx){
			maxx=f[i].count();
			ans=i;
		}
//		cout<<f[i].count()<<"\n";
	}
//	cout<<maxx<<"==\n";
	report(maxx);
	for(int i=1;i<ans;i++){
		vector<int>s;
		for(int j=1;j<=n;j++){
			if((fr[i]>>(j-1))&1){
				s.push_back(j);
			}
		}
//		for(auto g:s){
//			cout<<g<<" ";
//		}
//		cout<<"\n";
		invert(s);
	}
}
