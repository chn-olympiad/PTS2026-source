#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	int deg[100005];
	void init(int tc,int T){}
	void main(int n,int m,int k,int p,vector<int>u,vector<int>v){
		bool c[505][505];
		if(k%2==1){
			for(int i=1;i<=n;i++)deg[i]=0;
			for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)c[i][j]=0;
			for(int i=0;i<m;i++)deg[u[i]]++,deg[v[i]]++,c[u[i]][v[i]]=c[v[i]][u[i]]=1;
			int ans=0;
			for(int i=1;i<=n;i++)ans+=(n-1)-((deg[i]&1)==(n&1));
			report(ans>>1);
			if(k==3){
				int u,v,w,cnt=0;
				for(int i=1;i<=n;i++){
					v=0,w=0;
					int opt=(n-1)-((deg[i]&1)==(n&1));
					u=i;
					for(int j=1;j<=n;j++){
						if(j==i)continue;
						if(deg[i]==opt)break;
						if(!c[i][j]&&!v)v=j;
						else if(!c[i][j]){
							w=j;
							vector<int>op(0);
							op.push_back(u);
							op.push_back(v);
							op.push_back(w);
							cnt++;
							//for(auto e:op)cerr<<e<<' ';
							//cerr<<cnt<<'\n';
							invert(op);
							deg[u]+=2;
							c[u][v]=c[v][u]=c[u][w]=c[w][u]=1;
							c[v][w]^=1;
							c[w][v]^=1;
							if(c[v][w])deg[v]+=2,deg[w]+=2;
							v=0,w=0;
						}
					}
				}
			}
		}
		else{
			int ans=n*(n-1)/2;
			if((k&3)==2)report(ans);
			else report(ans-((ans&1)!=(m&1)));
		}
	}
}
void init(int tc,int T){
	Elaina::init(tc,T);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	return Elaina::main(n,m,k,p,u,v);
}
