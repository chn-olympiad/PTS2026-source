#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int val[1005][1005],vis[30005],flag,c,t;
vector<int> v,ans;
bitset<30005> b;
int check(int n){
	b.set();
	int f=1;
	for(int l=0;l<n;++l){
		for(int r=l;r<n;++r){
			b[v[r]]=0;
			int p=b._Find_first();
//			cout<<p<<' ';
			if(p!=val[l][r]){
				f=0;
			}
		} 
//		cout<<'\n';
		b.set();
	}
	return f;
}
void dfs(int x,int len){
	if(flag) return;
	if(x>len){
		if(check(len)){
			ans=v;
			flag=1;
		}
//		cout<<'\n';
		return;
	}
	for(int i=0;i<len;++i){
		if(!vis[i]){
			v.push_back(i);
			vis[i]=1;
			dfs(x+1,len);
			v.pop_back();
			vis[i]=0;
		}
	}
}
void init(int cc,int tt){
	c=cc,t=tt;
	return;
}
std::vector<int> perm(int n) {
	ans.clear();
	if(c==9||c==10){
		int pos=0,now=1;
		ans.resize(n);
		for(int i=1;i<n;i++){
			int tmp=query(0,i);
			if(tmp>now){
				ans[i]=now;
				for(int num=now+1;num<tmp;++num)
				for(int j=1;j<i;++j){
					if(!ans[j]&&j!=pos){
						ans[j]=num;
						break;
					}
				}
				now=tmp;
				continue;
			}
		}
//		for(int it:ans) cout<<it<<' ';
		return ans;
	}
	if(c==11||c==12){
//		cout<<"here\n";
		int l=0,last=-1,pos=-1;
		ans.resize(n);
		for(int r=0;r<n;++r){
			int val=query(l,r);
//			cout<<val<<' ';
			if(val-1>last){
				int p=r,f=0;
				f=(last==-1);
				while(last<val-1){
//					cout<<p<<' '<<ans[p]<<' '<<pos<<' ';
					while(ans[p]||p==pos) --p;
//					cout<<p<<' '<<last+1<<'\n';
					ans[p--]=++last;
				}
				if(f) pos=r;
			}
		} 
//		cout<<pos<<'\n';
//		for(int it:ans) cout<<it<<' ';
		return ans;
	}
	if(c<=3){
		flag=0;
		memset(vis,0,sizeof vis);
		v.clear();
		ans.resize(n);
		for(int l=0;l<n;++l){
			for(int r=l;r<n;++r){
				val[l][r]=query(l,r);
	//			cout<<val[l][r]<<' ';
			}
	//		cout<<'\n';
		}
		dfs(1,n);
		return ans;
	}
	ans.resize(n);
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(1,mid)) r=mid;
		else l=mid+1;
	}int pos=l;
	for(int i=1;i<n;i++){
		int tmp=query(l,r);
		if(tmp>i){
			for(int num=i;num<tmp;++num)
			for(int j=l+1;j<r;++j){
				if(!ans[j]&&j!=pos){
					ans[j]=num;
					break;
				}
			}
			i=tmp-1;
			continue;
		}
		tmp=query(0,r);
//		cout<<l<<' '<<r<<' '<<tmp<<' ';
		if(tmp>i){
			int L=0,R=l-1;
			while(L<R){
				int mid=(L+R+1)>>1;
//				cout<<mid<<' ';
				if(query(mid,r)>i) L=mid;
				else R=mid-1;
			}
			ans[L]=i;
			l=L;
		}
		else{
			int L=r+1,R=n-1;
			while(L<R){
				int mid=(L+R)>>1;
				if(query(l,mid)>i) R=mid;
				else L=mid+1;
			}
			ans[R]=i;
			r=R;
		}
//	for(int it:ans) cout<<it<<' ';
//	cout<<'\n';
	} 
    return ans;
}
