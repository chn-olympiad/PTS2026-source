#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int tc,tt;
const int N=105,N2=30005;
void init(int c, int t){
	tc=c,tt=t;
	return;
}
int mex[N][N];
int a[N],b[N],usd[N],ff;
vector <int> res;
int chk(int len){
	for(int i=0;i<len;i++){
		for(int j=0;j<len;j++) b[j]=0;
		int nmx=0;
		for(int j=i;j<len;j++){
			b[a[j]]++;
			if(a[j]==nmx){
				while(b[nmx]) nmx++;
			}
			if(nmx!=mex[i][j]) return 0;
		}
	}
	return 1;
}

vector<int> dfs1(int np,int tl){
	if(np>=tl-1){
		if(chk(tl)){
			while(!res.empty()) res.pop_back();
			for(int i=0;i<tl;i++){
				res.push_back(a[i]);
			}
			return res;
		}
		else return {-1};
	}
	for(int i=0;i<tl;i++){
		if(usd[i])  continue;
		usd[i]=1;
		a[np+1]=i;
		vector <int> res=dfs1(np+1,tl);
		if(res[0]>-1) return res;
		usd[i]=0;
		a[np+1]=0;
	}
	return {-1};
}

struct node{
	int p,v;
}pl[N2];
int mx[N2],pnt;
bool cmp(node x,node y){
	return x.p<y.p;
}

std::vector<int> perm(int n){
	if(tc<=8){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				mex[i][j]=query(i,j);
			}
		}
		ff=0;
		if(tc<=3) return dfs1(-1,n);
		else{
			int l,r,pl;
			for(int i=0;i<n;i++)  if(mex[i][i]>0) pl=i;
			for(int i=0;i<n;i++)  a[i]=-1;
			l=pl,r=pl;
			a[pl]=0;
			for(int i=1;i<n;i++){
				int f=0;
				for(int j=r+1;j<n;j++){
					if(mex[l][j]>i){
						if(mex[l][j-1]<mex[l][j]){
							a[j]=i;
						r=j;
						f=1;
						break;
						}
					    else{
					    	for(int k=j-1;k>=l;k--){
					    		if(a[k]<0){
					    			a[k]=i;
					    			break;
								}
							}
						f=1;
						break;
						}
					}
				}
				for(int j=l-1;j>=0;j--){
					if(f)  break;
					if(mex[j][r]>i){
						if(mex[j+1][r]<mex[j][r]){
							a[j]=i;
						l=j;
						f=1;
						break;
						}
					    else{
					    	for(int k=j+1;k<=r;k++){
					    		if(a[k]<0){
					    			a[k]=i;
					    			break;
								}
							}
						f=1;
						break;
						}
					}
				}
				if(!f){
					for(int j=l;j<=r;j++){
						if(a[j]<0){
							a[j]=i;
						//cout<<j<<" "<<i<<endl;
							break;
						} 
					}
				}
			}
			while(!res.empty()) res.pop_back();
		    for(int i=0;i<n;i++){
		    	res.push_back(a[i]);
		    }
		    return res;
		}
	}
	else if(tc>=9 && tc<=10){
		//cout<<"9"<<endl;
		for(int i=1;i<n;i++){
			a[i]=0;
			mx[i]=query(0,i);
		}
		mx[0]=1;
		a[0]=0;
		pnt=0;
		for(int i=1;i<n;i++){
			if(mx[i]>mx[i-1]){
				a[i]=mx[i-1];
				for(int j=mx[i-1]+1;j<mx[i];j++){
					pl[++pnt]={i-1,j};
				}
			}
		}
		sort(pl+1,pl+pnt+1,cmp);
		int top=1;
		for(int i=1;i<n;i++){
			if(!a[i]) a[i]=pl[top].v,top++;
		}
		while(!res.empty()) res.pop_back();
		for(int i=0;i<n;i++){
			res.push_back(a[i]);
		}
		return res;
	}
	else if(tc>=11 && tc<=12){
	//	cout<<11<<endl; 
		int l=0,r=n-1,pl=0;
		while(l<=r){
			int mid=(l+r)/2;
			if(query(0,mid)>0){
				pl=mid;
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
		//cout<<pl<<endl;
		l=pl,r=pl+1;
		a[pl]=0;
		int nv=1;
		while(nv<n){
			if(r>=n){
				l--;
				a[l]=nv;
				nv++;
				continue;
			}
			else if(l<=0){
				a[r]=nv;
				nv++;
				r++;
				continue;
			}
			else if(query(l,r)<=nv){
				l--;
				a[l]=nv;
				nv++;
			}
			else{
				a[r]=nv;
				r++;
				nv++;
			}
		}
		while(!res.empty()) res.pop_back();
		for(int i=0;i<n;i++){
			res.push_back(a[i]);
		}
		return res;
	}
}

/*

*/

