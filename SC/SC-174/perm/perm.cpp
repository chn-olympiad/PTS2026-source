#include "perm.h"

int ok=0,type;
std::vector<int> P;
std::vector<int> ans;
std::vector<int> cnt;
std::vector<bool> vis;
std::vector<int> val[20];
void init(int c,int t) {
	if(c>=1 && c<=3) type=1;
	if(c>=9 && c<=10) type=2;
	if(c>=11 && c<=12) type=3;
	return ;
}
void dfs(int x,int n){
	if(ok) return ;
	if(x==n){
		int pok=1;
		for(int i=0;i<n;i++){
			int last=0;
			for(int j=i;j<n;j++){
				cnt[P[j]]++;
				while(cnt[last]) last++;
				if(last!=val[i][j-i]) pok=0;
			}
			for(int j=i;j<n;j++) cnt[P[j]]--;
			if(!pok) break;
		}
		if(pok) ok=1,ans=P;
		return ;
	}
	for(int i=0;i<n;i++){
		if(!vis[i]){
			P[x]=i;
			vis[i]=true;
			dfs(x+1,n);
			vis[i]=false;
		}
	}
	return ;
}
std::vector<int> perm(int n){
	ok=0; P.clear(); vis.clear();
	P.resize(n); vis.resize(n);
	if(type==1){
		ans.clear(); cnt.clear();
		ans.resize(n); cnt.resize(n+1);
		for(int i=0;i<n;i++){
			val[i].clear();
			for(int j=i;j<n;j++) val[i].push_back(query(i,j));
		}
		dfs(0,n);
		return ans;
	} else if(type==2){
		int last=1;
		ans.clear(); ans.resize(n); ans[0]=1;
		for(int i=1;i<n;i++) ans[i]=query(0,i);
		for(int i=0;i<n;i++){
			if(!i) P[i]=0,vis[0]=true;
			else if(ans[i]!=ans[i-1]){
				int t=ans[i-1]+1;
				P[i]=ans[i-1]; vis[ans[i-1]]=true;
				while(last<=i){
					if(P[last]){
						last++;
						continue;
					}
					while(vis[t]) t++;
					if(t>=ans[i]) break;
					P[last]=t; vis[t]=true;
					last++;
				}
			}
		}
		return P;
	} else if(type==3){
		ans.clear(); ans.resize(n);
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			int lval=query(l,mid);
			if(lval>0) r=mid;
			else l=mid+1;
		}
		P[l]=0; vis[0]=true;
		int t=query(l,n-1);
		if(t>1){
			int last=l+1; ans[l]=1;
			for(int i=l;i<n-1;i++) ans[i]=query(0,i);
			ans[n-1]=n;
			for(int i=l;i<n;i++){
				if(i==l) P[i]=0,vis[0]=true;
				else if(ans[i]!=ans[i-1]){
					int t=ans[i-1]+1;
					P[i]=ans[i-1]; vis[ans[i-1]]=true;
					while(last<=i){
						if(P[last]){
							last++;
							continue;
						}
						while(vis[t]) t++;
						if(t>=ans[i]) break;
						P[last]=t; vis[t]=true;
						last++;
					}
				}
			}
			last=l-1;
			for(int i=1;i<l;i++) ans[i]=query(i,n-1);
			ans[0]=n; ans[l]=t;
			for(int i=l-1;i>=0;i--){
				if(ans[i]!=ans[i+1]){
					int t=ans[i+1]+1;
					P[i]=ans[i+1]; vis[ans[i+1]]=true;
					while(last>=i){
						if(P[last]){
							last--;
							continue;
						}
						while(vis[t]) t++;
						if(t>=ans[i]) break;
						P[last]=t; vis[t]=true;
						last--;
					}
				}
			}
		} else {
			int last=l-1; ans[l]=1;
			for(int i=1;i<l;i++) ans[i]=query(i,n-1);
			ans[0]=n; ans[l]=t;
			for(int i=l;i>=0;i--){
				if(i==l) P[i]=0,vis[0]=true;
				else if(ans[i]!=ans[i+1]){
					int t=ans[i+1]+1;
					P[i]=ans[i+1]; vis[ans[i+1]]=true;
					while(last>=i){
						if(P[last]){
							last--;
							continue;
						}
						while(vis[t]) t++;
						if(t>=ans[i]) break;
						P[last]=t; vis[t]=true;
						last--;
					}
				}
			}
			last=l+1;
			for(int i=l;i<n-1;i++) ans[i]=query(0,i);
			ans[n-1]=n;
			for(int i=l+1;i<n;i++){
				if(ans[i]!=ans[i-1]){
					int t=ans[i-1]+1;
					P[i]=ans[i-1]; vis[ans[i-1]]=true;
					while(last<=i){
						if(P[last]){
							last++;
							continue;
						}
						while(vis[t]) t++;
						if(t>=ans[i]) break;
						P[last]=t; vis[t]=true;
						last++;
					}
				}
			}
		}
		return P;
	} else {
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			int lval=query(l,mid);
			if(lval>0) r=mid;
			else l=mid+1;
		}
		P[l]=0; vis[0]=true;
		int t1=query(0,l);
		int t2=query(l,n-1);
		int ll=l,rr=l,last=1;
		while(1){
			if(t1>last){
				while(1){
					int t=query(ll,rr);
					if(t>last) break;
					ll--;
				}
				int val=last+1;
				while(vis[val]) val++;
				P[ll]=last; vis[last]=true;
				t2=query(ll,n-1); last=t1;
				for(int i=ll;i<=rr;i++){
					if(val>=last) break;
					if(i==l) continue;
					if(P[i]) continue;
					P[i]=val; vis[val]=true;
					while(vis[val]) val++;
				}
			} else if(t2>last){
				while(1){
					int t=query(ll,rr);
					if(t>last) break;
					rr++;
				}
				int val=last+1;
				P[rr]=last; vis[last]=true;
				t1=query(0,rr); last=t2;
				for(int i=ll;i<=rr;i++){
					if(val>=last) break;
					if(i==l) continue;
					if(P[i]) continue;
					P[i]=val; vis[val]=true;
					while(vis[val]) val++;
				}
			}
			if(last==n) break;
		}
		int val=0;
		while(vis[val]) val++;
		for(int i=n-1;i>=0;i--){
			if(i==l) continue;
			if(P[i]) continue;
			P[i]=val; vis[val]=true;
			while(vis[val]) val++;
		}
		return P;
	}
}