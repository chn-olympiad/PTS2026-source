#include<bits/stdc++.h>
using namespace std;
int n,tc,T,K;
string s;
namespace sub1{
	string t,tmp;
	bool check(int m){
		int cnt=0,fl=0;
		for(int i=0;i<m;i++){
			tmp.clear();
			for(int j=i;j<m;j++)
				tmp+=t[j],cnt+=(tmp<s),fl|=(tmp==s);
		}
		return fl&&cnt==K;
	}
	void solve(){
		for(int m=1;m<=15;m++)
			for(int s=0;s<1<<m;s++){
				t.clear();
				for(int i=0;i<m;i++)
					t+=(s>>i&1?'1':'0');
				if(check(m))
					return cout<<t<<'\n',void();
			}
		cout<<"Impossible\n";
	}
}
namespace sub2{
	const int inf=0x3f3f3f3f;
	int f[2005][55],cc;
	string ans;
	pair<int,int>pre[2005][55];
	void solve(){
		for(int i=0;i<=K;i++)
			for(int j=0;j<=n;j++)
				f[i][j]=inf,pre[i][j]={0,0};
		cc=n*(n+1)/2-1;
		if(cc>K)
			return cout<<"Impossible\n",void();
		f[cc][n]=n,ans.clear();
		for(int i=cc,p;i<=K;i++){
			p=min_element(f[i]+1,f[i]+n+1)-f[i],f[i][0]=f[i][p]+1,pre[i][0]={i,p};
			for(int j=0,x,y;j<=n;j++)
				if(f[i][j]!=inf){
					x=i+min(j+1,n-1),y=min(j+1,n);
					if(x<=K&&f[x][y]>f[i][j]+1)
						f[x][y]=f[i][j]+1,pre[x][y]={i,j};
				}
		}
		int x=K,y=0;
		if(f[x][y]>=inf)
			return cout<<"Impossible\n",void();
		while(x!=cc||y!=n){
			int xx=pre[x][y].first,yy=pre[x][y].second;
			ans+=(y?'0':'1'),x=xx,y=yy;
		}
		reverse(ans.begin(),ans.end()),ans.pop_back(),cout<<s<<ans<<'\n';
	}
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cin>>tc>>T;
	while(T--){
		cin>>n>>K>>s;
		if(tc<=3)
			sub1::solve();
		else if(tc<=6)
			sub2::solve();
	}
	return 0;
}