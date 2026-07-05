//when you use vector or deque.jpg
//by OldDriverTree
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end()
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
const int N=2001,M=4e4;
int T,n,m,k,w[N],nxt[M][2];
vector<vector<array<bitset<N>,2> > > f;
map<string,int> tax;
string s,ans;

int read() {
	int x=0; bool f=true; char c=0;
	while (!isdigit(c) ) f&=(c!='-'),c=getchar();
	while (isdigit(c) ) x=x*10+(c&15),c=getchar();
	return f?x:-x;
}
void print(int l,int v,int z,int now)
{
	if (!l) return;
	if (~w[v]) now-=w[v]; else now-=l;
	for (int u=1;u<=k;u++)
		for (int x:{0,1})
			for (int y:{0,1})
				if (nxt[u][y]==v&&f[l-1][u][x][now]) {
					if (!x&&z&&v!=k) continue; ans+=y+'0'; 
					print(l-1,u,x,now); return;
				}
}
void upd() {
	vector<array<bitset<N>,2> > a(k+1);
	f.push_back(a);
}
int calc(string s)
{
	int now=1,sum=0;
	for (int i=s.size()-1;~i;i--) {
		now=nxt[now][s[i]-'0'];
		if (~w[now]) sum+=w[now];
		else sum+=s.size()-i;
	}
	return sum;
}
main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0),cout.tie(0); cin>>n>>T;
	while (T--)
	{
		cin>>n>>m>>s; 
		tax.clear(),tax[""]=1;
		ans="Impossible";
		for (int r=0;r<n;r++)
			for (int l=r;~l;l--) {
				string t=s.substr(l,r-l+1);
				if (!tax[t]) tax[t]=tax.size();
			}
		for (auto it=tax.begin();it!=tax.end();it++)
		{
			string t=it->first; int x=it->second;
			int p=0;
			while (p<t.size()&&s[p]==t[p]) p++;
			if (p==n) w[x]=n-1;
			else if (s[p]=='1') w[x]=-1;
			else w[x]=p;
			for (char c:{'0','1'}) {
				string now=c+t;
				while (tax.find(now)==tax.end() )
				now.pop_back(); nxt[x][c&1]=tax[now];
			} 
		}
		if (calc(s)>m) { cout<<ans<<endl; }
		k=tax.size(),f.clear();
		upd(),f[0][1][0][0]=1;
		for (int i=1;i<=2*m;i++)
		{
			upd();
			for (int u=1;u<=k;u++)
				for (int x:{0,1})
					for (int y:{0,1}) {
						int v=nxt[u][y],z=x||(v==k),val=~w[v]?w[v]:i;
						f[i][v][z]=f[i][v][z]|f[i-1][u][x]<<val;
					}
			for (int u=1;u<=k;u++) if (f[i][u][1][m])
			{ ans="",print(i,u,1,m); break; }
			if (ans!="Impossible") break;
		}
		//if (ans!="Impossible") assert(calc(ans)==m); 
		cout<<ans<<endl;
	}
	return 0;
}
/*
即在 s 左右两边各加一些字符
使得字典序严格小于 s 的恰有 k 个
首先显然要 s 本身字典序小于他的 <=k 
A 是简单的 
B:
	合法当且仅当全为 0 且长度小于 s
	考虑相邻两个 1 间的长度 
	随便跑一个背包就做完了吧，O(k^2)

30pts now
C:
	合法当且仅当 s 不为前缀 
	 
	
设 f[x][y][z][0/1] 表示考虑当前串个数为 x，在 s 中出现过的最长前缀为 y，长度为 z，前面是否存在 y=n，是否可行 
每次往前加一个字符 
因为这是 01，所以我们可以把第一维压位 
时间复杂度 O(n^2k^2/w) ，感觉能跑 1~15，共 75pts 
如何快速求出往前加一个字符的贡献？
 + 如何求一个 s 的子串与 s 的 lcp
	显然可以 O(n^2)
 + 如何求加一个字符后的子串？ 
   显然可以 O(n^3) 预处理 
   
若 lcp 为 x，长度为 y
+ x=n，贡献为 n-1
+ s[x+1]='0'，贡献为 x
+ s[x+1]='1'，贡献为 y 
12:04 过掉了前五个大样例 0.1s
*/
