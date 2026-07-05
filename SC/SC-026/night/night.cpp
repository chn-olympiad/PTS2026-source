#include<bits/stdc++.h>
#define pb emplace_back
#define pii pair<int,int> 
#define fi first
#define se second
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],buc1[N],buc2[N],*p,*tmp;
void Mysolve(){
	cin>>n>>m;
	for(int i=1;i<=n;++i)cin>>a[i];
	for(int i=1;i<=m;++i)cin>>b[i];
	if(n==m){
		for(int i=1;i<=n;++i)if(a[i]!=b[i]){
			return cout<<"No\n",void();	
		}
		cout<<"Yes\n\n";
		return ;
	}
	if(1<=c&&c<=2){
		int x=n-m;
		for(int i=0;i<(1<<x);++i){
			p=buc1,tmp=buc2;
			for(int i=1;i<=n;++i)p[i]=a[i];
			int nw=n;
			for(int j=0;j<x;++j){
				if((i>>j)&1){
					for(int i=1;i<nw-1;++i)
						tmp[i+1]=p[i];
					tmp[1]=p[nw]^p[nw-1];
				}
				else{
					for(int i=3;i<=nw;++i)
						tmp[i-2]=p[i];
					tmp[nw-1]=p[1]^p[2];
				}
				swap(p,tmp);
				--nw;
			}
			bool flag=1;
			for(int i=1;i<=m;++i)if(p[i]!=b[i]){
				flag=0;break;
			}
			if(!flag)continue;
			cout<<"Yes\n";
			for(int j=0;j<x;++j)cout<<(((i>>j)&1)+1)<<" \n"[j==x-1];
			return ;
		}
		cout<<"No\n";
		return ;
	}
	if(c==3){
		int x=n-m,s=0;
		for(int i=1;i<=n;++i)s^=a[i];
		if(s!=b[1])return cout<<"No\n",void();
		cout<<"Yes\n";
		for(int i=1;i<=x;++i)cout<<1<<" \n"[i==x];
		return ;
	}
	if(m==2){
		int x=n-m,s1=0,s2=0;
		for(int i=1;i<=n;++i)s1^=a[i];
		for(int i=1;i<=m;++i)s2^=b[i];
		if(s1!=s2)return cout<<"No\n",void();
		for(int i=1;i<=n;++i){
			if(a[i]==b[1]){
				
			}
			if(a[i]==b[2]){
				
			}
		}
		return cout<<"No\n",void();
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;while(T--)Mysolve();
	return 0;
}