#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
void init(int c,int y){
	return;
}
namespace sub1{
	const int inf = 100000000;
	int cnt = 0;
	int B[205];
	bitset<180>x[205];
	bitset<180>s[205];
	bool in[205];
	int tot = 0;
	int id[20][20];
	int n,m,k,p;
	bool xx[405];
	void work(int S){
		vector<int>p;
		for(int i = 1;i<=n;i++)if(S>>(i-1)&1)p.push_back(i);
		invert(p);
	}
	void ins(bitset<180>cur,int S){
		bitset<180>nw;nw.reset();
		for(int i = tot;i>=1;i--){
			if(cur[i] == 1){
				if(!in[i]){
					in[i] = 1;
					x[i] = cur;
					++cnt;
					B[cnt] = S;
					s[i] = nw;
					s[i][cnt] = 1;
	//				cout <<"  ++ " << i << " " << S << endl;
					break;
				}else{
					cur^=x[i];
					nw^=s[i];
				}
			}
		}
	}
	int cc = 0,pos[205];
	int dp[(1<<18)+5],S[205],vv[205],tmp[(1<<18)+5];
	bool ch[155][(1<<18)+5];
	int d[205];
	void Gauss(){
		for(int i = tot;i>=1;i--){
			if(!in[i])continue;
			for(int j = i+1;j<=tot;j++){
				if(x[j][i]){
					x[j]^=x[i];
					s[j]^=s[i];
				}
			}
		}
	//	for(int i = 1;i<=tot;i++){
	//		if(!in[i])continue;
	//		for(int j = 1;j<=tot;j++){
	//			cout << x[i][j];
	//		}
	//		cout << endl;
	//	}
	//	cout <<" ---- " << endl;
	//	for(int i = 1;i<=tot;i++){
	//		if(!in[i])continue;
	//		for(int j = 1;j<=tot;j++){
	//			cout << x[i][j];
	///		}
	//		cout << endl;
	//	}
		cc = 0;
		for(int i = 1;i<=tot;i++)if(!in[i]){
			pos[cc] = i;
			d[i] = cc;
			++cc;
		}
		for(int i = 1;i<=tot;i++)S[i] = 0;
		for(int i = 1;i<=tot;i++){
			if(!in[i])continue;
			for(int j = 1;j<=tot;j++){
				if(x[i][j]){
					if(!in[j]){
	//					cout << " >> " << i << " " << j << " " << d[j] << endl;
						S[i]|=1<<d[j];
					}else{
	//					assert(j == i);
					}
				}
			}
		}
	//	cout << " ?? " << cc << endl;
		for(int i = 0;i<(1<<cc);i++)dp[i] = -inf;
		dp[0] = 0;
		for(int i = 1;i<=tot;i++){
			if(!in[i])continue;
			int f = 1;
			if(xx[i])f = -1;
			for(int j = 0;j<(1<<cc);j++)tmp[j]=  -inf;
			for(int j = 0;j<(1<<cc);j++){
				tmp[j^S[i]] = max(tmp[j^S[i]],dp[j]+f);
			}
			for(int j = 0;j<(1<<cc);j++){
				if(tmp[j]>dp[j])ch[i][j] = 1,dp[j] = tmp[j];
				else ch[i][j] = 0;
			}
	//		cout << " !!! " << i << " "<< f << " " << S[i] << endl;
	//		for(int j = 0;j<(1<<cc);j++)cout <<((dp[j]<-100)?-100:dp[j]) << " ";cout << endl;
	//		cout << " >> ||" << f << " " << dp[0] << " " << S[i] << endl;
		}
		int mx = -inf,p = -1;
		for(int i = 0;i<(1<<cc);i++){
			int sum = 0;
			for(int j = 0;j<cc;j++){
				if(!(i>>j&1))continue;
				if(xx[pos[j]])--sum;
				else ++sum;
			}
			if(dp[i]+sum>mx)mx = dp[i]+sum,p = i;
		}

		for(int i = 1;i<=tot;i++)if(xx[i])++mx;
	//	cout << " >> " << mx << " " << p << endl;
		bitset<180>ss,xxx;ss.reset(),xxx.reset();
		for(int i = tot;i>=1;i--){
			if(!in[i])continue;
			if(ch[i][p]){
				p ^= S[i];
				ss ^= s[i];
				xxx ^= x[i];
			}
		}
		for(int i = 1;i<=tot;i++)if(xx[i])xxx[i]=xxx[i]^1;
		assert(xxx.count() == mx);
		report(mx);
		vector<int>op;
		for(int i = 1;i<=tot;i++){
			if(ss[i]){
				op.push_back(B[i]);
			}
		}
		for(auto S:op)work(S);
	}

	void work(int nn,int mm,int kk,int pp,vector<int>uu,vector<int>vv){
		n = nn,m = mm,k = kk,p = pp;
		tot = 0;cnt = 0;
		for(int i = 1;i<=n;i++)for(int j = i+1;j<=n;j++)id[i][j] = id[j][i] = ++tot;
		for(int i = 1;i<=tot;i++)x[i].reset(),s[i].reset(),B[i] = 0;
		for(int i = 0;i<=tot;i++)in[i] = 0;
		memset(xx,0,sizeof(xx));
		for(int i = 0;i<uu.size();i++){
			xx[id[uu[i]][vv[i]]] = 1;
		}
		for(int i = 0;i<(1<<n);i++){
			if(__builtin_popcount(i) != kk)continue;
			bitset<180>cur;cur.reset();
			for(int j = 1;j<=n;j++){
				for(int k = j+1;k<=n;k++){
					if((i>>(j-1)&1) and (i>>(k-1)&1)){
						cur[id[j][k]] = 1;
					}
				}
			}
			ins(cur,i);
		}
	//	cout << " ? " << n << " " << k << endl;
	//	assert(tot-cnt<=n);
		Gauss();
	}
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	if(n<=18){sub1::work(n,m,k,p,u,v);return;}
	report(n*(n-1)/2);
}
/*

g++ grader.cpp starmap.cpp -o qwq -std=gnu++14 -fsanitize=address,undefined

g++ grader_T2.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

*/