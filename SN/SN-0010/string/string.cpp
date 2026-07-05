// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#define il inline
using namespace std;

constexpr int MAXN=205;
int c,T,n,k;
string s;

namespace sa{
	constexpr int MAXN=20;
	int a[MAXN],tot;
	bool fl;
	string ans;
	il bool check(){
		ans.clear();
		for(int i=1;i<=tot;i++) ans+=a[i]+'0';
		int cnt=0;
		bool vis=0;
		for(int l=0;l<tot;l++){
			string ret;
			for(int r=l;r<tot;r++){
				ret+=ans[r];
				if(ret<s){
					cnt++;
					if(cnt>k) return 0;
				}else{
					if(!vis&&ret==s) vis=1;
					break;
				}
			}
		}
		return cnt==k&&vis;
	}
	il void dfs(){
		if(tot>=n&&check()) return fl=1,void();
		if(fl||tot==15) return;
		a[++tot]=0;
		dfs();
		tot--;
		if(fl) return;
		a[++tot]=1;
		dfs();
		tot--;
	}
	il void main(){
		fl=0;
		dfs();
		if(fl) cout<<ans<<'\n';
		else cout<<"Impossible\n";
	}
}
namespace sb{
	il void main(){
		if(k<n*(n+1)/2-1||n==1) return cout<<"Impossible\n",void();
		string ans;
		while(k){
			if(!ans.empty()) ans+='1';
			for(int i=1;;i++)
				if(k>=min(i,n-1)) ans+='0',k-=min(i,n-1);
				else break;
		}
		cout<<ans<<'\n';
	}
}

il void sve(){
	cin>>n>>k>>s;
	if(1<=c&&c<=3) return sa::main();
	if(4<=c&&c<=6) return sb::main();
	cout<<"Impossible\n";
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>c>>T;
	while(T--) sve();
	return 0;
}

