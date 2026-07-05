#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int p[30005],c2;
bool flag[30005];
set<int> s;
vector<int> G;
void init(int c,int t){
	c2=c;
	return;
}
std::vector<int> perm(int n){
	int l=0,r=n-1,k=-1;
	s.clear();
	for(int i=0;i<n;i++)flag[i]=0;
	if(c2==9||c2==10){
		int lst=1;
		flag[0]=1;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x>lst){
				p[i]=lst;
				flag[lst]=1;
				for(int j=lst+1;j<x;j++){
					auto it=s.begin();
					p[*it]=j;
					flag[j]=1;
					s.erase(it);
				}
				lst=x;
			}else s.insert(i);
		}
		for(int i=0;i<n;i++){
			if(!flag[i]){
				p[*s.begin()]=i;
				s.erase(s.begin());
			}
		}
		G.clear();
		for(int i=0;i<n;i++)G.push_back(p[i]);
		return G;
	}
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(0,mid)>0){
			k=mid;
			r=mid-1;
		}else l=mid+1;
	}
	flag[0]=1;
	p[k]=0;
	int lst=1,l1=k,r1=k;
	while(1){
		if(l1==0&&r1==n-1)break;
		k=-1;
		int k2=0;
		if(c2==13||c2==14){
			if(r1<n-1){
				l=r1+1;
				r=n-1;
				int x=query(l1,n-1);
				if(x>lst){
					while(l<=r){
						int mid=(l+r)>>1,x=query(l1,mid);
						if(x>lst){
							k=mid;
							k2=x;
							r=mid-1;
						}else l=mid+1;
					}
				}
			}if(l1>0&&k==-1){
				l=0;
				r=l1-1;
				while(l<=r){
					int mid=(l+r)>>1,x=query(mid,r1);
					if(x>lst){
						k=mid;
						k2=x;
						l=mid+1;
					}else r=mid-1;
				}
			}
		}else{
			if(r1<n-1){
				l=r1+1;
				r=n-1;
				int x=query(l1,n-1);
				if(x>lst){
					int r2=r1;
					while(1){
						++r2;
//						cout <<1<<" "<<l1<<" "<<r1<<"\n";
						x=query(l1,r2);
						if(x>lst){
							k=r2;
							k2=x;
							break;
						}
					}
				}
			}if(l1>0&&k==-1){
				l=0;
				r=l1-1;
				int x,l2=l1;
				while(1){
					--l2;
//					cout <<-1<<" "<<l1<<" "<<r1<<"\n";
					x=query(l2,r1);
					if(x>lst){
						k=l2;
						k2=x;
						break;
					}
				}
			}
		}
		p[k]=lst;
		flag[lst]=1;
		if(k>r1){
			for(int i=r1+1;i<k;i++)s.insert(i);
			r1=k;
		}else{
			for(int i=k+1;i<l1;i++)s.insert(i);
			l1=k;
		}
		for(int i=lst+1;i<k2;i++){
			auto it=s.begin();
			p[*it]=i;
			flag[i]=1;
			s.erase(it);
		}
		lst=k2;
	}
	for(int i=0;i<n;i++){
		if(!flag[i]){
			p[*s.begin()]=i;
			s.erase(s.begin());
		}
	}
	G.clear();
	for(int i=0;i<n;i++)G.push_back(p[i]);
	return G;
}
