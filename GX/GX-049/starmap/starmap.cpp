#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int b[505][505],op,ans;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	vector<int> s;
	vector<vector<int> >ss;
	ss.clear();
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)b[i][j]=0;
	for(int i=0;i<m;i++)b[u[i]][v[i]]=1,b[v[i]][u[i]]=1;
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!b[i][j]){
					s.clear();
					s.push_back(i);
					s.push_back(j);
					b[i][j]=1;
					b[j][i]=1;
					invert(s);
				}
			}
		}
	}else if(k==3){
		op=1;
		ans=m;
		while(op){
			op=0;
			for(int i=1,la;i<=n;i++){
				la=0;
				for(int j=1;j<=n;j++){
					if(i==j)continue;
					if(b[i][j])continue;
					if(!la)la=j;
					else{
						b[i][la]=1;
						b[i][j]=1;
						b[la][i]=1;
						b[j][i]=1;
						ans+=2;
						b[la][j]^=1;
						b[j][la]^=1;
						if(b[la][j]==1)ans++;
						else ans--;
						s.clear();
						s.push_back(la);
						s.push_back(i);
						s.push_back(j);
						ss.push_back(s);
						op=1;
						la=0;
					}
				}
			}
		}
		report(ans);
		int len=ss.size();
		for(int i=0;i<len;i++)invert(ss[i]);
	}else report(n*(n-1)/2);
	return;
}
