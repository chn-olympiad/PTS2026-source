#include"starmap.h"
using namespace std;
void init(int c,int t){
	
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
	int ans=m;
	if(p%2==1){
		ans=max(ans,n*(n-1)/2-m);
	}
	vector<int>vec;
	report(ans);
	if(ans>m){
		for(int i=1;i<=n;++i){
			vec.push_back(i);
		}
		for(int i=1;i<=m;++i){
			invert(vec);
		}
	}
}

