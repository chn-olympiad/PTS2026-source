#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=1e3+10;
int C;
void init(int c, int t) {
	C=c;
    return;
}
int c[maxn],w[maxn][maxn],wk[maxn][maxn];
void starmap(int n, int m, int k, int p, std::vector<int> u_,
    std::vector<int> v_) {
	int isk3=(k==3);
	k%=4;//cerr<<"k:"<<k<<endl;
	int allans=n*(n-1)/2;
	if(k==3){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) w[i][j]=0,wk[i][j]=0;
		for(int i=0;i<m;i++){
			int u=u_[i],v=v_[i];
			if(u>v) swap(u,v);
			w[u][v]=w[v][u]=1;
		}
		for(int i=1;i<=n;i++) c[i]=0;
		for(int i=2;i<=n;i++) c[i]^=w[1][i];
		
		for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(!w[i][j]){
			wk[i][j]^=1;
			c[i]^=1,c[j]^=1;
		}
		vector<int> nds;
		int y=0;
		for(int i=2;i<=n;i++) if(c[i]==0) y++,nds.push_back(i);
		for(int i=0;i+1<nds.size();i+=2){
			wk[nds[i]][nds[i+1]]^=1;
		}
		
		int ans=allans-(y&1)-(y/2);
		
		report(ans);
		if(isk3){
			for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(wk[i][j]){
				vector<int> tmp;
				tmp.push_back(1);tmp.push_back(i);tmp.push_back(j);
				invert(tmp);
			}
		}
		
	}else if(k==1){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) w[i][j]=0;
		for(int i=0;i<m;i++){
			int u=u_[i],v=v_[i];
			if(u>v) swap(u,v);
			w[u][v]=w[v][u]=1;
		}
		for(int i=1;i<=n;i++) c[i]=0;
		for(int i=2;i<=n;i++) c[i]^=w[1][i];
		int lu=0,lv=0;
		for(int i=2;i<=n;i++) for(int j=i+1;j<=n;j++) if(!w[i][j]){
			if(lu==0&&lv==0){lu=i,lv=j;}
			else{
				c[lu]^=1;c[lv]^=1;
				c[i]^=1;c[j]^=1;
				lu=0;lv=0;
			}
		}
		int y=0;
		for(int i=2;i<=n;i++) if(i!=lu&&i!=lv) y+=(c[i]==0);
		
		int ans=allans;
		if(!lu&&!lv){
			ans-=(y/4)*2+(y%4);
		}else{
			int d=c[lv]+c[lv];
			if(d==0){
				if(y==0){
					ans-=3;
				}else if(y==1){
					ans-=2;
				}else{
					ans-=1;y-=2;
					ans-=(y/4)*2+(y%4);
				}
			}else if(d==1){
				if(y<=1) ans-=2;
				else ans-=1,y--;
				ans-=(y/4)*2+(y%4);
			}else if(d==2){
				ans-=1;
				ans-=(y/4)*2+(y%4);
			}else assert(0);
		}
		
		report(ans);
	}else if(k==2){
		int ans=allans;
		report(ans);
	}else if(k==0){
		int ans=allans;
		ans-=((allans-m)&1);
		report(ans);
	}
	
    /*invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});*/
}
