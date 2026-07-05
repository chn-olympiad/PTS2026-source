#include "starmap.h"

#include<bits/stdc++.h>

using namespace std;

#define rep(i,s,t) for(long long i=(s);i<=(t);++i) 
#define per(i,t,s) for(long long i=(t);i>=(s);--i)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mtp make_tuple
#define fi first
#define se second
#define db cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n' 
#define debug cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n' 

template<typename T> void _fpr(T v){cerr<<v<<'\n';} 
template<typename T,typename... Args> void _fpr(T v,Args... args){cerr<<v<<' ';_fpr(args...);}
#define fpr(...) cerr<<"[on line "<<__LINE__<<"] ",_fpr(__VA_ARGS__)

bool Mst;

using LL = long long;
using LD = long double;
using pii = pair<int,int>;
using tiii = tuple<int,int,int>;
using vi = vector<int>;

int all_c;

const int N=510;

vi e[N];

int du[N];

void init(int c, int t) {
    all_c=c;
}

bool sd[N][N];

int ssn,dfn[N];

stack<int> st;

void euler(int cu)
{
	dfn[cu]=1;
	rep(nex,1,ssn)
	{
		if(nex==cu) continue;
		if(!sd[cu][nex])
		{
			sd[cu][nex]=sd[nex][cu]=true;
			euler(nex);
		}
	}
	st.emplace(cu);
}

void solve_oth(int n, int m, int k, int p)
{
	vi vt;
	if(n%2==0)
	{
		rep(i,1,n) if(du[i]%2==0) vt.eb(i);
	}
	else
	{
		rep(i,1,n) if(du[i]%2==1) vt.eb(i);
	}
//	if(vt.size()%2!=0)
//	{
//		cerr<<"w-----\n";
//	}
//	fpr("------");
	for(int i=1;i<vt.size();i+=2)
	{
		int x=vt[i-1],y=vt[i];
		if(sd[x][y])
		{
			sd[x][y]=sd[y][x]=false;
			--du[x],--du[y];
		}
		else
		{
			sd[x][y]=sd[y][x]=true;
			++du[x],++du[y];
//			fpr(x,y);
		}
	}
//	fpr("------");
//	fpr(vt.size());
	rep(i,1,n)
	{
		du[i]=0;
		rep(j,1,n) if(!sd[i][j]&&i!=j) ++du[i];
		if(du[i]%2==1) cerr<<"w-------\n"; 
	}
//	fpr("------");
//	rep(i,1,n) rep(j,1,n)
//	{
//		if(i!=j && i<j && !sd[i][j]) fpr(i,j);
//	}
//	int cnt=0;
	rep(rt,1,n)
	{
		if(dfn[rt]) continue;
		euler(rt);
		vi mem;
		while(!st.empty()) 
		{
			mem.eb(st.top());
			st.pop(); 
		}
		vector<int> askvt(3);
//		for(auto o:mem) cerr<<o<<' ';cerr<<'\n';
		rep(i,2,int(mem.size())-1)
		{
			if(mem[i-1]!=mem[0] && mem[i]!=mem[0])
			{
				askvt[0]=mem[0];
				askvt[1]=mem[i-1];
				askvt[2]=mem[i];
//				fpr(askvt[0],askvt[1],askvt[2]);
//				invert(askvt);
//				++cnt;
//				cerr<<cnt<<'\n';
			}
		}
	}
//	fpr("------");
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	
//	fpr("aaa");
	
	ssn=n;
	
	rep(i,1,n) du[i]=0;
	rep(i,1,n) dfn[i]=0;
	rep(i,1,n) e[i].clear(),e[i].shrink_to_fit();
	rep(i,1,n) rep(j,1,n) sd[i][j]=false;
	while(!st.empty()) st.pop();
		
	rep(i,1,m)
	{
		int x=u[i-1];
		int y=v[i-1];
		e[x].eb(y),e[y].eb(x);
		sd[x][y]=sd[y][x]=true;
		++du[x],++du[y];
	}
	
	int report_ans=0;
	
	if(k%4==2)
	{
		report_ans=n*(n-1)/2;
	}
	else if(k%4==3)
	{
		if(n%2==0)
		{
			int cnt=0;
			rep(i,1,n) if(du[i]%2==0)
			{
				++cnt;
			}
//			if(cnt&1) cerr<<"w-----\n";
			report_ans=n*(n-1)/2-cnt/2;
		}
		else
		{
			int cnt=0;
			rep(i,1,n) if(du[i]%2==1)
			{
				++cnt;
			}
//			if(cnt&1) cerr<<"w-----\n";
			report_ans=n*(n-1)/2-cnt/2;
		}
	}
	else if(k%4==0) 
	{
		int ans=n*(n-1)/2;
		if(ans%2!=m%2) --ans;
		report_ans=ans;
	}
	else
	{
		//k%4==1
		if(n%2==0)
		{
			int cnt=0;
			rep(i,1,n) if(du[i]%2==0)
			{
				++cnt;
			}
//			if(cnt&1) cerr<<"w-----\n";
			int ans=n*(n-1)/2-cnt/2;
			if(ans%2==m%2) report_ans=ans;
			else
			{
				if(cnt==0) report_ans=ans-3;
				else report_ans=ans-1;
			}
		}
		else
		{
			int cnt=0;
			rep(i,1,n) if(du[i]%2==1)
			{
				++cnt;
			}
//			if(cnt&1) cerr<<"w-----\n";
			int ans=n*(n-1)/2-cnt/2;
			if(ans%2==m%2) report_ans=ans;
			else
			{
				if(cnt==0) report_ans=ans-3;
				else report_ans=ans-1;
			}
		}
	}
	
	report(report_ans);
	
//	if(all_c>=5&&all_c<=7)
//	{
//		solve_oth(n,m,k,p);
//	}
}
