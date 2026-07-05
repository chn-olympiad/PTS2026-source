#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn=3e4+10;
int cflag,tflag;
void init(int c,int t) {cflag=c;tflag=t;}
namespace tp1{//n
	int s[maxn],l,flag;
	std::vector<int> ans;
	std::vector<int> main(int n) {
		l=1;flag=1;s[0]=1;s[n-1]=n;
		for (int i = 1; i < n-1; i++) s[i]=query(0,i);
		ans.clear();for (int i = 0; i < n; i++) ans.push_back(0);
		for (int i = 1; i < n; i++) {
			if(s[i]>s[i-1]) {
				ans[i]=s[i-1];flag=ans[i]+1;
				while(flag<s[i]) {
					while(ans[l]) l++;
					ans[l]=flag++;
				}
			}
		}
		return ans;
	}
}
namespace tp2{//n~1.5n
	bool ap[maxn],mp[maxn];
	int s1[maxn],flag,l,r,nflag;
	std::vector<int> ans;
	int _query(int x,int y) {if(x==0) return s1[y];return query(x,y);}
	std::vector<int> main(int n) {
		nflag=n;
		ans.clear();
		for (int i = 0; i < n; i++) ans.push_back(0);
		s1[n-1]=n;memset(ap,0,sizeof(ap));memset(mp,0,sizeof(mp));
		flag=0;
		for (int i = n-2; i >= 0; i--) {
			s1[i]=query(0,i);
			if(s1[i]<s1[i+1]) 
				ans[i+1]=s1[i],ap[s1[i]]=true;
			if(s1[i]==0) {flag=i+1;break;}
		}
		l=r=flag;mp[0]=true;
		int bl=l,br=r;
		for (int i = 1; i < n; i++) {
			if(ap[i]&&!mp[i]) 
				while(ans[r]!=i) mp[ans[++r]]=true;
			if(mp[i]) continue;
			int op;
			if(bl==l&&r==br) l--;
			while(true) {
				op=_query(l,r);
				if(op>i) break;
				l--;
			}
			bl=l,br=r;
			int val;
			if(ans[l]==0&&l!=flag){ans[l]=i;mp[i]=true;val=i+1;}
			else val=i;
			for (int i = l+1; i < r&&val<op; i++) {
				if(i==flag||ans[i]) continue;
				while(mp[val]) val++;
				if(val>=op) break;
				ans[i]=val;mp[val++]=true;
			}
		}
		return ans;
	}
}
namespace tp3{//n
	std::vector<int> ans;
	bool ap[maxn];
	std::vector<int> main(int n) {
		int x;
		ans.clear();
		for (int i = 0; i < n; i++) ans.push_back(0);ap[0]=true;
		for (int i = n-2; i >= 0; i--) {x=query(0,i);ans[i+1]=x;ap[x]=true;if(x==0) break;}
		if(x) return ans;
		for (int i = 2; i <= n-1; i++) {x=query(i,n-1);ans[i-1]=x;ap[x]=true;if(x==0) break;}
		for (int i = 1; i < n; i++) if(!ap[i]) ans[0]=i;
		return ans;
	}
}
namespace tp4{//n
	std::vector<int> ans;
	bool ap1[maxn],ap2[maxn],mp[maxn];
	int flag;
	std::vector<int> main(int n) {
		int x,y,l,r;
		ans.clear();for (int i = 0; i < n; i++) ans.push_back(0);
		memset(ap1,0,sizeof(ap1));memset(ap2,0,sizeof(ap2));memset(mp,0,sizeof(mp));
		y=n;
		for (int i = n-2; i >= 0; i--) {
			x=query(0,i);
			if(x<y) ans[i+1]=x,y=x,ap1[x]=true;
			if(x==0) {flag=i+1;break;}
		}
		y=n;
		for (int i = 1; i <= flag; i++) {
			x=query(i,n-1);
			if(x<y) ans[i-1]=x,y=x,ap2[x]=true;
		}
		l=r=flag;mp[0]=true;
		for (int i = 1; i < n; i++) {
			if(mp[i]) continue;
			if(ap1[i]) 
				while(ans[r]!=i) mp[ans[++r]]=true;
			else if(ap2[i]) 
				while(ans[l]!=i) mp[ans[--l]]=true;
			else {
				for (int j = l; j <= r; j++) if(ans[j]==0&&j!=flag) {ans[j]=i;break;}
			}
		}
		return ans;
	}
}
std::vector<int> perm(int n) {
	if(cflag==9||cflag==10) return tp1::main(n);
	if(cflag==11||cflag==12) return tp3::main(n);
	return tp4::main(n);
	// return tp2::main(n);
}