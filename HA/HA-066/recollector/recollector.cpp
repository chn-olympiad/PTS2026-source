#include <bits/stdc++.h>
using namespace std;
long long n,mod=998244353;
vector<int> mp[6000];
int fa[6000];
long long u[5005][5005][2],anss[2];
long long bl[6000][2];//该点向下的重链期望长度 
long long el[6000][2];//自己为重孩子的概率 
long long qpow(long long x,long long y){
	long long ans=1;
	while(y){
		if(y&1){
			ans*=x;
			ans=ans%mod;
		}
		y=y>>1;
		x=x*x;
		x=x%mod;
	}
	return ans;
}
long long chu(long long x,long long y){
	//cout<<qpow(y,mod-2)<<"  ";
	return x*qpow(y,mod-2)%mod;
}
void A(int x){
	//cout<<"X:"<<x<<"\n";
	long long t[2]={0,1};
	for(int i:mp[x]){
		
		if(i==fa[x]){
			continue;
		}
		fa[i]=x;
		//cout<<"I:"<<i<<' ';
		if(mp[i].size()==1){
			//cout<<"E";
			bl[i][0]=1;
			bl[i][1]=1;
			t[0]+=t[1];
			//fa[i]=x;
		}else{
			A(i);
			long long tt=t[1];
			t[1]*=bl[i][1];
			t[1]%=mod;
			t[0]*=bl[i][1];
			//bl[i][1]=t[1];
			t[0]%=mod;
			t[0]=(t[0]+bl[i][0]*tt)%mod;
		}
	}
	for(int i:mp[x]){
		if(fa[x]==i){
			continue;
		}
		el[i][0]=(bl[i][0]*t[1])%mod;
		el[i][1]=(bl[i][1]*t[0])%mod;
		long long t2[2]={0,1};
		t2[0]=(el[i][0]*bl[i][0])%mod;
		t2[1]=(el[i][1]*bl[i][1])%mod;
		
		
		bl[x][0]=(bl[x][0]*t2[1])%mod;
		bl[x][0]=(bl[x][0]+bl[x][1]*t2[0])%mod;
		bl[x][1]=(bl[x][1]*t2[1])%mod;
		//cout<<"I:"<<i<<" bl: "<<bl[i][0]<<" / "<<bl[i][1]<<" el: "<<el[i][0]<<" / "<<el[i][1]<<"\n";
	}
	bl[x][0]=(bl[x][0]+bl[x][1])%mod;
}
void B(int x,int d){
	
	if(x!=1){
		long long t[2]={0,1};
		for(long long i=0;i<d;i++){
			long long t2[2]={el[x][0],el[x][1]};
			t2[0]=(t2[0]*((u[fa[x]][i][1]-u[fa[x]][i][0]+mod)%mod)*(i+1))%mod;
			t2[1]=(t2[1]*u[fa[x]][i][1])%mod;
			t[0]=(t[0]*t2[1])%mod;
			t[0]=(t[0]+t[1]*t2[0])%mod;
			t[1]=(t[1]*t2[1])%mod;
		}
		for(long long i=0;i<d;i++){
			long long t2[2]={el[x][0],el[x][1]};
			t2[0]=(t2[1]-t2[0]+mod)%mod;
			t2[0]=(t2[0]*((u[fa[x]][i][1]-u[fa[x]][i][0]+mod)%mod)*i)%mod;
			t2[1]=(t2[1]*u[fa[x]][i][1])%mod;
			t[0]=(t[0]*t2[1])%mod;
			t[0]=(t[0]+t[1]*t2[0])%mod;
			t[1]=(t[1]*t2[1])%mod;
		}
		anss[0]=(anss[0]*t[1])%mod;
		anss[0]=(anss[0]+anss[1]*t[0])%mod;
		anss[1]=(anss[1]*t[1])%mod;
		for(long long j=0;j<d;j++){
			long long t[2]={el[x][0],el[x][1]};
			t[0]=(t[0]*u[fa[x]][j][0])%mod;
			t[1]=(t[1]*u[fa[x]][j][1])%mod;
			u[x][j+1][0]=t[0];
			u[x][j+1][1]=t[1];
			//cout<<x<<' '<<j+1<<"  "<<u[x][j+1][0]<<" / "<<u[x][j+1][1]<<endl;
		}
		for(long long j=0;j<d;j++){
			long long t[2]={el[x][0],el[x][1]};
			t[0]=(t[1]-t[0]+mod)%mod;
			t[0]=(t[0]*u[fa[x]][j][0])%mod;
			t[1]=(t[1]*u[fa[x]][j][1])%mod;
			u[x][j][0]+=t[0];
			u[x][j][1]+=t[1];
			u[x][j][0]%=mod;
			u[x][j][1]%=mod; 
		}
	}else{
		u[1][0][0]=1;
		u[1][0][1]=1;
	}
	for(int i:mp[x]){
		if(fa[x]!=i){
			B(i,d+1);
		}
	}
	
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	
	while(T--){
		cin>>n;
		anss[0]=0;
		anss[1]=1;
		for(int i=0;i<=n;i++){
			bl[i][1]=1;
			bl[i][0]=0;
			el[i][1]=1;
			el[i][0]=0;
			//B[i]=0;
			mp[i].clear();
			fa[i]=0;
			for(int j=0;j<=n;j++){
				u[i][j][0]=0;
				u[i][j][1]=1;
			}
		}
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			mp[x].push_back(y);
			mp[y].push_back(x);
		}
		A(1);
		B(1,1);
		cout<<chu(anss[0],anss[1])%mod<<endl;
	}
	return 0;
}


/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/





