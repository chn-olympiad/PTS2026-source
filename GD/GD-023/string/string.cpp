#include<iostream>
#include<string>
#include<set>
#include<vector>
#include<algorithm>
using namespace std;
#define N 210
#define K 3010
int c,t,n,k,a[N],cnt;
vector<pair<int,int> > val;
string s;
struct node
{
	int s;
	short tk,tful,ts;
	bool ad;
	friend bool operator<(node x,node y)
	{
		return x.s<y.s;
	}
};
vector<node> f[1010][K][2],tmp;
class Trie
{
	public:
		#define sN 100010
		int rt,cnt,tr[sN][2],dep[sN],id[sN][3],sum[sN],flg[sN];
		pair<int,int> zy[sN][3][2],cval[sN][3];
		void init()
		{
			for(int i=1;i<=cnt;i++)
			{
				tr[i][0]=tr[i][1]=0;
				dep[i]=0;
				zy[i][0][0]=zy[i][0][1]=zy[i][1][0]=zy[i][1][1]=zy[i][2][0]=zy[i][2][1]=make_pair(0,0);
				id[i][0]=id[i][1]=id[i][2]=0;
				flg[i]=0;
			}
			rt=1;
			cnt=1;
		}
		void insert(string s,bool ooo)
		{
			int o=rt;
			for(char ch:s)
			{
				if(!tr[o][ch-'0'])
				{
					tr[o][ch-'0']=++cnt;
					dep[tr[o][ch-'0']]=dep[o]+1;
				}
				o=tr[o][ch-'0'];
				if(ooo)
				 flg[o]=1;
			}
		}
		set<pair<int,int> > s;
		pair<int,int> makest(pair<int,int> now,int to)
		{
			if(now.second!=0)
			 return now;
			if(tr[now.first][to])
			 return make_pair(tr[now.first][to],0);
			if(to==0)
			 return make_pair(now.first,-1);
			else
			 return make_pair(now.first,1);
		}
		void dfs(int u,pair<int,int> t0,pair<int,int> t1,int clen,int ccmp)
		{
			if(tr[u][0])
			{
				if(flg[tr[u][1]])
				 dfs(tr[u][0],makest(t0,0),makest(t1,0),clen,-1);
				else
				 dfs(tr[u][0],makest(t0,0),makest(t1,0),clen+flg[tr[u][0]],ccmp);
			}
			else
			{
				s.insert(make_pair(u,-1));
				if(ccmp)
				 cval[u][-1+1]=make_pair(clen,ccmp);
				else
				 cval[u][-1+1]=make_pair(clen,-1);
				zy[u][-1+1][0]=makest(t0,0);
//				cerr<<"("<<u<<","<<0<<") +0-> ("<<makest(t0,0).first<<","<<makest(t0,0).second<<")"<<endl;
				zy[u][-1+1][1]=makest(t1,0);
//				cerr<<"("<<u<<","<<0<<") +1-> ("<<makest(t1,0).first<<","<<makest(t1,0).second<<")"<<endl;
			}
			if(tr[u][1])
			{
				if(flg[tr[u][0]])
				 dfs(tr[u][1],makest(t0,1),makest(t1,1),clen,1);
				else
				 dfs(tr[u][1],makest(t0,1),makest(t1,1),clen+flg[tr[u][1]],ccmp);
			}
			else
			{
				s.insert(make_pair(u,1));
				if(ccmp)
				 cval[u][1+1]=make_pair(clen,ccmp);
				else
				 cval[u][1+1]=make_pair(clen,1);
				zy[u][1+1][0]=makest(t0,1);
//				cerr<<"("<<u<<","<<1<<") +0-> ("<<makest(t0,1).first<<","<<makest(t0,1).second<<")"<<endl;
				zy[u][1+1][1]=makest(t1,1);
//				cerr<<"("<<u<<","<<1<<") +1-> ("<<makest(t1,1).first<<","<<makest(t1,1).second<<")"<<endl;
			}
		}
		void solve()
		{
			s.clear();
			dfs(rt,makest(make_pair(rt,0),0),makest(make_pair(rt,0),1),0,0);
		}
		pair<int,int> getori(int w)
		{
			int o=rt;
			while(tr[o][w])
			 o=tr[o][w];
			return make_pair(o,(w==0)?-1:1);
		}
		int getfl(string s)
		{
			int o=rt;
			for(char ch:s)
			 o=tr[o][ch-'0'];
			return o;
		}
}tr;
int calc(int len,int pos)
{
	int ll=tr.cval[val[pos].first][val[pos].second+1].first;
	if(len<=n-1&&ll>=len)
	 return len;
	if(ll>=n)
	 return n-1;
	if(tr.cval[val[pos].first][val[pos].second+1].second==-1)
	 return len;
	return ll;
}
namespace solve0er
{
	int sum[N*N];
	struct node
	{
		int slen,ilen,to;
	}f[K];
	bool check()
	{
		for(int i=1;i<=n;i++)
		if(a[i]!=0)
		 return false;
		return true;
	}
	void solve()
	{
		int mx=0;
		for(int i=1;;i++)
		{
			sum[i]=sum[i-1]+min(i,n-1);
			if(sum[i]>k)
			{
				mx=i-1;
				break;
			}
		}
		for(int i=0;i<=k;i++)
		 f[i]=node{1000000000,0,0};
		for(int i=n;i<=mx;i++)
		{
			f[sum[i]]=node{i+1,i,0};
		}
		for(int i=1;i<=k;i++)
		{
			for(int j=1;j<=mx;j++)
			if(sum[j]<=i)
			{
				if(f[i-sum[j]].slen+(j+1)<=f[i].slen)
				{
					f[i]=node{f[i-sum[j]].slen+(j+1),j,i-sum[j]};
				}
			}
		}
		if(f[k].slen>=1000000000)
		{
			cout<<"Impossible"<<"\n";
			return;
		}
		int now=k;
		while(now!=0)
		{
			if(now!=k)
			 cout<<"1";
			for(int i=1;i<=f[now].ilen;i++)
			 cout<<"0";
			now=f[now].to;
		}
		cout<<"\n";
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=n;i++)
		 a[i]=(s[i-1]=='1');
		if(solve0er::check())
		{
			solve0er::solve();
			continue;
		}
		tr.init();
		for(int i=1;i<=n;i++)
		{
			string tmp;
			for(int j=i;j<=n;j++)
			 tmp+=(char)(a[j]+'0');
			tr.insert(tmp,(i==1));
		}
		tr.solve();
		cnt=0;
		val.resize(1);
		for(pair<int,int> w:tr.s)
		{
			cnt++;
			val.push_back(w);
//			cerr<<"#"<<cnt<<" state = "<<w.first<<" "<<w.second<<endl;
			tr.id[w.first][w.second+1]=cnt;
		}
//		cerr<<"??"<<cnt<<endl;
//		for(int i=1;i<=cnt;i++)
//		{
//			if(!tr.tr[val[i].first][val[i].second]&&tr.zy[val[i].first][val[i].second+1][0].second==0)
//			{
//				cerr<<"exsit 0!! at "<<val[i].first<<" "<<val[i].second<<" "<<0<<endl;
//				exit(114);
//			}
//			if(!tr.tr[val[i].first][val[i].second]&&tr.zy[val[i].first][val[i].second+1][1].second==0)
//			{
//				cerr<<"exsit 0!! at "<<val[i].first<<" "<<val[i].second<<" "<<1<<endl;
//				exit(114);
//			}
//		}
		pair<int,int> ori=tr.getori(a[n]^1);
		int posori=tr.id[ori.first][ori.second+1];
//		cerr<<"posori="<<posori<<" | "<<ori.first<<" "<<ori.second<<endl;
		int fl=tr.getfl(s);
		int posfl1=tr.id[fl][-1+1],posfl2=tr.id[fl][1+1];
//		cerr<<"fl="<<fl<<"  fl1="<<posfl1<<" fl2="<<posfl2<<endl;
		for(int i=0;i<=k;i++)
		for(int p=0;p<=1;p++)
		{
			f[0][i][p].clear();
		}
		f[0][0][0].push_back(node{posori,0,0,0,0});
		bool okans=false;
		for(int len=1;len<=1000&&!okans;len++)
		{
			for(int i=0;i<=k;i++)
			for(int p=0;p<=1;p++)
			{
				f[len][i][p].clear();
				sort(f[len-1][i][p].begin(),f[len-1][i][p].end());
				tmp.clear();
				for(node w:f[len-1][i][p])
				if(tmp.empty()||w.s!=tmp.back().s)
				 tmp.push_back(w);
				swap(f[len-1][i][p],tmp);
			}
			for(int i=0;i<=k;i++)
			for(int p=0;p<=1;p++)
			for(int j0=0;j0<f[len-1][i][p].size();j0++)
			{
				int j=f[len-1][i][p][j0].s;
//				cerr<<len-1<<" ok k="<<i<<" p="<<p<<" j="<<j<<" ad="<<f[len-1][i][p][j].ad<<endl;
				for(int w=0;w<=1;w++)
				{
					pair<int,int> tmp=tr.zy[val[j].first][val[j].second+1][w];
//					cerr<<"??"<<tmp.first<<" "<<tmp.second<<endl;
					int to=tr.id[tmp.first][tmp.second+1];
					int dt=calc(len,to);
//					cerr<<"+=w ->"<<to<<" dt="<<dt<<endl;
					if(i+dt>k)
					 continue;
					f[len][i+dt][p||(to==posfl1||to==posfl2)].push_back(node{to,i,p,j,w});
				}
			}
			for(int j=0;j<f[len][k][1].size()&&!okans;j++)
			{
				okans=true;
				int p1=len,p2=k,p3=1,p4=f[len][k][1][j].s;
				while(p1>0)
				{
//					cerr<<"NOW AT "<<p1<<" "<<p2<<" "<<p3<<" "<<p4<<" ok="<<f[p1][p2][p3][p4].ok<<endl;
					int qwq=0;
					for(int z=0;z<f[p1][p2][p3].size();z++)
					if(f[p1][p2][p3][z].s==p4)
					{
						qwq=z;
						break;
					}
					cout<<f[p1][p2][p3][qwq].ad;
					int pp2=f[p1][p2][p3][qwq].tk;
					int pp3=f[p1][p2][p3][qwq].tful;
					int pp4=f[p1][p2][p3][qwq].ts;
					p1=p1-1;
					p2=pp2;
					p3=pp3;
					p4=pp4;
				}
				cout<<"\n";
			}
		}
		if(!okans)
		 cout<<"Impossible"<<"\n";
//		exit(0);
	}
}
