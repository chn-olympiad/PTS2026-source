#include "starmap.h"
#include<bits/stdc++.h>

namespace work{
	const int N=505;
	int n,m,dg[N],k,p,cn;
	bool e[N][N],ex[N],pp[N];
	std::vector<int> pt;
	std::vector<int> wk;
	void rev(){
		for(int i=0;i<k;i++)
			for(int j=i+1;j<k;j++)
				e[std::min(wk[i],wk[j])][std::max(wk[i],wk[j])]^=1;
	}
	void work(std::vector<int> p){
		int l=p.size();
		for(int i=0;i<l;i++)ex[p[i]]=1;
		// for(int i=0;i<l;i++)std::cerr<<p[i]<<" ";std::cerr<<"\n";
		int x=1;
		for(int i=0;i<k-2;i++){
			while(ex[x])x++;
			wk[i]=x;ex[x]=1;
		}for(int i=0;i<l;i++){
			wk[k-2]=p[i],wk[k-1]=p[(i+1)%l];
			// for(int j=0;j<k;j++)std::cerr<<wk[j]<<" ";std::cerr<<"\n";
			invert(wk);
		}for(int i=0;i<l;i++){
			if(p[i]<p[(i+1)%l])e[p[i]][p[(i+1)%l]]^=1;
			else e[p[(i+1)%l]][p[i]]^=1;
			//std::cerr<<std::min(p[i],p[(i+1)%l])<<" "<<std::max(p[i],p[(i+1)%l])<<"\n";
		}for(int i=1;i<=n;i++)ex[i]=0;
	}
	void ch(int s,int &x,int y){
		if(!x){x=y;return;}
		else{bool ex=1;
			for(int j=s+1;j<=n;j++)
				if(j!=s&&j!=x&&j!=y){
					work({s,x,j,y});
					break;
				}
			x=0;return;
		}
	}
	void rtt3(int s,int &x,int y){
		if(!x){x=y;return;}
		else{
			//std::cout<<s<<" "<<x<<" "<<y<<"\n";
			wk={s,x,y};
			invert(wk);rev();x=0;
		}
	}
	void init(){
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++)e[i][j]=0;
			dg[i]=ex[i]=pp[i]=0;
		}pt.clear();wk.clear();
	}
	void solve(){
		int ans=n*(n-1)/2;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!e[i][j])dg[i]++,dg[j]++;
		for(int i=1;i<=n;i++)
			if(dg[i]&1)pt.push_back(i);
		if(k&1)ans-=pt.size()/2;
		if((k*(k-1)/2)%2==0&&
			(m&1)!=(ans&1))ans--;
		report(ans);int le=pt.size();
		wk.resize(k);
		if(k==2){
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++){
					if(!e[i][j])
						wk={i,j},invert(wk);
				}
			return;
		}
		if(k%2==0){assert(le%2==0);
			for(int i=0;i<le;i+=2){
				for(int j=i;j<i+2;j++)ex[pt[j]]=1;
				int x=1;
				for(int j=0;j<k-1;j++){
					while(ex[x])x++;
					wk[j]=x,ex[x]=1;
				}wk[k-1]=pt[i];
				rev();invert(wk);
				wk[k-1]=pt[i+1];
				rev();invert(wk);
				for(int j=1;j<=n;j++)ex[j]=0;
				dg[pt[i]]=dg[pt[i+1]]=0;
			}
		}if(k==3){
			for(int i=1;i<=n;i++){
				int pr=0;
				for(int j=i+1;j<=n;j++){
					if((dg[i]&1)&&(dg[j]&1)
						&&(!pp[i])&&(!pp[j])){
							if(e[i][j])rtt3(i,pr,j);
							pp[i]=1,pp[j]=1;
						}
					else if(!e[i][j])rtt3(i,pr,j);
				}
			}
		}else{
			for(int i=1;i<=n-3;i++){
				int pr=0;
				for(int j=i+1;j<=n;j++){
					if((dg[i]&1)&&(dg[j]&1)
						&&(!pp[i])&&(!pp[j])){
							if(e[i][j])ch(i,pr,j);
							pp[i]=1,pp[j]=1;
						}
					else if(!e[i][j])ch(i,pr,j);
				}assert(pr==0);
			}
			// for(int i=1;i<=n;i++){
			// 	for(int j=1;j<=n;j++)std::cerr<<e[i][j];
			// 	std::cerr<<"\n";
			// }
			if((!e[n-2][n-1])&&(!e[n-2][n])&&(!e[n-1][n])){
				for(int j=2;j>=0;j--)
					for(int k=1;k<=n-3;k++)
						if(!e[k][j]){
							std::vector<int> ppp={k};
							for(int l=j;l;l=(l+1)%3)
								ppp.push_back(n-l);
							work(ppp);return;
						}
				for(int i=0;i<k-2;i++)wk[i]=i+1;
				wk[k-2]=n-2,wk[k-2]=n-1;invert(wk);
				wk[k-2]=n-2,wk[k-2]=n;invert(wk);
				int pr=0;
				for(int i=1;i<=k-2;i+=2)work({n-1,i,n,i+1});
			}
		}
	}
}

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	work::init();work::m=m;
    work::n=n,work::k=k,work::p=p;
	for(int i=0;i<m;i++)
		work::e[std::min(u[i],v[i])][std::max(u[i],v[i])]^=1;
	work::solve();
}
