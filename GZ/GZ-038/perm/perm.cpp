//GZ-038 张景奕 北京师范大学贵阳附属中学 
#include "perm.h"
#include <bits/stdc++.h>

using namespace std; 
int T;
char C='~';
void init(int c, int t) {
	T=t;
	if(c==0) C='~';
	else if(c<=3) C='1';
	else if(c<=8) C='2';
	else if(c<=10) C='A';
	else if(c<=12) C='B';
	else if(c<=14) C='C';
    return;
}
vector<int> perm(int n) {
	T--;
//	cerr<<C<<n<<endl;
	if(false)
	{
		vector <int> ans(n,-1);
		set <int> se;
		for(int i=0;i<n;i++) se.insert(i);
		ans[0]=query(1,n-1);
		ans[n-1]=query(0,n-2);
		se.erase(ans[0]);
		se.erase(ans[n-1]);
		int hh=0,tt=n-1;
		while(tt-hh>2) {
			if(ans[hh]>ans[tt]) 
			{
				ans[hh+1]=query(hh+2,tt);
				se.erase(ans[hh+1]);
				hh++;
			} else {
				ans[tt-1]=query(hh,tt-2);
				se.erase(ans[tt-1]);
				tt--;
			}
		}
		for(int i=0;i<n;i++) {
			if(ans[i]==-1) {
				ans[i]=*se.begin();
				break;
			}
		}
		return ans;
	}
	vector <int> ans(n,-1);
	set <int> se;
	for(int i=0;i<n;i++) se.insert(i);
	ans[0]=query(1,n-1);
	ans[n-1]=query(0,n-2);
	se.erase(ans[0]);
	se.erase(ans[n-1]);
	int hh=0,tt=n-1;
	int lmin=ans[0],rmin=ans[n-1];
	while(tt-hh>2) {
//		cerr<<hh<<"("<<lmin<<") ~ ("<<rmin<<")"<<tt<<endl;
		if(lmin>rmin) 
		{
			ans[hh+1]=query(hh+2,n-1);
			if(!se.count(ans[hh+1])) {
				auto pi=se.end();
				pi--;
				ans[hh+1]=*pi;
				se.erase(pi);
			}
			else se.erase(ans[hh+1]);
			
			lmin=min(lmin,ans[hh+1]);
			
			hh++;
		} else {
			ans[tt-1]=query(0,tt-2);
			if(!se.count(ans[tt-1])) {
				auto pi=se.end();
				pi--;
				ans[tt-1]=*pi;
				se.erase(pi);
			}
			else se.erase(ans[tt-1]);
			
			rmin=min(rmin,ans[tt-1]);
			
			tt--;
		}
	}
	for(int i=0;i<n;i++) {
		if(ans[i]==-1) {
			ans[i]=*se.begin();
			break;
		}
	}
	return ans;
//    return vector<int>{4, 2, 5, 3, 0, 1};
}
