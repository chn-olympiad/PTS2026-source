#include "perm.h"
#include<iostream>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int pt=n-2,y;
	std::vector<int> wl,wr,ans;
	std::vector<std::pair<int,int> > pl,pr;
	wl.resize(n);wr.resize(n);
	ans.resize(n);wr[n-1]=n;
	while(pt>=0){
		y=query(0,pt);
		if(!y)break;
		wr[pt]=y;pt--;
	}pt++;ans[pt]=0;wl[0]=n;
	for(int i=1;i<=pt;i++)wl[i]=query(i,n-1);
	for(int i=pt;i<n;i++)
		if(wr[i]!=wr[i+1])pr.push_back({wr[i],i+1});
	for(int i=pt;i>0;i--)
		if(wl[i]!=wl[i-1])pl.push_back({wl[i],i-1});
	//for(auto i:pr)std::cerr<<i.first<<" "<<i.second<<"\n";
	int l=0,r=0,lx=pt,rx=pt,ps=0;std::vector<int> lft;
	while(l<pl.size()||r<pr.size()){
		if(l<pl.size()&&(r==pr.size()||pl[l].first<pr[r].first)){
			for(int i=ps+1;i<pl[l].first;i++)
				ans[lft.back()]=i,lft.pop_back();
			ans[pl[l].second]=pl[l].first;
			for(int i=lx-1;i>pl[l].second;i--)
				lft.push_back(i);
			ps=pl[l].first,lx=pl[l].second;l++;
		}else{
			for(int i=ps+1;i<pr[r].first;i++)
				ans[lft.back()]=i,lft.pop_back();
			ans[pr[r].second]=pr[r].first;
			for(int i=rx+1;i<pr[r].second;i++)
				lft.push_back(i);
			ps=pr[r].first,rx=pr[r].second;r++;
		}
	}for(int i=ps+1;i<n;i++)
		ans[lft.back()]=i,lft.pop_back();
	//for(int i=0;i<n;i++)std::cout<<ans[i]<<" ";std::cout<<"\n";
	return ans;
}
