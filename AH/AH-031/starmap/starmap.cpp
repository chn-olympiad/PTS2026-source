#include "bits/stdc++.h"
#include "starmap.h"
using namespace std;
int c0,t[505][505],i,j,k,o;
int ok[4000005],l;
int r[205],len;
int op[4000005],pl;
void init(int c, int t){
	c0=c;
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	for(i=1;i<=n;i++){
		for(j=1;j<=n;j++){
			t[i][j]=0;
		}
	}
	for(i=0;i<m;i++){
		t[min(u[i],v[i])][max(u[i],v[i])]=1;
	}
	if(c0==0||(1<=c0&&c0<=3)){
		l=0;
		for(i=0;i<(1<<n);i++){
			int z=i,cnt=0;
			while(z){
				if(z&1) cnt++;
				z>>=1;
			}
			if(cnt==k){
				ok[++l]=i;
			}
		}
		int out=m;
		pl=0;
		for(i=1;i<=p;i++){
			int ans=0,id=0;
			for(j=1;j<=l;j++){
				len=0;
				for(k=0;k<n;k++){
					if(ok[j]&(1<<k)){
						r[++len]=k+1;
					}
				}
				int cnt=0;
				for(k=1;k<len;k++){
					for(o=k+1;o<=len;o++){
						if(t[r[k]][r[o]]) cnt--;
						else cnt++;
					}
				}
				if(cnt>ans){
					ans=cnt;id=ok[j];
				}
			}
			if(ans==0) break;
			op[++pl]=id;
			len=0;
			for(k=0;k<n;k++){
				if(id&(1<<k)){
					r[++len]=k+1;
				}
			}
			for(k=1;k<len;k++){
				for(o=k+1;o<=len;o++){
					t[r[k]][r[o]]=!t[r[k]][r[o]];
				}
			}
			out+=ans;
		}
		report(out);
		for(i=1;i<=pl;i++){
			std::vector<int> fc;
			for(j=0;j<n;j++){
				if(op[i]&(1<<j)){
					fc.push_back(j+1);
				}
			}
			invert(fc);
		}
	}
}
