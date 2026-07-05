#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define debug(x) cerr<<"#"<<__LINE__<<" : "<<#x<<" = "<<(x)<<'\n';
const int _MAXn=3e4+100;
const int inf=0x3f3f3f3f;

void init(int c, int t){}
std::vector<int> perm(int n){
	vector<int> ans(n,inf);
	vector<int> req(n,inf);
	set<int> st;
	vector<pii> cal; 
	
	int lpoi=0,rpoi=n-1;
	int lans=inf,rans=inf;
	for(int i=1;i<=n;i++){
		if(lans<=rans){
			//check rpoi
			int res=query(0,rpoi-1);
			if(res==rans)req[rpoi]=res;
			else rans=ans[rpoi]=res;
			rpoi--;
		}else{
			//check lpoi
			int res=query(lpoi+1,n-1);
			if(res==lans)req[lpoi]=res;
			else lans=ans[lpoi]=res;
			lpoi++;
		}
	}
	for(int i=0;i<n;i++)st.insert(i);
	for(int i=0;i<n;i++)if(ans[i]!=inf)st.erase(ans[i]);
	for(int i=0;i<n;i++)if(req[i]!=inf)cal.push_back(make_pair(-req[i],i));
	sort(cal.begin(),cal.end());
	for(auto i:cal){
		ans[i.second]=*(--st.end());
		st.erase(--st.end());
	}
	return ans;
}

