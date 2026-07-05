#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	std::bitset<505> a[505];
	int ans=0;
	int cnt=0;
	for(int i=0;i<m;i++){
		a[u[i]][v[i]]=a[v[i]][u[i]]=1;
		ans++;
	}
	if(k==3){

		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				for(int k=1;k<=n;k++){
					if(i==j||j==k||i==k) continue;
					if(a[i][j]&&a[j][k]&&a[i][k]) continue;
					if((a[i][j]|a[j][k]|a[i][k])==0){
						a[i][j]=a[i][j]^1;
						a[j][i]=a[i][j];
						a[i][k]=a[i][k]^1;
						a[k][i]=a[i][k];
						a[j][k]=a[j][k]^1;
						a[k][j]=a[j][k];
						ans+=3;
						++cnt;
						if(cnt==p) break;
					}
				}
			}
		}
		if(cnt<p){


		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				for(int k=1;k<=n;k++){
					if(i==j||j==k||i==k) continue;
					if(a[i][j]&&a[j][k]&&a[i][k]) continue;
					if((!(a[i][j]|a[i][k]))||(!(a[i][j]|a[j][k]))||(!(a[i][k]|a[j][k]))){
						a[i][j]=a[i][j]^1;
						a[j][i]=a[i][j];
						a[i][k]=a[i][k]^1;
						a[k][i]=a[i][k];
						a[j][k]=a[j][k]^1;
						a[k][j]=a[j][k];
						ans++;
						continue;
					}
					if((a[i][j]|a[j][k]|a[i][k])==0){
						a[i][j]=a[i][j]^1;
						a[j][i]=a[i][j];
						a[i][k]=a[i][k]^1;
						a[k][i]=a[i][k];
						a[j][k]=a[j][k]^1;
						a[k][j]=a[j][k];
						ans+=3;
					}
				}
			}
		}
	}



		report(ans);
		invert(std::vector<int>{1,2,3});
		return;
	}
	std::vector<std::pair<int,int> > d;
	if(k==2){
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(i==j) continue;
				if((!a[i][j])&&(!a[j][i])){
					ans++;
					d.push_back(std::make_pair(i,j));
					a[i][j]=a[j][i]=1;
				}
			}
		}
		report(ans);
		for(int i=0;i<d.size();i++){
			int fi=d[i].first,se=d[i].second;
			if(fi>se) std::swap(fi,se);
			invert(std::vector<int>{fi,se});
		}
		return;
	}

	struct ED{
		int id,tot=0;
		bool operator < (const ED &BR) const {
			return tot<BR.tot;
		}
	};
	std::priority_queue<ED> q;
	ED AS;
	for(int i=1;i<=n;i++){
		AS.id=i;
		AS.tot=a[i].count();
		q.push(AS);
	}
	int maxn=ans;
	for(int o=1;o<=p;o++){
	std::vector<int> cg;

		for(int i=1;(i<=k&&q.size());i++){
			cg.push_back((q.top()).id);
			q.pop();
		}
		if(cg.size()!=k) break;
		for(int G=0;G<cg.size();G++){
			for(int R=G+1;R<cg.size();R++){
				if(a[cg[R]][cg[G]]) ans--;
				else ans++;
				maxn=std::max(maxn,ans);
				a[cg[R]][cg[G]]=a[cg[R]][cg[G]]^1;
				a[cg[G]][cg[R]]=a[cg[R]][cg[G]];

			}
		}
		for(int G:cg){
			AS.id=G;
			AS.tot=a[G].count();
			q.push(AS);
		}
	}
	std::vector<int> mf;
	for(int i=1;i<=k;i++) mf.push_back(i);
	report(maxn);
	invert(mf);
}
