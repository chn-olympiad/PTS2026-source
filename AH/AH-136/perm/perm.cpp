#include <bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
	return;
}
std::vector<int>perm(int n){
	int a[30005],b[30005],nl=0,nr=0;
	memset(a,0,sizeof(a)); memset(b,0,sizeof(b));
	std::vector<int>ans; ans.clear(); ans.resize(n);
	a[n-1]=b[0]=n;
	for(int i=n-2;i>=0;i--){
		a[i]=query(0,i); if(!a[i]){
			nl=nr=i+1; break;
		}
	}
	for(int i=nl;i>0;i--){
		b[i]=query(i,n-1);
	}
	std::queue<int>kw;
	while(!kw.empty()) kw.pop();
	ans[nl]=0;
	// for(int i=nl;i<n;i++) std::cerr<<"a["<<i<<"]="<<a[i]<<'\n';
	// for(int i=0;i<=nl;i++) std::cerr<<"b["<<i<<"]="<<b[i]<<'\n';
	for(int i=1;i<n;i++){
		if(a[nr]>i&&b[nl]>i){
			ans[kw.front()]=i;
			// std::cerr<<"1ans["<<kw.front()<<"]="<<i<<"\n";
			kw.pop();
		}else if(a[nr]>i){
			while(b[nl]<=i){
				nl--; if(b[nl]<=i) kw.push(nl);
			}
			ans[nl]=i;
			// std::cerr<<"2ans["<<nl<<"]="<<i<<'\n';
		}else{
			while(a[nr]<=i){
				nr++; if(a[nr]<=i) kw.push(nr);
			}
			ans[nr]=i;
			// std::cerr<<"3ans["<<nr<<"]="<<i<<'\n';
		}
	}
	// for(int i=0;i<n;i++) std::cerr<<ans[i]<<' '; std::cerr<<'\n';
	return ans;
}
