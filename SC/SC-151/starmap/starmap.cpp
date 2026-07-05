#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int>rec[200005],tmp; 
int dup[200005];
int con[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	srand(clock());
	int st=clock();
	int ans=0;
	for(int i=0;i<m;i++){
		ans+=2;
		con[u[i]][v[i]]=1;
		con[v[i]][u[i]]=1;
	}
	int ct=0;
	while(p){
//		cout<<(clock()-st)*1.0/CLOCKS_PER_SEC<<endl;
		if((clock()-st)*1.0/CLOCKS_PER_SEC>0.12){
			break;
		} 
//		cout<<p<<endl;
		tmp.clear();
		for(int i=1;i<=k;i++){
			int t=rand()%n+1;
			while(dup[t]){
				t=t%n+1;
			}
			dup[t]=1;
			tmp.push_back(t);
		}
		for(auto p:tmp){
			dup[p]=0;
		} 
		int cnt=0;
		for(int i=0;i<k;i++){
			for(int j=0;j<k;j++){
				if(i==j)continue;
				if(con[tmp[i]][tmp[j]]){
					cnt--;
				}
				else{
					cnt++;
				}
			}
		}
		if(cnt<=0)continue;
		ans+=cnt;
		rec[++ct]=tmp;
		for(int i=0;i<k;i++){
			for(int j=0;j<k;j++){
				if(i==j)continue;
				con[tmp[i]][tmp[j]]=1-con[tmp[i]][tmp[j]];
			}
		}
		p--;
	}
	report(ans/2);
	for(int i=1;i<=ct;i++){
		invert(rec[i]);
	}
}