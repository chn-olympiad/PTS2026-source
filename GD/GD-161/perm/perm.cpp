#include <bits/stdc++.h>
#include "perm.h"
#define mk make_pair
#define fi first
#define se second
using namespace std;
const int N=30004;
int mi[21],wz[N];
pair<int,int> wz2[N];
map<int,int> mp[N];
vector<int> ans;
priority_queue<pair<int,int> > q;
vector<int> ask[N];
void init(int c,int t){
	mi[0]=1;
	for(int i=1;i<=20;i++)mi[i]=mi[i-1]*2;
}
int cha(int l,int r){
//	if(l<0||l>=n||r<0||r>=n){
//		cout<<"!!!\n";
//		cout<<l<<" "<<r<<"\n";
//	}
	if(mp[l][r]==0){
		mp[l][r]=query(l,r)+1000000;
	}
	return mp[l][r]-1000000;
}
std::vector<int> perm(int n){
	ans.clear();
	for(int i=0;i<=n-1;i++){
		mp[i].clear();
		wz[i]=-1;
		ask[i].clear();
		ans.push_back(-1);
	}
	while(!q.empty())q.pop();
	for(int i=0;i<=n-1;i++){
		int x=cha(0,i);
		if(x>=1){
			wz[0]=i;
			ans[i]=0;
			break;
		}
	}
//	cout<<"???\n";
	int l=wz[0],r=wz[0];
	for(int i=1;i<=n-1;i++){
		if(cha(l,r)>=i+1){
			wz2[i]=mk(l,r);
			ask[l].push_back(i);
			continue;
		}
		int nw=r;
		for(int j=20;j>=0;j--){
			if(nw+mi[j]<=n-1){
				int x=cha(l,nw+mi[j]);
				if(x<i+1){
					nw+=mi[j];
				}else{
					wz[i]=nw+mi[j];
				}
			}
		}
		if(wz[i]==-1){
			nw=l;
			for(int j=20;j>=0;j--){
				if(nw-mi[j]>=0){
					int x=cha(nw-mi[j],r);
					if(x<i+1){
						nw-=mi[j];
					}else{
						wz[i]=nw-mi[j];
					}
				}
			}
			l=wz[i];
		}else{
			r=wz[i];
		}
		ans[wz[i]]=i;
	}
	
	for(int i=0;i<=n-1;i++){
		for(int j=0;j<ask[i].size();j++){
			int x=ask[i][j];
			q.push(mk(-wz2[x].se,x));
		}
		if(ans[i]==-1){
			ans[i]=q.top().se;
			q.pop();
		}
	}
//	for(int i=0;i<=n-1;i++){
//		cout<<ans[i]<<" ";
//	}
	return ans;
}
