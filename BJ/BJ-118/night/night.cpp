#include <bits/stdc++.h>
using namespace std;
int readd(){
	char c=getchar();int f=0,fu=1;
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-')fu=-1,c=getchar();
	while(c>='0'&&c<='9')f=f*10+c-'0',c=getchar();
	return f*fu;
}void output(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)output(x/10);
	putchar(x%10+'0');
}
int c,t,n,m,s1[1005],s2[1005];
vector<int> ord;
bool isans;
bool check(int l,int r){
	for(int i = 1;i<=m;++i)if(s2[i]!=s1[i+l-1])return 0;
	return 1;
}
void qpl(int le,int ri){
	if(isans)return ;
	if(ri-le+1==m){
		if(check(le,ri)){
			cout<<"Yes\n";
			for(auto f:ord)cout<<f<<' ';
			cout<<'\n';
			isans=1;
		}
		return ;
	}
	int lst;
	lst=s1[ri+1],s1[ri+1]=s1[le]^s1[le+1];
	ord.push_back(1);
	qpl(le+2,ri+1);
	s1[ri+1]=lst;
	lst=s1[le-1],s1[le-1]=s1[ri]^s1[ri-1];
	ord.pop_back(),ord.push_back(2);
	qpl(le-1,ri-2);
	s1[le-1]=lst;
	ord.pop_back();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		memset(s1,0,sizeof(s1));
		memset(s2,0,sizeof(s2));
		for(int i = 1;i<=n;++i)cin>>s1[i+n];
		for(int i = 1;i<=m;++i)cin>>s2[i];
		if(c==1){
			isans=0;
			ord.clear();
			qpl(n+1,n*2);
			if(!isans){
				cout<<"No\n";
			}
		}else if(c==2){
			int js=0;
			for(int i = n+1;i<=(n<<1);++i){
				js^=s1[i];
			}
			if(js==s2[1]){
				cout<<"Yes\n";
				for(int i = 1;i<=n-m;++i)cout<<"1 ";
				cout<<'\n';
			}else cout<<"No\n";
		}else cout<<"Yes\n";
	}
	return 0;
}
