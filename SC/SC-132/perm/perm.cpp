#include "perm.h"
using namespace std;
const int MAXN=3e4+5;
int ID,T,L,R,top;
void init(int c,int t){
	ID=c;
	T=t;
}
vector<int> re,ll,rr,ty;
vector<int> perm(int n){
	re.clear(),ll.clear(),rr.clear(),ty.clear();
	for(int i=0;i<n;i++)re.push_back(0);
	top=0;
	for(int i=0;i<n;i++){
		if(query(i,i)){
			L=R=i;
			break;
		}
	}
	for(int i=1;i<n;i++){
		if(query(L,R)<=i){
			int l=R+1,r=n-1,x=-1;
			while(l<=r){
				int mid=l+r>>1;
				if(query(L,mid)>i){
					x=mid;
					r=mid-1;
				}else l=mid+1;
			}
			if(x>=0){
				re[x]=i;
				ll.push_back(R+1);
				rr.push_back(x-1);
				ty.push_back(0);
				R=x;
			}else{
				l=0,r=L-1;
				while(l<=r){
					int mid=l+r>>1;
					if(query(mid,R)>i){
						x=mid;
						l=mid+1;
					}else r=mid-1;
				}
				re[x]=i;
				ll.push_back(x+1);
				rr.push_back(L-1);
				ty.push_back(1);
				L=x; 
			}
		}else{
			while(ll[top]>rr[top])top++;
			if(ty[top]){
				re[ll[top]]=i;
				ll[top]++;
			}else{
				re[rr[top]]=i;
				rr[top]--;
			}
		}
	}
	return re;
}
//"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static 