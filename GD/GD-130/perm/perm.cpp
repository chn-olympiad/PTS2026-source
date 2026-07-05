#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define IT set<int>::iterator
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define REP(i,x,y) for(int i=(x);i>=(y);i--)
const int N=30003;
int n,f[N],ans[N];
bool BRUTE,Spec_A,Spec_B;
set<int> s;
void init(int c,int t){
	BRUTE=1;
    if(c>=9&&c<=10) Spec_A=1;
    if(c>=11&&c<=12) Spec_B=1;
    return;
}
void Find(int num,int L,int R){
	int tmp,l; IT it;
	if(L==0){ l=R+1;
        while(1){ tmp=query(L,l);
            if(tmp>num) break;
            ++l;
        }
        ans[l]=num; s.erase(l);
		if(tmp>num+1){
			rep(i,num+1,tmp-1){
				it=s.lower_bound(L);
				ans[*it]=i; s.erase(it);
			}
		}
		if(L||l<n-1) Find(tmp,L,l);
		return;
	}
	if(R==n-1){ l=L-1;
		while(1){ tmp=query(l,R);
			if(tmp>num) break;
			--l;
		} ans[l]=num; s.erase(l);
		if(tmp>num+1){
			rep(i,num+1,tmp-1){
				it=s.lower_bound(l);
				ans[*it]=i; s.erase(it);
			}
		}
		if(l||R<n-1) Find(tmp,l,R);
		return;
	}
	if(query(0,R)>num){ l=L-1;
		while(1){ tmp=query(l,R);
			if(tmp>num) break;
			--l;
		} ans[l]=num; s.erase(l);
		if(tmp>num+1){
			rep(i,num+1,tmp-1){
				it=s.lower_bound(l);
				ans[*it]=i; s.erase(it);
			}
		}
		if(l||R<n-1) Find(tmp,l,R);
	}
	else{ l=R+1;
        while(1){ tmp=query(L,l);
            if(tmp>num) break;
            ++l;
        }
        ans[l]=num; s.erase(l);
		if(tmp>num+1){
			rep(i,num+1,tmp-1){
				it=s.lower_bound(L);
				ans[*it]=i; s.erase(it);
			}
		}
		if(L||l<n-1) Find(tmp,L,l);
	}
}
vector<int> perm(int nn){ n=nn; s.clear();
	rep(i,0,n-1) ans[i]=-1;
    if(Spec_A){ IT it;
        rep(i,1,n-1) f[i]=query(0,i);
        ans[0]=0; f[0]=1;
        rep(i,1,n-1) s.insert(i);
        rep(i,1,n-1){
            if(f[i]^f[i-1]){
                ans[i]=f[i-1]; s.erase(i);
                rep(j,f[i-1]+1,f[i]-1){ it=s.begin();
                    ans[*it]=j; s.erase(it);
                }
            }
        }
        vector<int> ret;
        rep(i,0,n-1) ret.push_back(ans[i]);
        return ret;
    }
    else if(Spec_B){ int l=0,r=n-1,mid,tmp;
		while(l<r){ mid=(l+r)/2;
			tmp=query(0,mid);
			if(tmp) r=mid;
			else l=mid+1;
		} ans[l]=0;
        r=l,mid=1;
        while(mid<n){
            if(l==0){
                ans[++r]=mid; ++mid; continue;
            }
            else if(r==n-1){
                ans[--l]=mid; ++mid; continue;
            }
            else{
                tmp=query(l,r+1);
                if(tmp==mid){
                    ans[--l]=mid; ++mid;
                }
                else{
                    ans[++r]=mid; ++mid;
                }
            }
        }
        vector<int> ret;
        rep(i,0,n-1) ret.push_back(ans[i]);
        return ret;
    }
	else{ int l=0,r=n-1,mid,tmp;
		while(l<r){ mid=(l+r)/2;
			tmp=query(0,mid);
			if(tmp) r=mid;
			else l=mid+1;
		} ans[l]=0;
		rep(i,0,n-1) if(i^l) s.insert(i);
		Find(1,l,l); vector<int> ret;
		rep(i,0,n-1) ret.push_back(ans[i]);
		return ret;
	}
}
