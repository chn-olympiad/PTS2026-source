// 华风夏韵，洛水天依！
// 天依宝宝可爱！

#include "perm.h"
#include<bits/stdc++.h>
//#define int long long
#define il inline
#define rep(i,a,b) for(int i=(a),i##_END=(b);i<=i##_END;++i)
#define rpe(i,a,b) for(int i=(a),i##_END=(b);i>=i##_END;--i)
#define pii pair<int,int>
#define st first
#define nd second
#define mp make_pair
#define pb push_back

using namespace std;
bool mem_bg;

const int N=3e4+5,M=6e5+5,V=6e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,0,0,1,-1,1,1,-1,-1},dy[10]={0,1,-1,0,0,1,-1,1,-1};
int __T=1,test_id;

// === / 机械的心率带动血肉的共鸣 / ===

vector <int> ans;

namespace _bf // 15pts on 9:50
{
	const int N1=25;
	int f[N1][N1],a[N],n;
	bitset <64> vis;
	
	il bool check()
	{
		int tmp; bool ok=1;
		rep(l,0,n-1)
		{
			tmp=0,vis=0;
			rep(r,l,n-1)
			{
				vis[a[r]]=1;
				if(a[r]==tmp) while(vis[tmp]) ++tmp;
				if(tmp^f[l][r]) {ok=0; break;}
			}
			if(!ok) break;
		}
		return ok;
	}
	
	il void solve(int _n)
	{
		n=_n;
		rep(l,0,n-1) rep(r,l,n-1) f[l][r]=query(l,r);
		a[0]=f[1][n-1],a[n-1]=f[0][n-2];
		
		set <int> se; rep(i,0,n-1) se.insert(i);
		se.erase(a[0]),se.erase(a[n-1]);
		rep(i,1,n-2) a[i]=*se.begin(),se.erase(se.begin());
		
		do
		{
			if(check()) break;
		} while(next_permutation(a+1,a+n-2+1));
		
		rep(i,0,n-1) ans.pb(a[i]);
	}
}

namespace _sub_A // 10pts on 10:09
{
	int n,a[N],f[N];
	 
	il void solve(int _n)
	{
		n=_n;
		a[0]=0,f[0]=1;
		rep(i,1,n-2) f[i]=query(0,i),a[i]=-1;
		f[n-1]=n,a[n-1]=-1;
		
		int j=1;
		rep(i,1,n-1) if(f[i]^f[i-1])
		{
			a[i]=f[i-1];
			rep(x,f[i-1]+1,f[i]-1)
			{
				while(a[j]>=0) ++j;
				a[j]=x,++j;
			}
		}
		rep(i,0,n-1) a[i]<0&&(a[i]=n-1);
		
		ans.clear();
		rep(i,0,n-1) ans.pb(a[i]);
	}
}

namespace _sub_B // 7.5pts on 10:28
{
	int n,a[N];
	
	map <pii,int> s;
	il int qry(int l,int r)
	{
		if(s.find(mp(l,r))!=s.end()) return s[mp(l,r)];
		else return s[mp(l,r)]=query(l,r);
	}
	 
	il void solve(int _n)
	{
		n=_n;
		rep(i,0,n+1) a[i]=0;
		s.clear();
		
		int p;
		{
			int l=0,r=n-1,mid;
			while(l<r) mid=l+r>>1,qry(0,mid)?(r=mid):(l=mid+1);
			p=l;
		}
		
		a[p]=0;
		int l=p,r=p;
		rep(i,1,n-1)
		{
			if(l==0) a[++r]=i;
			else if(r==n-1) a[--l]=i;
			else
			{
				if(qry(l-1,r)==i) a[++r]=i;
				else a[--l]=i;
			}
		}
		
		ans.clear();
		rep(i,0,n-1) ans.pb(a[i]);
	}
}

namespace _qwq
{
	int n,a[N],f[N];
	
	map <pii,int> s;
	il int qry(int l,int r)
	{
		if(s.find(mp(l,r))!=s.end()) return s[mp(l,r)];
		else return s[mp(l,r)]=query(l,r);
	}
	
	il void solve(int _n)
	{
		n=_n; rep(i,0,n+1) a[i]=-1,f[i]=0;
		s.clear();
	
		int p;
		{
			int l=0,r=n-1,mid;
			while(l<r) mid=l+r>>1,qry(0,mid)?(r=mid):(l=mid+1);
			p=l;
		}
		
		a[p]=0;
		a[0]=qry(1,n-1),a[n-1]=qry(0,n-2);
		set <int> se; 
		
		int mx=min(a[0],a[n-1]),now=1,np,L=p,R=p,nxt;
		while(L^0&&R^n-1)
		{
			np=-1;
			if(now==mx)
			{
				if(now==a[n-1])
				{
					np=n-1;
					nxt=qry(L,np);
					rep(i,R+1,np-1) se.insert(i);
					rep(i,now+1,nxt-1) a[*se.begin()]=i,se.erase(se.begin());
					a[np]=now,R=np,now=nxt;
				}
				else
				{
					np=0;
					nxt=qry(np,R);
					rep(i,np+1,L-1) se.insert(i);
					rep(i,now+1,nxt-1) a[*se.begin()]=i,se.erase(se.begin());
					a[np]=now,L=np,now=nxt;
				}
				break;
			}
			
			if(qry(0,R)==now) // on the right
			{
				int l=R+1,r=n-1,mid;
				while(l<r) mid=l+r>>1,qry(L,mid)^now?(r=mid):(l=mid+1);
				np=l;
				
				nxt=qry(L,np);
				rep(i,R+1,np-1) se.insert(i);
				rep(i,now+1,nxt-1) a[*se.begin()]=i,se.erase(se.begin());
				
				a[np]=now,R=np,now=nxt;
			}
			
			else // on the left
			{
				int l=0,r=L-1,mid;
				while(l<r) mid=l+r+1>>1,qry(mid,R)^now?(l=mid):(r=mid-1);
				np=r;
				
				nxt=qry(np,R);
				rep(i,np+1,L-1) se.insert(i);
				rep(i,now+1,nxt-1) a[*se.begin()]=i,se.erase(se.begin());
				
//				cout<<"LEFT : "<<L<<','<<R<<" | "<<"np = "<<np<<" , now = "<<now<<" , nxt = "<<nxt<<'\n';
				
				a[np]=now,L=np,now=nxt;
			}
		}
		
		// qwqwqwqwqwwqqwq
//		ans.clear();
//		rep(i,0,n-1) ans.pb(a[i]);
//		return;

//		cout<<"L = "<<L<<" , R = "<<R<<'\n';
		
		if(L==0)
		{
			f[R]=now;
			rep(i,R+1,n-2) f[i]=qry(0,i),a[i]=-1;
			f[n-1]=n;
			
			int j=1;
			rep(i,R+1,n-1) if(f[i]^f[i-1])
			{
				a[i]=f[i-1];
				rep(x,f[i-1]+1,f[i]-1)
				{
					while(a[j]>=0) ++j;
					a[j]=x,++j;
				}
			}
			rep(i,0,n-1) a[i]<0&&(a[i]=n-1);
		}
		
		else
		{
			f[L]=now;
			rep(i,1,L-1) f[i]=qry(i,n-1),a[i]=-1;
			f[0]=n;
			
			int j=n-1;
			rpe(i,L-1,1) if(f[i]^f[i+1])
			{
				a[i]=f[i+1];
				rep(x,f[i+1]+1,f[i]-1)
				{
					while(a[j]>=0) --j;
					a[j]=x,--j;
				}
			}
			rep(i,0,n-1) a[i]<0&&(a[i]=n-1);
		}
		
		ans.clear();
		rep(i,0,n-1) ans.pb(a[i]);
	}
}

bool mem_ed;
void init(int c, int t)
{
//	fprintf(stderr,"memory = %.3lf MB\n",abs(&mem_bg-&mem_ed)/1048576.);
	__T=t,test_id=c;
    return;
}

std::vector<int> perm(int n)
{
	ans.clear();
	if(1<=test_id&&test_id<=3) _bf::solve(n);
	else if(9<=test_id&&test_id<=10) _sub_A::solve(n);
	else if(11<=test_id&&test_id<=12) _sub_B::solve(n);
	else _qwq::solve(n);
	
	return ans;
	
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
}

// TeamA$2026SX_Day2*AC~
// 我去交互题，这么好玩的吗。
// 乱搞写不出来了没时间了不写了，快 3h 了已经 
