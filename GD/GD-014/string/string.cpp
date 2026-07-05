#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<queue>
#define INF 1000000000
using namespace std;
int cid,TT,n,k;
pair<int,int> to[211][211][2];
int LCP[211][211];
char S[211];
pair<string,int> suf[211];
int f[2111][151][151][2];
struct LAS
{
	short a;
	unsigned char b,c;
	bool d;
	bool e;
	bool operator <(LAS B) const
	{
		if(a!=B.a) return a<B.a;
		if(b!=B.b) return b<B.b;
		if(c!=B.c) return c<B.c;
		return d<B.d;
	}
}las[2111][151][151][2];
bool vis[2111][151][151][2];
int getlcp(string a,string b)
{
	for(int i=0;i<min(a.size(),b.size());i++)
	{
		if(a[i]!=b[i]) return i;
	}
	return min(a.size(),b.size());
}
int cal(int lcp,int l)
{
	if(lcp==n) return n-1;
	else if(S[lcp+1]=='1') return l;
	else return lcp;
}
priority_queue <pair<int,LAS> > Q;
void tomin(int &x,LAS now,int y,LAS laAs)
{
	if(x>y)
	{
		las[now.a][now.b][now.c][now.d]=laAs;
		Q.push({-y,now});
	}
	x=min(x,y);
}
namespace BAOLI
{
	int l;
	char T[211];
	bool ans;
	int calc()
	{
		int ret=0;
		bool hv=0;
	//	cerr<<T+1<<"\n";
		for(int i=l;i>=1;i--)
		{
			int lcp=0;
			while(lcp<n&&i+lcp<=l&&S[lcp+1]==T[i+lcp]) lcp++;
			if(lcp==n) ret+=n-1;
			else if(i+lcp>l||S[lcp+1]>T[i+lcp]) ret+=l-i+1;
			else ret+=lcp;
			if(lcp==n) hv=1;
	//		cerr<<i<<" "<<lcp<<" "<<ret<<"\n";
		}
		if(!hv) return -1;
		return ret;
	}
	void dfs(int w)
	{
		if(w==l+1)
		{
			if(calc()==k)
			{
				ans=1;
				return ;
			}
			return;
		}
		T[w]='0';
		dfs(w+1);
		if(ans) return;
		T[w]='1';
		dfs(w+1);
	}
	void work()
	{
		ans=0;
		for(l=1;l<=15;l++)
		{
			dfs(1);
			if(ans)
			{
				for(int i=1;i<=l;i++)
				{
					cout<<T[i];
				}
				cout<<"\n";
				break;
			}
		}
		if(!ans)
		{
			cout<<"Impossible\n";
		}
	}
}
signed main()
{
//	freopen("string1.in","r",stdin);
//	freopen("string.out","w",stdout);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>cid>>TT;
	while(TT--)
	{
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			cin>>S[i];
		}
		if(cid<=3&&cid!=0)
		{
			BAOLI::work();
			continue;
		}
		for(int i=1;i<=n;i++)
		{
			suf[i]={"",i};
			for(int z=i;z<=n;z++)
			{
				suf[i].first+=S[z];
			}
		}
		for(int i=1;i<=n;i++)
		{
			string now="";
			for(int z=i;z<=n;z++)
			{
				now+=S[z];
				LCP[i][z-i+1]=getlcp(now,suf[1].first);
			}
		}
		sort(suf+1,suf+n+1);
		for(int l=1;l<=n;l++)
		{
			for(int i=0;i<=1;i++)
			{
				string now="";
				now+=(char)(i+'0');
				for(int r=l-1;r<=n;r++)
				{
					if(r!=l-1) now+=S[r];
					int w=lower_bound(suf+1,suf+n+1,pair<string,int>{now,-1})-suf;
					if(w==1)
					{
						to[l][r-l+1][i]={suf[w].second,getlcp(now,suf[w].first)};
					}
					else if(w==n+1)
					{
						to[l][r-l+1][i]={suf[w-1].second,getlcp(now,suf[w-1].first)};
					}
					else
					{
						int A=getlcp(now,suf[w].first),B=getlcp(now,suf[w-1].first);
						if(A>B)
						{
							to[l][r-l+1][i]={suf[w].second,A};
						}
						else 
						{
							to[l][r-l+1][i]={suf[w-1].second,B};
						}
					}
				}
			}
		}
//		for(int l=1;l<=n;l++)
//		{
//			for(int r=l-1;r<=n;r++)
//			{
//				cerr<<l<<" "<<r-l+1<<" : "<<to[l][r-l+1][0].first<<" "<<to[l][r-l+1][0].second<<"  "<<to[l][r-l+1][1].first<<" "<<to[l][r-l+1][1].second<<"\n";
//			}
//		}
//		cerr<<"\n";
		memset(f,63,sizeof(f));
		memset(vis,0,sizeof(vis));
		f[0][1][0][0]=0;
		while(!Q.empty()) Q.pop();
		Q.push({0,{0,1,0,0}});
		while(!Q.empty())
		{
			LAS now=Q.top().second;
			int i=now.a;
			int l=now.b;
			int len=now.c;
			int j=now.d;
//			cerr<<i<<" "<<l<<" "<<len<<" "<<j<<" : "<<f[i][l][len][j]<<' '<<las[i][l][len][j].e<<"\n";
			Q.pop();
			if(vis[i][l][len][j]) continue;
			vis[i][l][len][j]=1;
			
			{
				int tl=to[l][len][0].first,tln=to[l][len][0].second;
				int w=i+cal(LCP[tl][tln],f[i][l][len][j]+1);
				now.e=0;
				if(w<=k)
				{
					tomin(f[w][tl][tln][j|(LCP[tl][tln]==n)],{(short)w,(unsigned char)tl,(unsigned char)tln,(bool)(j|(LCP[tl][tln]==n))},f[i][l][len][j]+1,now);
				}
				tl=to[l][len][1].first,tln=to[l][len][1].second;
				w=i+cal(LCP[tl][tln],f[i][l][len][j]+1);
				now.e=1;
				if(w<=k)
				{
					tomin(f[w][tl][tln][j|(LCP[tl][tln]==n)],{(short)w,(unsigned char)tl,(unsigned char)tln,(bool)(j|(LCP[tl][tln]==n))},f[i][l][len][j]+1,now);
				}
			}
		}
		int ans=INF;
		for(int l=1;l<=n;l++)
		{
			for(int len=0;l+len-1<=n;len++)
			{
				ans=min(ans,f[k][l][len][1]);
			}
		}
		if(ans==INF) cout<<"Impossible\n";
		else
		{
			for(int l=1;l<=n;l++)
			{
				for(int len=0;l+len-1<=n;len++)
				{
					if(f[k][l][len][1]==ans)
					{
						LAS now={(short)k,(unsigned char)l,(unsigned char)len,1};
						for(int _=1;_<=ans;_++)
						{
							cout<<las[now.a][now.b][now.c][now.d].e;
							now=las[now.a][now.b][now.c][now.d];
						}
						cout<<"\n";
						ans=INF;
						break;
					}
				}
			}
		}
	}
}
/*
1 1
3 9
101
*/
/*
给定 t 你如何计算字典序严格小于的子串？
枚举 l，考虑 lcp
1. lcp=|S|，贡献 lcp-1
2. 下一位大于，贡献 lcp
3. 下一位小于，贡献 n-l+1
全 1？
总贡献可以刻画为 l*(l+1)/2，i 后面有 n 个 1 就会浪费 l-i-n+2=l-n+2 - i
枚举即可 
 
全 0？ 
拆成若干 l*(l-1)/2 的形式
 
判断有无解？
首先单 S 可以得到一个 k，小于无解
考虑 S 第一个 0 的位置 i，那么我可以构造 k+xi
对于 S 的 border 还有一些弱智情况
刻画难度比较高啊

考虑直接 dp？
f_{i,j,0/1} 表示当前向后匹配 j 个位置，已经有 i 个合法区间了，S 是否出现过，的最短长度
不好转移
我要转移我就需要知道往前增加字符后的 lcp
SAM？我不会
SA
f_{i,j,k,0/1} 表示当前串和 rk j 的 lcp 最长，长度是 k，已经有 i 个合法区间了，S 是否出现过，的最短长度
这个 j 我记录最小的满足条件的，实际上大部分情况是唯一的，只有少部分情况因为边界问题死亡 
和 1 的 lcp 也是可以简单求得
转移可以预处理
粗略的看复杂度高达 n^2k，但是有 90 分，减支应该就过了

等一下，真的只有最短的有用吗？
并不是
完蛋了 
*/
