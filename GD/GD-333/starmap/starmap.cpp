#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define vi vector<int>
#define pii pair<int,int>
#define fi first
#define se second
#define vpi vector<pii>
int cid,tt;
void init(int c,int t){
	cid=c;tt=t;
}
vpi edg;
int es;
int vis;
int bs[30],mx=28,nv;
int tr[30];
vi vec[30];
int pos[30];
int nn;
void dfs(int x,int ct,int k){
	if(ct==k){
		int u=0;
		for(int i=0;i<es;i++){
			if((vis&(1<<(edg[i].fi-1)))&&(vis&(1<<(edg[i].se-1)))){
				u|=(1<<i);
			}
		}
		int v=(1<<nv);
		for(int i=mx-1;i>=0;i--){
			if(u&(1<<i)){
				if(bs[i]!=0){
					u^=bs[i];
					v^=tr[i];
				}else{
					bs[i]=u;
					tr[i]=v;
					nv++;
					for(int j=1;j<=nn;j++){
						if(vis&(1<<(j-1)))vec[nv-1].push_back(j);
					}
					pos[nv-1]=i;
//					cout<<nv-1<<"::\n";
//					for(auto x:vec[nv-1]){
//						cout<<x<<" ";
//					}
//					cout<<"::";
//					cout<<bs[i]<<","<<tr[i]<<"\n";
					break;
				}
			}
		}
		return;
	}
	if(nn-x+1+ct>k)dfs(x+1,ct,k);
	vis|=(1<<(x-1));
	dfs(x+1,ct+1,k);
	vis^=(1<<(x-1));
	return;
}
int ct(int x){
	int res=0;
	while(x){
		if(x&1)++res;
		x>>=1;
	}
	return res;
}
void starmap(int n,int m,int k,int p,vi u,vi v){
//	freopen("writ2.txt","w",stdout);
	nn=n;
	vpi ed;
	for(int i=0;i<m;i++){
		if(u[i]>v[i])swap(u[i],v[i]);
		ed.push_back({u[i],v[i]});
	}
	sort(ed.begin(),ed.end());
	int nw=0,st=0;
	edg.clear();
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			edg.push_back({i,j});
			if(i==ed[nw].fi&&j==ed[nw].se){
				st|=(1<<(edg.size()-1));
				nw++;
			}
		}
	}
	es=edg.size();
	vis=0;
	memset(bs,0,sizeof(bs));
	memset(tr,0,sizeof(tr));
	for(int i=0;i<=mx;i++)vec[i].clear();
	nv=0;
	dfs(1,0,k);
//	cout<<"st::"<<st<<"\n";
	int y=0,rs=ct(st);
	for(int s=1;s<(1<<nv);s++){
		int x=0,z=0; 
		for(int i=nv-1;i>=0;i--){
			if(s&(1<<i)){
				x^=bs[pos[i]];
				z^=tr[pos[i]];
			}
		}
		int r=ct(x^st);
		if(r>rs){
			rs=r;
			y=z;
		}
	}
//	int y=0;
//	for(int i=0;i<mx;i++){
//		if(ct(st)<ct(st^bs[i])){
//			st^=bs[i];y^=tr[i];
//		}
//	}
//	cout<<"calc end!\n";
//	cout<<st<<"::"<<y<<"\n";
	report(rs);
	for(int i=mx-1;i>=0;i--){
		if(y&(1<<i)){
			invert(vec[i]);
//			cout<<"use invert "<<i<<"\n";
		}
	}
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
