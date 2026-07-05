#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

const int N=500;

bitset<N+5> mp[N+5];
int tid;

void init(int c,int t){
	tid=t;
    return;
}

int ln;
vector<int> cz[N*N+5];

void wrk(vector<int> vc){
	bitset<N+5> tmp;
	tmp.reset();
	++ln;
	cz[ln]=vc;
	for(int i=0;i<vc.size();++i){
		tmp[vc[i]]=1;
	}
	for(int i=0;i<vc.size();++i){
		mp[vc[i]]^=tmp;
		mp[vc[i]][vc[i]]=0;
	}
	return;
}

void output(int n){
	int ans=0;
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j){
			ans+=mp[i][j];
		}
	}
	report(ans);
	for(int i=1;i<=ln;++i){
		invert(cz[i]);
	}
	return;
}

namespace tt2{
	void lastwrk(int l,int r){
		int c0=0,c1=0;
		for(int i=l;i<=r;++i){
			for(int j=i+1;j<=r;++j){
				if(mp[i][j]==0){
					++c0;
				}
				else{
					++c1;
				}
			}
		}
		if(c0>c1){
			vector<int> vc={};
			for(int i=l;i<=r;++i){
				vc.push_back(i);
			}
			wrk(vc);
		}
		return;
	}

	void solve(int n,int k){
		for(int i=1;i<=n;++i){
			if(i==n-k+1){
				lastwrk(i,n);
				break;
			}
			vector<int> vc={};
			for(int j=i+1;j<=n;++j){
				if(mp[i][j]==0){
					vc.push_back(j);
				}
				if(vc.size()==k-1){
					vc.push_back(i);
					wrk(vc);
					vc.clear();
				}
			}
			if(vc.size()>(k-1)/2){
				for(int j=i+1;j<=n;++j){
					if(mp[i][j]==0){
						continue;
					}
					if(vc.size()!=k-1){
						vc.push_back(j);
					}
					if(vc.size()==k-1){
						vc.push_back(i);
						wrk(vc);
						break;
					}
				}
			}
		}
		while(1){
			int fg=0;
			for(int i=1;i<=n;++i){
				if(mp[i].count()<=n-3){
					fg=1;
					int p1=0,p2=0;
					for(int j=1;j<=n;++j){
						if(j==i){
							continue;
						}
						if(mp[i][j]==0){
							if(p1==0){
								p1=j;
							}
							else{
								p2=j;
							}
						}
					}
					wrk({i,p1,p2});
					break;
				}
			}
			if(fg==0){
				break;
			}
		}
		return;
	}
}

void rv(int x,int y){
	mp[x][y]=mp[x][y]^1;
	mp[y][x]=mp[y][x]^1;
	return;
}

void output2(int n,int ad){
	int ans=0;
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j){
			ans+=mp[i][j];
		}
	}
	report(ans+ad);
	return;
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	ln=0;
	for(int i=1;i<=n;++i){
		mp[i].reset();
	}
	for(int i=0;i<m;++i){
		mp[u[i]][v[i]]=1;
		mp[v[i]][u[i]]=1;
	}
	if(5<=tid && tid<=7){
		tt2::solve(n,k);
	}
	else if(k==3){
		tt2::solve(n,k);
	}
	else if(k==2){
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				if(mp[i][j]==0){
					wrk({i,j});
				}
			}
		}
	}
	else{
		while(1){
			int fg=0;
			for(int i=1;i<=n;++i){
				for(int j=1;j<=n;++j){
					for(int k=1;k<=n;++k){
						for(int l=1;l<=n;++l){
							if(i==j || i==k || i==l){
								continue;
							}
							if(j==k || j==l || k==l){
								continue;
							}
							if(mp[i][j]+mp[j][k]+mp[k][l]+mp[l][i]<=1){
								rv(i,j);
								rv(j,k);
								rv(k,l);
								rv(l,i);
							}
						}
					}
				}
			}
			if(fg==0){
				break;
			}
		}
		int ct=0,ad=0,ct3=0;
		int fg=0;
		for(int i=1;i<=n;++i){
			int e=(n-mp[i].count())-1;
			if(e&1){
				++ad;
			}
			if(e>=2){
				fg=2;
			}
		}
		report(n*(n-1)/2-ad-fg);
		return;
	}
	output(n);
    return;
}
//answer 12pts
