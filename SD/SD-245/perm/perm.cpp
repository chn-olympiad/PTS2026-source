#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cc;
void init(int c, int t) {
	cc=c;
    return;
}
const int N=3e4+5;
int c[15],a[15][15],aa[15],p[N];
set<int>vec;
std::vector<int> perm(int n) {
	if(n==10){
	    for(int i=0;i<n;i++){
	    	for(int j=i;j<n;j++){
	    		a[i][j]=query(i,j);
	    	//	cerr<<i<<" "<<j<<endl;
			}
		}
		for(int i=0;i<n;i++)c[i]=i;
		do{
			int cck=0;
			for(int i=0;i<n;i++){
				int now=0,ck=0;
				for(int j=0;j<n;j++)aa[j]=0;
				for(int j=i;j<n;j++){
					aa[c[j]]=1;
					while(aa[now])now++;
					if(now!=a[i][j]){
						ck=-1;break;
					}
				}
				if(ck==-1){cck=-1;break;}
			}
			if(cck==0){
				std::vector<int>vec2;
				vec2.clear();
			//	cerr<<"!"<<endl;
				for(int i=0;i<n;i++)vec2.push_back(c[i]);
				return vec2;
			}
		}while(std::next_permutation(c,c+n));
		std::vector<int>vec2; return vec2;
	}
	//puts("!!!");
	int l,r;
	if(cc>=9&&cc<=10){
		p[0]=0;l=r=0;
	}
	else{
		l=0,r=n-1;
		while(l<r){
			int mid=(l+r+1)>>1;
			if(query(mid,r)>0)l=mid;
			else r=mid-1;
		}	
	}
//	puts("!!!");
	//cout<<l<<endl;
	p[l]=0;r=l;
	int lst=1,ck=0;
	while(l>0||r<n-1){
	//	puts("!!!");
	//	cerr<<lst<<" "<<vec.size()<<endl;
		int p1=query(l,n-1);
		if(p1>lst){
			while(p1>lst){
				int t=0;
				r++;vec.insert(r);
				while(r<=n-1){
				//	puts("!!!");
					t=query(l,r);
					if(t>lst)break;
					r++;vec.insert(r);
				}
				p[r]=lst;vec.erase(r);lst++;
				if(lst==t)continue;
				vector<int>vec1;
				vec1.clear();
				for(auto t1:vec){
				//	cerr<<t1<<"!"<<endl;
					p[t1]=lst;
					lst++;
					vec1.push_back(t1);
				//	vec.erase(t1);
					if(lst==t)break;
				}
				for(auto tt:vec1)vec.erase(tt);
			}
		}
		else{
			p1=query(0,r);
			while(p1>lst){
				int t=0;
				l--;vec.insert(l);
				//cout<<l<<endl;
				while(l>=0){
				//	puts("!!!");
					t=query(l,r);
					if(t>lst)break;
					l--;vec.insert(l);
				}
				//cout<<l<<endl;
				p[l]=lst;vec.erase(l);lst++;
				if(lst==t)continue;
				vector<int>vec1;
				vec1.clear();
				for(auto t1:vec){
				//	cerr<<t1<<"!"<<endl;
					p[t1]=lst;
					lst++;
					vec1.push_back(t1);
				//	vec.erase(t1);
					if(lst==t)break;
				}
				for(auto tt:vec1)vec.erase(tt);
			}
		}
	}
//	puts("???");
//	assert(vec.size()==0);
//	for(int i=0;i<n;i++)cout<<p[i]<<" ";
//	cout<<endl;
	vector<int>vec1;vec1.clear();
	for(int i=0;i<n;i++)vec1.push_back(p[i]);
	return vec1;
}

