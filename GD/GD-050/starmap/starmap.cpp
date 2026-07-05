#include "starmap.h"
#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long
#define uLL unsigned LL

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

using namespace std;

void init(int c,int t){
    return;
}

const int N=505;

bool bz[N][N];
void split(int x,int y){
	bz[x][y]^=1;
	bz[y][x]^=1;
	return;
}
set<int>lk[N];
int Ans;

int n,k;

void change(int a,int b,int c,int d){
	split(a,b);split(b,c);
	split(c,d);split(d,a);
	return;
}
VI tmp;
void put(int a,int b,int c,int d){
	change(a,b,c,d);
	tmp.resize(2);
	fr(j,1,n){
		if(j==a||j==b||j==c||j==d)continue;
		if(tmp.size()==k)break;
		tmp.pub(j);
	}
	tmp[0]=a;tmp[1]=b;invert(tmp);
	tmp[0]=b;tmp[1]=c;invert(tmp);
	tmp[0]=c;tmp[1]=d;invert(tmp);
	tmp[0]=d;tmp[1]=a;invert(tmp);
	return;
}
void Solve(void f(int a,int b,int c,int d)){
	bool pd=1;VI stk;
	while(pd){
		pd=0;
		fr(i,1,n){
			stk.resize(0);
			fr(j,1,n){
				if(i==j)continue;
				if(!bz[i][j]){
					stk.pub(j);
				}
			}
			while(stk.size()>3){
				pd=1;
				int a=stk.back();stk.pob();
				int b=stk.back();stk.pob();
				int c=stk.back();stk.pob();
				int d=stk.back();stk.pob();
				f(i,b,a,c);
				f(i,a,c,d);
			}
		}
		pd=0;
		int x=0;
		fr(i,1,n){
			stk.resize(0);
			fr(j,1,n){
				if(i==j)continue;
				if(!bz[i][j]){
					stk.pub(j);
				}
			}
			if(stk.size()<2)continue;
			if(x!=0){
				int a=stk[0],b=stk[1];
				stk.resize(0);
				fr(j,1,n){
					if(x==j)continue;
					if(!bz[x][j]){
						stk.pub(j);
					}
				}
				int c=stk[0],d=stk[1];
				if(b==x)swap(a,b);
				if(d==i)swap(c,d);
				if(a==x||c==i){
					f(i,x,d,b);
				}
				else{
					if(a==d)swap(c,d);
					if(b==d)swap(a,c),swap(b,d);
					if(b==c)swap(a,b);
					if(a==c&&b==d){
						f(x,a,b,i);
					}
					else if(a==c){
						f(i,a,b,d);
						f(a,x,b,d);
					}
					else{
						f(x,c,a,d);
						f(i,a,c,b);
					}
				}
			}
			else x=i;
		}
	}
	return;
}

void starmap(int nn,int m,int kk,int p,VI u,VI v){
	n=nn;k=kk;
	
	fr(i,1,n)fr(j,1,n){
		bz[i][j]=0;
	}
	fr(i,0,m-1){
		bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
	}
	if(k==2){
		report(n*(n-1)/2);
		fr(i,1,n)fr(j,i+1,n){
			if(!bz[i][j]){
				invert(VI({i,j}));
			}
		}
	}
	else if(k==3){
		fr(i,1,n){
			lk[i].clear();
			fr(j,1,n)if(i!=j)lk[i].insert(j);
		}
		fr(i,0,m-1){
			lk[u[i]].erase(v[i]);
			lk[v[i]].erase(u[i]);
		}
		bool pd=1;
		while(pd){
			pd=0;
			fr(i,1,n){
				while(lk[i].size()>=2){
					pd=1;
					int j=*lk[i].begin();
					lk[i].erase(j);lk[j].erase(i);
					bz[i][j]=bz[j][i]=1;
					int k=*lk[i].begin();
					lk[i].erase(k);lk[k].erase(i);
					bz[i][k]=bz[k][i]=1;
					if(bz[j][k]){
						lk[j].insert(k);lk[k].insert(j);
						bz[j][k]=bz[k][j]=0;
					}
					else{
						lk[j].erase(k);lk[k].erase(j);
						bz[j][k]=bz[k][j]=1;
					}
				}
			}
		}
		Ans=0;
		fr(i,1,n)fr(j,i+1,n){
			if(bz[i][j])Ans++;
		}
		report(Ans);
		fr(i,1,n)fr(j,1,n){
			bz[i][j]=0;
		}
		fr(i,0,m-1){
			bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
		}
		fr(i,1,n){
			lk[i].clear();
			fr(j,1,n)if(i!=j)lk[i].insert(j);
		}
		fr(i,0,m-1){
			lk[u[i]].erase(v[i]);
			lk[v[i]].erase(u[i]);
		}
		pd=1;
		while(pd){
			pd=0;
			fr(i,1,n){
				while(lk[i].size()>=2){
					pd=1;
					int j=*lk[i].begin();
					lk[i].erase(j);lk[j].erase(i);
					bz[i][j]=bz[j][i]=1;
					int k=*lk[i].begin();
					invert(VI({i,j,k}));
					lk[i].erase(k);lk[k].erase(i);
					bz[i][k]=bz[k][i]=1;
					if(bz[j][k]){
						lk[j].insert(k);lk[k].insert(j);
						bz[j][k]=bz[k][j]=0;
					}
					else{
						lk[j].erase(k);lk[k].erase(j);
						bz[j][k]=bz[k][j]=1;
					}
				}
			}
		}
	}
	else{
		Solve(change);
		Ans=0;
		fr(i,1,n)fr(j,i+1,n){
			if(bz[i][j])Ans++;
		}
		report(Ans);
		fr(i,1,n)fr(j,1,n){
			bz[i][j]=0;
		}
		fr(i,0,m-1){
			bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
		}
		Solve(put);
	}
	
	return;
}
