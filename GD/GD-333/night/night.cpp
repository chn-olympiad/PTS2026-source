#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define dqi deque<int>
const int mod=998244353;
int qp(int b,int e){
	int res=1;
	while(e){
		if(e&1)res=res*b%mod;
		b=b*b%mod;
		e>>=1;
	}
	return res;
}
int iv[5010];
void init(){
	iv[1]=1;
	for(int i=2;i<=5000;i++){
		iv[i]=qp(i,mod-2);
	}
}
int inv(int x){
	if(x<=5000)return iv[x];
	return qp(x,mod-2);
}
int cid;
int n,m,x,y;
dqi a,b,c;
int v[300],pre[300];
map<int,int>mp;
void work(){
	cin>>n>>m;
	a.clear();b.clear();
	for(int i=1;i<=n;i++){
		cin>>x;
		a.push_back(x);
		v[i]=x;
	}
	for(int i=1;i<=m;i++){
		cin>>x;
		b.push_back(x);
	}
	if(cid==3){
		while(!a.empty()){
			x^=a.back();
			a.pop_back();
		}
		if(x==b.back()){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
		}else{
			cout<<"No\n";
		}
		return;
	}
//	if(cid==4||cid==5||cid==6){
//		mp.clear();
//		for(int i=1;i<=n;i++){
//			pre[i]=pre[i-1]^v[i];
//			mp[pre[i]]=i;
//		}
//		for(int i=1;i<=n;i++){
//			if(mp.find(pre[i]^b.back())!=mp.end()){
//				cout<<"Yes\n";
//				for(int i=1;i<=n-m;i++){
//					cout<<"1 ";
//				}
//				return;
//			}
//		}
//		cout<<"No\n";
//		return;
//	}
	int k=n-m;
	for(int s=0;s<(1<<k);s++){
		c=a;
		for(int i=0;i<k;i++){
			if(s&(1<<i)){
				x=c.front();
				c.pop_front();
				x^=c.front();
				c.pop_front();
				c.push_back(x);
			}else{
				x=c.back();
				c.pop_back();
				x^=c.back();
				c.pop_back();
				c.push_front(x);
			}
		}
		auto i1=c.begin(),i2=b.begin();
		while(i1!=c.end()){
			if(*i1!=*i2)break;
			++i1;++i2;
		}
		if(i1==c.end()){
			cout<<"Yes\n";
			for(int i=0;i<k;i++){
				if(s&(1<<i)){
					cout<<"1 ";
				}else{
					cout<<"2 ";
				}
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
//	init();
//	cout<<67*inv(112)%mod<<"\n";
//	cout<<15*inv(56)%mod<<"\n";
//	cout<<15*inv(112)%mod<<"\n";
	int t;
	cin>>cid>>t;
	while(t--)work();
}
/*
0101 101
 1
  0 
   1
 10
  01
0
01
010
0101
*/
