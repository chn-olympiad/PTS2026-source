#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
map<pair<int,int>,int> mp; int cmd;
void init(int c,int t){cmd=c;}
int qry(int l,int r){return mp.count({l,r})?mp[{l,r}]:mp[{l,r}]=query(l,r);}
std::vector<int> perm(int n){ mp.clear();
	vector<int> pos(n,-1),res(n,-1); int L,R;
	int l=0,r=n-1,mid; while(l<=r){ mid=(l+r)>>1;
		if(qry(0,mid)>=1) r=mid-1,pos[0]=mid; else l=mid+1;
	} L=R=pos[0],res[pos[0]]=0;
	if(cmd==9||cmd==10||cmd==13||cmd==14){
		for(int i=1;i<n;){ int el,er,mid,pp,k,kk; pp=-1;
			if(qry(L,n-1)>=i+1){
				el=R,er=n-1; while(el<=er){ mid=(el+er)>>1;
					if((k=qry(L,mid))>=i+1) er=mid-1,pp=mid,kk=k; else el=mid+1;
				}
			}
			else{
				el=0,er=L; while(el<=er){ mid=(el+er)>>1;
					if((k=qry(mid,R))>=i+1) el=mid+1,pp=mid,kk=k; else er=mid-1;
				}
			}
			pos[i]=pp,res[pp]=i;
			if(pp<L){for(int x=R-1,j=i+1;j<kk;x--) if(res[x]==-1) pos[j]=x,res[x]=j,++j; L=pp,i=kk;}
			else{for(int x=L+1,j=i+1;j<kk;x++) if(res[x]==-1) pos[j]=x,res[x]=j,++j; R=pp,i=kk;} 
		}
	}else{
		for(int i=1;i<n;){ int pp,k,kk; pp=-1;
			if(qry(L,n-1)>=i+1){for(;;R++){if((k=qry(L,R))>=i+1){pp=R,kk=k;break;}}}
			else{for(;;L--){if((k=qry(L,R))>=i+1){pp=L,kk=k;break;}}}
			pos[i]=pp,res[pp]=i;
			if(pp<L){for(int x=R-1,j=i+1;j<kk;x--) if(res[x]==-1) pos[j]=x,res[x]=j,++j; i=kk;}
			else{for(int x=L+1,j=i+1;j<kk;x++) if(res[x]==-1) pos[j]=x,res[x]=j,++j; i=kk;} 
		}
	}
	int d=0;
	for(int i=0;i<n;i++) if(pos[i]!=-1) res[pos[i]]=i;
	for(int i=0;i<n;i++) if(pos[i]==-1){while(res[d]!=-1) ++d; res[d++]=i;}
	return res;
}