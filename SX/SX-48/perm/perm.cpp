//#include<bits/stdc++.h>
#include "perm.h"
int cc;
void init(int c, int t){
	cc=c;
	return;
}
std::vector<int> perm(int n){
	if(cc==11||cc==12){
		std::vector<int>v;
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(mid,r)>0)l=mid;
			else r=mid-1;
		}
		for(int i=l-1,j=l,k=1;i>=0;i--){
			if(i==0){
				for(;k<n;k++)v[j++]=k++;
				break;
			}
			else if(j==n-1){
				for(;k<n;k++)v[i--]=k++;
				break;
			}
			if(query(i,j)>k)v[i]=k++;
			while(query(i,j)>k&&j<n)v[j++]=k++;
		}
		return v;
	}
	else if(cc==9||cc==10){
		bool f[n+10];
		std::vector<std::pair<int,int> >v1;
		std::vector<int>v;
		v1.push_back(std::make_pair(0,0));
		int k=1;
		for(int i=0;i<n;i++)f[i]=0;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x>k)f[k]=1,v1.push_back(std::make_pair(k,i)),k=std::max(k+1,x);
		}
		for(int j=0,i=0,tot=0;i<n;i++){
			if(i==v1[tot].second){
				v.push_back(v1[tot].first);
				if(tot<v1.size())tot++;
			}
			else{
				while(f[j++]);
				v.push_back(j);
				j++;
			}
		}

	}
	else{
		std::vector<int>v;
		std::vector<std::pair<int,int> >v1;
		int l=0,r=n-1,id,pos;
		bool f[n+10],flag=0;
		for(int i=0;i<n;i++)f[i]=0;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(mid,r)>0)l=mid;
			else r=mid-1;
		}
		v1.push_back(std::make_pair(0,l));
		for(int i=l+1;i<n;i++){
			pos=query(l,i);
			if(pos>1){
				id=i,flag=1;
				break;
			}
		}
		if(!flag){
			for(int i=l;i>=0;i--){
				pos=query(i,l);
				if(pos>1){
					id=i,flag=1;
					break;
				}
			}
		}
		v1.push_back(std::make_pair(1,id));
		if(id>l){
			int last=pos;
			for(int i=id+1;i<n;i++){
				int now=query(l,i);
				if(last!=now){
					v1.push_back(std::make_pair(last,i));
					last=now,f[last]=1;
				}
			}
		}
		else{
			int last=pos;
			for(int i=id-1;i>=0;i--){
				int now=query(i,l);
				if(last!=now){
					v1.push_back(std::make_pair(last,i));
					last=now,f[last]=1;
				}
			}
		}
		for(int j=0,i=0,tot=0;i<n;i++){
			if(i==v1[tot].second){
				v.push_back(v1[tot].first);
				if(tot<v1.size())tot++;
			}
			else{
				while(f[j++]);
				v.push_back(j);
				j++;
			}
		}
		return v;
	}
}
