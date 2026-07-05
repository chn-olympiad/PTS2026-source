#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int N, M, K, P;
void init(int c, int t) {
	return;
}
bitset <505> g[505], tmp;
inline int calc(int l){
	for(int i=l+1; i<=N; i++)g[i][l]=0;
	M=0;
	for(int i=l+1; i<=N; i++)M+=g[i].count();M/=2;
	// M-=g[l].count();
	if(K%2==0){
		int ans=(N-l)*(N-l-1)/2;
		for(int i=l+1; i<=N; i++)if(g[l][i])g[i][l]=1;
		// report(n*(n-1)/2);
		if(K*(K-1)/2%2==0&&(ans-M)%2)return(ans-1);
		else return(ans);
	}
	else{
		int ans=(N-l)*(N-l-1);
		for(int i=l+1; i<=N; i++)ans-=(g[i].count()%2!=(N-l-1)%2);
		for(int i=l+1; i<=N; i++)if(g[l][i])g[i][l]=1;
		ans/=2;
		if(K*(K-1)/2%2==0&&(ans-M)%2)return(ans-1-(2*(ans==(N-l)*(N-l-1)/2)));
		else return(ans);
	}
}
int G[25], rans, flg;
vector <int> R;
void SA(){
	int sum=M*2;
	vector <int> op;
	for(double T=2000; T>=0.1; T*=0.98){
		int p=R[rand()%R.size()];
		int tsum=sum;
		for(int i=1; i<=N; i++)if(p&(1<<(i-1))){
			tsum-=__builtin_popcount(G[i]);
			G[i]^=(p^(1<<(i-1)));
			tsum+=__builtin_popcount(G[i]);
		}
		if(tsum>sum||exp((tsum-sum)/2/T)>=rand()*1.0/RAND_MAX){
			op.push_back(p);
			sum=tsum;
		}
		else{
			// T/=0.98;
			for(int i=1; i<=N; i++)if(p&(1<<(i-1))){
				G[i]^=(p^(1<<(i-1)));
			}
		}
		if(sum==rans*2){
			// cout<<"!!!\n";
			// for(int i=1; i<=N; i++)cout<<G[i]<<' ';
			// cout<<'\n';
			for(auto y:op){
				// cout<<y<<'\n';
				vector <int> vv;
				for(int i=1; i<=N; i++)if(y&(1<<(i-1)))vv.push_back(i);
				invert(vv);
			}
			flg=1;return;
		}
	}
	// cout<<sum/2<<' '<<op.size()<<'\n';
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	srand(time(0));
	N=n, M=m, K=k, P=p;
	// cout<<n<<' '<<m<<' '<<k<<' '<<p<<'\n';
	for(int i=0; i<=n+2; i++)g[i].reset();
	for(int i=0; i<m; i++)g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	rans=calc(0);
	report(rans);
	// cout<<rans<<endl;
	if(k==3){
		for(int i=1; i<=n; i++){
			// cout<<i<<endl;
			vector <int> vv;
			for(int j=1; j<=n; j++)if(i!=j&&!g[i][j])vv.push_back(j);
			for(int j=0; j+1<vv.size(); j+=2){
				invert({i,vv[j],vv[j+1]});
				g[i][vv[j]].flip();g[i][vv[j+1]].flip();g[vv[j]][i].flip();g[vv[j]][vv[j+1]].flip();g[vv[j+1]][vv[j]].flip();g[vv[j+1]][i].flip();
			}
		}
		int res=0;
		for(int i=1; i<=n; i++)res+=g[i].count();
		// cout<<res/2<<'\n';
		return;
	}
	if(n<=8){
		R.clear();
		for(int i=0; i<(1<<n); i++)if(__builtin_popcount(i)==K)R.push_back(i);
		flg=0;
		for(int tim=1; tim<=100000; tim++){
			memset(G,0,sizeof G);
			for(int i=0; i<m; i++)G[u[i]]|=(1<<(v[i]-1)), G[v[i]]|=(1<<(u[i]-1));
			SA();
			// if(flg){
			// 	cout<<tim<<endl;
			// 	break;
			// }
		}
	}
}
