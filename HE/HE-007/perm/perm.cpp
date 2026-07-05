#include "perm.h"
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
    return;
}
std::vector<int> perm(int n){
	std::vector<int>v;
	int t[110][110]={0};
	bool s[110]={0};
	int x=query(0,0); 
	if(x==1){
		v.push_back(0);
		int ct=2;
		bool fl=0;
		int jjj=0,p=0;
		int kk=0;
	    for(int i=1;i<n;i++){
	    	int x=query(0,i);
	    	if(x>1&&!fl)v.push_back(1),fl=1,jjj=x,p=i;
	    	else v.push_back(-1),kk=i;
		}
		for(int i=0;i<n;i++){
			if(v[i]==-1){
				if(i==kk&&ct>=n)v[i]=jjj;
				else if(jjj!=ct||i>p)v[i]=ct,ct++;
				else ct++,v[i]=ct,ct++;
			}
		}
	    return v;
	}
	for(int i=0;i<n;i++)v.push_back(0);
	for(int ln=1;ln<=n;ln++){
		for(int l=0;l+ln-1<n;l++){
			int r=l+ln-1;
			int x=0;
			if(l||r)x=query(l,r);
			if(ln==1&&x==1){
				s[l]=1;
				v[l]=0;
			}
			t[l][r]=x;
			if(t[l+1][r]!=t[l][r])v[l]=t[l+1][r],s[l]=1;
			if(t[l][r-1]!=t[l][r])v[r]=t[l][r-1],s[r]=1;
		}
	}
	bool h[110]={0};
	for(int i=0;i<n;i++)h[v[i]]=1;
	int ct=1;
	for(int i=0;i<n;i++){
		if(!s[i]){
			while(h[ct])ct++;
			v[i]=ct,h[ct]=1;
		}
	}
    return v;
}
