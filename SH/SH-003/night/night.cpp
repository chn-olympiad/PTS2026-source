#include<bits/stdc++.h>
using namespace std;
const int N=505;
int o,n,m,a[N],b[N];

namespace subsm{
	int t[N];
	void work(){int st;bool ok;
		for(int i=0;i<(1<<(n-m));i++){st=n;
			for(int j=1;j<=n;j++)t[n+j-1]=a[j];
			for(int j=0;j<n-m;j++){
				if(!((i>>j)&1)){
					t[st-1]=t[st-1+n-j]^t[st-1+n-j-1];st--;
				}else{
					t[st-1+n-j+1]=t[st]^t[st+1];st+=2;
				}
			}ok=1;
			for(int j=1;j<=m;j++)
				if(t[j+st-1]!=b[j]){ok=0;break;}
			if(ok){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++)
					cout<<((i>>j)&1?"1 ":"2 ");cout<<"\n";
				return;
			}
		}cout<<"No\n";
	}
}

namespace sub1{
	void work(){cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<"\n";
	}
}

namespace sub2{
	int s[N];
	void work(){
		// for(int i=1;i<=n;i++)
		// 	s[i]=s[i-1]^a[i];
		// for(int i=1;i<=n;i++)
		// 	for(int j=i;j<=n;j++){
		// 		if(s[j]^s[i-1]==b[1]){
					
		// 		}
		// 	}
	}
}

namespace subb{
	bool ok[N][N][2];
	int p[N][N][2],st[N][N][2],s[N];
	vector<int> ans;
	void init(){
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++)
				for(int k=0;k<2;k++)
					ok[i][j][k]=p[i][j][k]=st[i][j][k]=0;
			s[i]=0;
		}vector<int>().swap(ans);
	}
	void work(){init();
		for(int i=1;i<=n;i++)
			s[i]=s[i-1]^a[i];
		ok[3][3][0]=1;
		for(int i=4;i<=n;i++)
			for(int j=4;j<=m;j++){
				for(int k=i-1;k>=3;k-=3)
					for(int t=0;t<2;t++)
						if(ok[k][j-1][t]&&(s[k]^s[i])==b[j]){
							ok[i][j][t|(k!=i-1)]=1;
							p[i][j][t|(k!=i-1)]=k;
							st[i][j][t|(k!=i-1)]=t;
						}
			}
		if((!ok[n][m][0])&&(!ok[n][m][1])){cout<<"No\n";return;}
		cout<<"Yes\n";
		int x=n,y,z,stl=(!ok[n][m][0]),clft=0;
		for(int i=1;i<=m-3;i++){
			y=p[x][m-i+1][stl];
			stl=st[x][m-i+1][stl];
			//cerr<<y<<" "<<x<<"\n";
			z=1;while(z*4<=x-y)z*=4;
			//cerr<<z<<"\n";
			for(int j=1;j<=((x-y-z)/3)*2;j++)
				ans.push_back(2);
			for(int j=1;j<=(x-y-z)/3;j++)
				ans.push_back(1);
			while(z>1){
				for(int j=1;j<=z/2;j++)
					ans.push_back(2);z/=2;
				if(z==2){clft++;break;}
				for(int j=1;j<=z/2;j++)
					ans.push_back(1);z/=2;
			}x=y;
		}for(int i=1;i<=clft;i++)ans.push_back(1);
		for(auto i:ans)cout<<i<<" ";cout<<"\n";
		// assert(ans.size()==n-m);
	}
}

void solve(){
	cin>>n>>m;int xo=0;
	for(int i=1;i<=n;i++)cin>>a[i],xo^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i],xo^=b[i];
	if(xo){cout<<"No\n";return;}
	if(o==3||m==1){sub1::work();return;}
	if(7<=o&&o<=11){subb::work();return;}
	if(o<=2){subsm::work();return;}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int T;cin>>o>>T;while(T--)solve();
}
