//GZ-023
//毕节梁才学校 罗悦辉 
#include<iostream>
#include<cstring>
#include<set>
using namespace std;

/*
传统老项目，bfs，走起！
*/

int T,c;
int n,k;
string s;

set<string> tbl;
string q[(int)6e5+10];
int tt=-1,hh=0;

string top,t;

inline bool bfs() {
	tt=-1,hh=0;
	q[++tt]=s;
	while(hh<=tt) {
		top=q[hh++];

		//检查是否合格
		int cnt=0;
		for(int l=0; l<(int)top.size(); l++) {
			for(int len=1; len+l<=(int)top.size(); len++) {
				int r=l+len-1;
				t="";
				for(int i=l; i<=r; i++) t=t+top[i];
				if(t<s) cnt++;
			}
		}
		if(cnt==k) {
			cout<<top<<endl;
			return false;
		}

		if((int)top.size()==15) continue;
		t=top+'0';
		if(tbl.find(t)==tbl.end()) q[++tt]=t,tbl.insert(t);
		t=top+'1';
		if(tbl.find(t)==tbl.end()) q[++tt]=t,tbl.insert(t);
		t='0'+top;
		if(tbl.find(t)==tbl.end()) q[++tt]=t,tbl.insert(t);
		t='1'+top;
		if(tbl.find(t)==tbl.end()) q[++tt]=t,tbl.insert(t);
	}
	return true;
}

int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);

	while(T--) {
		scanf("%d%d",&n,&k);

		if(c==1) {
			tbl.clear();
			cin>>s;
			if(bfs()) puts("Impossible");
		}

		else if(c==2) {
			cin>>s;
			if((n*n+n-2)/2>k||s=="0") {
				puts("Impossible");
				continue;
			}
			k-=(n*n+n-2)/2;
			int t=n-1;
			int ans=k;
			string num="";
			while(k) {
				if((t!=n-1?t+1:t)<=k) {
					k-=(t!=n-1?t+1:t),s=s+'0';
					t++;
					if(k>=(t!=n-1?t+1:t)) ans=k,num=s;
				} else if(k) s=s+"10",t=1,k--;
				t=min(t,n-1);
			}
			ans--,t=1,num=num+"10";
			while(ans) {
				if((t!=n-1?t+1:t)<=ans) {
					ans-=(t!=n-1?t+1:t),num=num+'0';
					t++;
				} else if(ans) num=num+"10",t=1,ans--;
				t=min(t,n-1);
			}
			cout<<((int)s.size()<(int)num.size()?s:num)<<endl;
		}

	}

	return 0;
}
