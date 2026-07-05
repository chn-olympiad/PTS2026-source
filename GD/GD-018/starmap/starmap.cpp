#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v) {
//	cerr<<"RECIEVE CALLING "<<n<<' '<<m<<' '<<k;
	vector<vector<int>>G(n+1,vector<int>(n+1));
	for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
    if(k==2){
    	report(n*(n-1)>>1);
    	for(int i=1;i<=n;i++){
    		for(int j=i+1;j<=n;j++){
    			if(!G[i][j])invert({i,j});
			}
		}
	}
	else if(k==3){
		vector<int>deg(n+1,!(n&1));
		for(int i=0;i<m;i++){
			deg[u[i]]^=1,deg[v[i]]^=1;
		}
		basic_string<int>odd;
		for(int i=1;i<=n;i++)if(deg[i])odd+=i;
		for(int i=0;i<odd.size();i+=2){
			G[odd[i]][odd[i+1]]^=1;
		}
		report(n*(n-1)-odd.size()>>1);
		for(int i=1;i<=n;i++){
			basic_string<int>ps;
			for(int j=i+1;j<=n;j++){
				if(!G[i][j])ps+=j;
			}
			int L=ps.size();
			for(int p=1;p<L;p+=2){
				invert({i,ps[p],ps[p-1]});
				G[ps[p-1]][ps[p]]^=1;
			}
		}
	}
	else{
//		cerr<<"-";
		function<void(const vector<int>&)>try_invert=[&p](const vector<int>&s){if(p)invert(s),p--;};
		function<void(const vector<int>&)>invertp=[&](const vector<int>&s){
			try_invert(s);
			for(int x:s)for(int y:s)if(x^y)G[x][y]^=1;
		};
		int oc=!(k&1),soc=(k%4>1);
		vector<int>deg(n+1,!(n&1));
		for(int i=0;i<m;i++){
			deg[u[i]]^=1,deg[v[i]]^=1;
		}
//		cerr<<"-";
		queue<int>odd;
		for(int i=1;i<=n;i++)if(deg[i])odd.push(i);
		int ans=n*(n-1)>>1;
		if(!oc)ans-=odd.size()>>1;
		if(!soc&&((ans^m)&1))ans-=k%4==1&&odd.empty()?3:1;
//		cerr<<n<<' '<<m<<' '<<k<<' '<<odd.size()<<' '<<ans<<'\n';
		report(ans);
//		cerr<<"REPORT";
		vector<int>id(n+1);
		for(int i=1;i<=n;i++)id[i]=i;
//		cerr<<"-";
//		cerr<<ans<<":"<<odd.size()<<'\n';
		if(k%4==3&&(((n*(n-1)>>1)^(m+(odd.size()>>1)))&1)){
			vector<int>C;
			for(int i=1;i<=k;i++)C.push_back(i);
			invertp(C);
		}
		if(oc==1){
			int cnt=0;
			vector<int>T;
			while(odd.size()>=k){
//				cerr<<odd.size()<<"->";
				for(int i=1;i<=k;i++)T.push_back(odd.front()),odd.pop();
//				cerr<<odd.size()<<"|"<<T.size()<<"|"<<k<<'\n';
				invertp(T);
				T.clear();
				cnt++;
			}
			while(odd.size()){
				int x=odd.front(),y=(odd.pop(),odd.front());odd.pop();
				vector<int>C;
				for(int i=1,cnt=1;cnt<k;i++){
					if(i!=x&&i!=y){
						cnt++;
						C.push_back(i);
					}
				}
				C.push_back(x);
				invertp(C);
				C.back()=y;
				invertp(C);
			}
			if(k%4==2&&((cnt^ans^m)&1)){
				vector<int>A={1,2},B={2,3},C={1,3};
				for(int i=4;i<=k+1;i++)A.push_back(i);
				for(int i=4;i<=k+1;i++)B.push_back(i);
				for(int i=4;i<=k+1;i++)C.push_back(i);
				invertp(A);
				invertp(B);
				invertp(C);
				for(int v=4;v<=k+1;v+=2){
					vector<int>C;
					for(int i=1,cnt=1;cnt<k;i++){
						if(i!=v&&i!=v+1){
							cnt++;
							C.push_back(i);
						}
					}
					C.push_back(v);
					invertp(C);
					C.back()++;
					invertp(C);
				}
			}
		}
		else if(odd.size()){
			int x=odd.front(),y=(odd.pop(),odd.front());odd.pop();
			while(odd.size()){
				int x=odd.front(),y=(odd.pop(),odd.front());odd.pop();
				G[x][y]^=1;G[y][x]^=1;
			}
			G[x][y]^=1;
			swap(id[x],id[n]);swap(id[y],id[n-1]);
		}
//		cerr<<"-";
		function<void(int,int,int,int)>cycle=[&](int a,int b,int x,int y){
			vector<int>T;
			for(int i=1,cnt=2;cnt<k;i++){
				if(i!=a&&i!=b&&i!=x&&i!=y){
					T.push_back(i);
					cnt++;
				}
			}
			T.push_back(x);T.push_back(a);
			try_invert(T);
			T[k-1]=b;
			try_invert(T);
			T[k-2]=y;
			try_invert(T);
			T[k-1]=a;
			try_invert(T);
			for(int p:{a,b})for(int q:{x,y})G[p][q]^=1,G[q][p]^=1;
		};
//		cerr<<"-";
		for(int i=1;i<=n-3;i++){
			basic_string<int>ps;
			for(int j=i+1;j<=n;j++){
				if(!G[id[i]][id[j]])ps+=j;
			}
			int L=ps.size();
			for(int p=1;p<L;p+=2){
				int ex=i+1;
				while(ex==ps[p]||ex==ps[p-1])ex++;
				cycle(id[i],id[ex],id[ps[p]],id[ps[p-1]]);
			}
		}
//		cerr<<"-";
		if(k%4==0&&!G[n-2][n-1]){
			vector<int>A={n-1,n-2},B={n-2,n};
			for(int i=1;i<=k-2;i++)A.push_back(i);
			for(int i=1;i<=k-2;i++)B.push_back(i);
			try_invert(A);
			try_invert(B);
			for(int p=1;p<k-2;p+=2){
				cycle(n-1,n,p,p+1);
			}
		}
//		cerr<<"-\n";
	}
}
