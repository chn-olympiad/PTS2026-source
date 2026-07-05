//starmap 8 6 1024
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N=505;

int top,k,cnt,smx,Cnt;
int a[N][N],st[N],in[N];
int ans[N*N][N];
priority_queue<pair<int,int>> q;

void init(int c, int t){
	return;
}

inline bool ck(int x){
	if(top>=k-1){
		cnt++;
		ans[cnt][k]=x;
		while(top){
			int y=st[top--];
			ans[cnt][top+1]=y;
			a[x][y]^=1;
			a[y][x]^=1;
		}
		for(int i=1;i<k;++i){
			for(int j=i+1;j<k;++j){
				a[ans[cnt][i]][ans[cnt][j]]^=1;
				a[ans[cnt][j]][ans[cnt][i]]^=1;
			}
		}
		return 1;
	}
	return 0;
}

void starmap(int n, int m, int K, int p, std::vector<int> u,std::vector<int> v){
	k=K;
	cnt=0;smx=-1;
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j){
			a[i][j]=0;
		}
	}
	for(int i=0;i<m;++i){
		a[u[i]][v[i]]=1;
		a[v[i]][u[i]]=1;
	}
	for(int i=1;i<=n;++i){
		in[i]=0; 
		for(int j=1;j<=n;++j){
			if(!a[i][j]) in[i]++;
		}
	}
	if(k<=3){
		for(int i=1;i<=n;++i){
			top=0;
			for(int j=1;j<=n;++j){
				if(i==j) continue;
				if(!a[i][j]){
					st[++top]=j;
					ck(i);
				}
			}
		}
		int s=0;
		for(int i=1;i<=n;++i){
			for(int j=1;j<i;++j){
				s+=(a[i][j]);
			}
		}
		report(s);
		vector<int> now(k);
		for(int i=1;i<=cnt;++i){
			now.clear();
			for(int j=1;j<=k;++j){
				now.push_back(ans[i][j]);
			}
			invert(now);
		}
	}else{
		int s=m;
		while(!q.empty()) q.pop();
		for(int i=1;i<=n;++i) q.push({in[i],i});
		int T=p;
		cnt=0;
		while(T--){
			cnt++;
			for(int i=1;i<=k;++i){
				st[i]=q.top().second;
				q.pop();
			}
			for(int i=1;i<=k;++i){
				ans[cnt][i]=st[i];
				for(int j=1;j<i;++j){
					if(!a[st[i]][st[j]]){
						a[st[i]][st[j]]=1;
						a[st[j]][st[i]]=1;
						in[st[i]]--,in[st[j]]--;
						s++;
					}else{
						a[st[i]][st[j]]=0;
						a[st[j]][st[i]]=0;
						in[st[i]]++,in[st[j]]++;
						s--;
					}
				}
			}
			for(int i=1;i<=k;++i) q.push({in[st[i]],st[i]});
			if(s>smx){
				smx=s;
				Cnt=cnt;
			}
		}	
		report(smx);
		vector<int> now(k);
		for(int i=1;i<=Cnt;++i){
			now.clear();
			for(int j=1;j<=k;++j){
				now.push_back(ans[i][j]);
			}
			invert(now);
		}
	}
	return;
}