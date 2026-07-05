//xiangaoxinsanchu xiaozizhuo SN-0047
#include<bits/stdc++.h>
#define N 255
#define mod 998244353
#define ll long long
using namespace std;
namespace xzz{
	bool st;
	int T,n,m,a[N],b[N],q[N<<2],hd,tl;
	vector<int> op;
	bool ed;
	void IO(){ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);}
	void main(){
		freopen("night.in","r",stdin);
		freopen("night.out","w",stdout);
		IO(),cerr<<(&st-&ed)/1048576.0<<'\n';
		cin>>T>>T;
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)	cin>>a[i];
			for(int j=1;j<=m;j++)	cin>>b[j];
			if(m==1){
				int num=0;
				for(int i=1;i<=n;i++)	num^=a[i];
				if(num!=b[1]){
					cout<<"No\n";
					continue;
				}
				cout<<"Yes\n";
				for(int i=1;i<n;i++)	cout<<1<<' ';
				cout<<'\n';
				continue;
			}
			if(n==m){
				bool flag=1;
				for(int i=1;i<=n;i++){
					if(a[i]!=b[i]){
						flag=0;
						break;
					}
				}
				if(flag)	cout<<"Yes\n\n";
				else	cout<<"No\n";
				continue;
			}
			bool flag=0;
			for(int l=1;l<=n;l++){
				for(int r=l;r<=n;r++){
					int lx=l-1,rx=n-r;
					if(abs(rx-lx)%3==0)	continue;
					if(r-l+2<m)	continue;
					op.clear();
					hd=n+1,tl=n*2;
					for(int i=1;i<=n;i++)	q[i+hd-1]=a[i];
					int lst=0;
					while(lx+rx>1){
						if(lx>rx)	lx-=2,rx++,lst=1,q[++tl]=(q[hd]^q[hd+1]),hd+=2,op.push_back(1);
						else	rx-=2,lx++,lst=2,q[--hd]=(q[tl]^q[tl-1]),tl-=2,op.push_back(2);
					}
					while(tl-hd+1>m){
						if(lst==1)	q[++tl]=(q[hd]^q[hd+1]),hd+=2,op.push_back(1);
						else	q[--hd]=(q[tl]^q[tl-1]),tl-=2,op.push_back(2);
					}
					bool tmp=1;
					for(int i=hd;i<=tl;i++){
						if(q[i]!=b[i-hd+1]){
							tmp=0;
							break;
						}
					}
					if(tmp){
						flag=1;
						cout<<"Yes\n";
						for(auto x:op)	cout<<x<<' ';
						cout<<'\n';
						break;
					}
				}
				if(flag)	break;
			}
			if(!flag)	cout<<"No\n";
		}
	}
}
signed main(){xzz::main();return 0;}
