#include "starmap.h"
#include<bits/stdc++.h>
#define fr(i,a,b) for(int i=a;i<=b;i++)
#define vi vector<int>
#define ve vector
#define umap unordered_map
using namespace std;
int tid;
void init(int c,int t){tid=c;return;}
void starmap(int n,int m,int k,int p,vi u,vi v){
	ve<vi>e;e.clear();e.resize(n);
	ve<vi>E;E.clear();E.resize(n);
	vi s;s.clear();s.resize(n);
	set<int>S;int cnt=0;
	fr(i,0,n-1)e[i].resize(n);
	fr(i,0,n-1)E[i].resize(n);
	fr(i,0,n-1)e[i][i]=1;
	fr(i,0,n-1)fr(j,0,i-1)E[i][j]=E[j][i]=cnt++;
	fr(i,0,m-1)e[u[i]-1][v[i]-1]=1;
	fr(i,0,m-1)e[v[i]-1][u[i]-1]=1;
	fr(i,0,m-1)s[u[i]-1]++;
	fr(i,0,m-1)s[v[i]-1]++;
	if(k==2){
		report(n*(n-1)/2);
		fr(i,0,n-1)fr(j,0,i-1)if(!e[i][j])
			invert({j+1,i+1});
		return;
	}
	if(k==3){
		int mx=0;
		fr(i,0,n-1)if((n-s[i]-1)%2)mx++;
		mx=n*(n-1)/2-mx/2;
		report(mx);
		fr(i,0,n-1)fr(j,0,n-1){
			if(e[i][j])continue;
			int u=(n-s[i]-1)%2;
			int v=(n-s[i]-1)%2;
			if(u&&v)continue;
			if(!u){
				fr(k,j+1,n-1)if(!e[i][k]){
					invert({i+1,j+1,k+1});
					e[i][j]^=1,e[j][i]^=1;
					e[i][k]^=1,e[k][i]^=1;
					e[k][j]^=1,e[j][k]^=1;
					break;
				}
			}else{
				fr(k,j+1,n-1)if(!e[j][k]){
					invert({i+1,j+1,k+1});
					e[i][j]^=1,e[j][i]^=1;
					e[i][k]^=1,e[k][i]^=1;
					e[k][j]^=1,e[j][k]^=1;
					break;
				}
			}
		}
		S.clear();
		fr(i,0,n-1)s[i]=0;
		fr(i,0,n-1)fr(j,0,i-1){
			if(e[i][j])continue;
			s[i]++,s[j]++;
		}
		fr(i,0,n-1)if(s[i]>1)S.insert(i);
		while(!S.empty()){
			int u=(*S.begin());
			S.erase(u);int p,q;
			if(s[u]<2)continue;
			fr(i,0,n-1)if(!e[i][u])q=p,p=i;
			s[u]-=2,s[p]--,s[q]--;
			if(!e[p][q])s[p]--,s[q]--;
			else s[p]++,s[q]++;
			invert({u+1,p+1,q+1});
			e[u][p]^=1,e[p][u]^=1;
			e[u][q]^=1,e[q][u]^=1;
			e[q][p]^=1,e[p][q]^=1;
			if(s[u]>1)S.insert(u);
		}
		return;
	}
	if(n<=8){
		vi p;p.clear();
		fr(i,0,(1<<n)-1){
			int s=0;
			fr(j,0,n-1)s+=i>>j&1;
			if(s==k)p.push_back(i);
		}umap<int,int>pre;pre.clear();
		umap<int,bool>vis;vis.clear();
		int P=0,Mx=0,id=0;
		fr(i,0,n-1)fr(j,0,i-1)P|=e[i][j]<<E[i][j];
		vi d;d.clear();d.push_back(P);
		vi D;D.clear();D.push_back(-1);
		vis[P]=1,pre[P]=0;
		fr(i,0,d.size()-1){
			int now=d[i],s=0;
			fr(u,0,n-1)fr(v,0,u-1)
				s+=((now>>E[u][v])&1);
			if(Mx<s)Mx=s,id=i;
			for(int t:p){
				int P=now;
				fr(u,0,n-1)if(t>>u&1)
					fr(v,0,u-1)if(t>>v&1)
						P^=1<<E[u][v];
				if(vis[P])continue;
				vis[P]=1,pre[P]=t;
				d.push_back(P);
				D.push_back(i);
			}
		}
		vi st;st.clear();
		report(Mx);
		for(int i=id;i;i=D[i])
			st.push_back(i);
		while(!st.empty()){
			int P=pre[d[st.back()]];
			st.pop_back();
			vi res;res.clear();
			fr(u,0,n-1)if(P>>u&1)
				res.push_back(u+1);
			invert(res);
		}return;
	}
	if(n<=18){
		vi p;p.clear();
		vi d;d.clear();
		fr(i,0,(1<<n)-1){
			int s=0;
			fr(j,0,n-1)s+=i>>j&1;
			if(s==k)p.push_back(i);
		}
		while(1){
			bool flag=0;
			for(int t:p){
				int s=0,S=0;
				fr(u,0,n-1)if(t>>u&1)
					fr(v,0,u-1)if(t>>v&1){
						if(e[u][v])s++;
						else S++;
					}
				if(s>=S)continue;
				d.push_back(t),flag=1;
				fr(u,0,n-1)if(t>>u&1)
					fr(v,0,u-1)if(t>>v&1)
						e[u][v]^=1,e[v][u]^=1;
			}if(!flag)break;
		}
		int Mx=0;
		fr(u,0,n-1)fr(v,0,u-1)
			Mx+=e[u][v];
		report(Mx);
		while(!d.empty()){
			vi res;res.clear();
			fr(u,0,n-1)if(d.back()>>u&1)
				res.push_back(u+1);
			invert(res);d.pop_back();
		}return;
	}
}
